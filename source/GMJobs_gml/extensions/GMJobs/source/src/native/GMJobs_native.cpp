// GMJobs extension: the GML functions (declarations generated from spec.gmidl in code_gen/native). The work is in src/core.
#include "GMJobs_native.h"

#include "core/GMExtUtils.h"
#include "json.h"
#include "kernels.h"
#include "table.h"
#include "web.h"

#if defined(__APPLE__)
#include <TargetConditionals.h>
#include <mach-o/dyld.h>
#include <unistd.h>
#endif

#include <algorithm>
#include <cmath>
#include <cstring>
#include <map>

using namespace gmjobs;
using gm::wire::GMBuffer;
using gm::wire::GMFunction;

#define GMJOBS_VERSION "1.0.0"

namespace
{

using Callback = std::optional<GMFunction>;

// Only the game's thread calls these functions
int gErrorCode = Ok;
std::string gError;
double gBudget = 4;

int bad(int code, std::string message)
{
    gErrorCode = code;
    gError = std::move(message);
    return code;
}
void fine()
{
    gErrorCode = Ok;
    gError.clear();
}
int good(int value = Ok)
{
    fine();
    return value;
}

// ---------------------------------------------------------------------------------------------------------------------
// Numbers from GML
// ---------------------------------------------------------------------------------------------------------------------

std::uint64_t idOf(double v) { return v >= 1 && v < 9007199254740992.0 ? static_cast<std::uint64_t>(v) : 0; }

JobPtr jobOf(double v)
{
    JobPtr j = pool().find(idOf(v));
    if (!j)
        bad(InvalidHandle, "no such job: it may have been forgotten, see jobs_keep");
    return j;
}

DataPtr dataOf(double v)
{
    DataPtr d = findData(idOf(v));
    if (!d)
        bad(InvalidHandle, pool().find(idOf(v)) ? "this is a job, not data: jobs_data_take makes data of its result" : "no such data");
    return d;
}

// A block, or the result of a finished job
DataPtr contentOf(double v)
{
    if (DataPtr d = findData(idOf(v)))
    {
        fine();
        return d;
    }
    const JobPtr j = pool().find(idOf(v));
    if (!j)
    {
        bad(InvalidHandle, "no such job or data: a job with a callback is forgotten a few frames after it ended, see jobs_keep");
        return nullptr;
    }
    const Status s = pool().status(j);
    if (!ended(s))
    {
        bad(NotFinished, "the job has not finished");
        return nullptr;
    }
    const Outcome o = pool().outcome(j);
    if (s != Status::Done)
        bad(o.code, o.message);
    else if (!o.data)
        bad(InvalidArgument, "this kind of job has no result");
    else
        fine();
    return s == Status::Done ? o.data : nullptr;
}

// offset and size inside total bytes; size < 0 = to the end
bool rangeOf(double offset, double size, std::size_t total, std::size_t& at, std::size_t& n, const char* what)
{
    if (!(offset >= 0) || offset > static_cast<double>(total) || size != size)
    {
        bad(InvalidArgument, std::string("the offset is outside the ") + what);
        return false;
    }
    at = static_cast<std::size_t>(offset);
    if (size < 0)
        n = total - at;
    else if (size > static_cast<double>(total - at))
    {
        bad(BufferTooSmall, std::string("the ") + what + " ends before offset + size (" + std::to_string(total) + " bytes)");
        return false;
    }
    else
        n = static_cast<std::size_t>(size);
    return true;
}

bool typeOk(int t) { return typeSize(t) > 0 || (bad(InvalidArgument, "the type must be buffer_u8, s8, u16, s16, u32, s32, f32 or f64"), false); }

bool recordOk(int size, int type, int offset)
{
    if (!typeOk(type))
        return false;
    if (size < 1 || offset < 0 || offset + typeSize(type) > size)
    {
        bad(InvalidArgument, "the key doesn't fit inside the record");
        return false;
    }
    return true;
}

bool sizeOk(int w, int h)
{
    if ((w == 0 && h == 0) || (w > 0 && h > 0 && w <= 32768 && h <= 32768))
        return true;
    bad(InvalidArgument, "width and height must be 1 to 32768, or both 0");
    return false;
}

bool inside(int v, int lo, int hi, const char* what)
{
    if (v >= lo && v <= hi)
        return true;
    bad(InvalidArgument, std::string(what) + " must be " + std::to_string(lo) + " to " + std::to_string(hi));
    return false;
}

// ---------------------------------------------------------------------------------------------------------------------
// Starting jobs
// ---------------------------------------------------------------------------------------------------------------------

FinishFn tell(const Callback& cb)
{
    if (!cb)
        return nullptr;
    return [f = *cb](std::uint64_t id, Status s, const std::string& message) { f.call(static_cast<double>(id), static_cast<double>(static_cast<int>(s)), message); };
}

Spec specOf(int op, std::initializer_list<double> n = {})
{
    Spec s;
    s.op = op;
    std::copy(n.begin(), n.end(), s.n);
    return s;
}

// ok = false: the arguments were wrong (gError says why). The sources of jobs_source are used up either way
// after: jobs that must have ended first, well or not
double start(bool ok, Spec spec, const std::vector<double>& sources, const Callback& cb, const std::vector<JobPtr>& after = {})
{
    webStart();
    Submit s;
    for (const double v : sources)
    {
        Source src;
        src.data = findData(idOf(v));
        if (!src.data)
            src.job = pool().find(idOf(v));
        if (!src.data && !src.job && ok)
        {
            ok = false;
            bad(InvalidHandle, "the source is neither a job nor data (a jobs_source works once; jobs are forgotten after their callback, see jobs_keep)");
        }
        if (src.data && src.data->once)
            removeData(idOf(v));
        s.sources.push_back(std::move(src));
    }
    if (!ok)
        return gErrorCode;
    for (auto& a : after)
    {
        Source src;
        src.job = a;
        src.onlyAfter = src.anyEnd = true;
        s.sources.push_back(std::move(src));
    }
    s.name = opName(spec.op);
    s.kernel = makeKernel(spec);
    s.spec = std::move(spec);
    s.onFinish = tell(cb);
    const JobPtr j = pool().submit(std::move(s));
    if (!j)
        return bad(OutOfMemory, "not enough memory");
    fine();
    return static_cast<double>(j->id);
}

double store(const GMBuffer& b, std::optional<double> offset, std::optional<double> size, bool once)
{
    std::size_t at, n;
    if (!rangeOf(offset.value_or(0), size.value_or(-1), static_cast<std::size_t>(b.length()), at, n, "buffer"))
        return gErrorCode;
    const DataPtr d = Data::create(n, false);
    if (!d)
        return bad(OutOfMemory, "not enough memory");
    const auto* p = reinterpret_cast<const std::uint8_t*>(b.data()) + at;
    webReading(p, n);
    if (n)
        std::memcpy(d->p, p, n);
    d->once = once;
    fine();
    return static_cast<double>(addData(d));
}

// ---------------------------------------------------------------------------------------------------------------------
// Files: GameMaker's names to full paths
// ---------------------------------------------------------------------------------------------------------------------

std::string gSaveArea; // only used where the runner has no file lookup for extensions (Android, iOS)

#if defined(__APPLE__) && TARGET_OS_IPHONE
// An included file in the app: GameMaker puts them in "games", with lower-case names. Empty if it is not there
std::string includedFile(const std::string& name)
{
    char exe[4096];
    std::uint32_t size = sizeof(exe);
    if (_NSGetExecutablePath(exe, &size) != 0)
        return {};
    std::string path = exe;
    path.resize(path.rfind('/') + 1);
    path += "games/";
    for (const char c : name)
        path += c >= 'A' && c <= 'Z' ? static_cast<char>(c + 32) : c;
    return access(path.c_str(), R_OK) == 0 ? path : std::string();
}
#endif

#if !defined(__EMSCRIPTEN__)
bool inSaveArea(const std::string& name) { return !gSaveArea.empty() && !gm::files::HasFileLookup() && !name.empty() && name[0] != '/'; }
#endif

std::string readable(std::string_view name)
{
    const std::string s(name);
#if defined(__EMSCRIPTEN__)
    return s; // the browser finds it
#else
    if (inSaveArea(s))
    {
#if defined(__APPLE__) && TARGET_OS_IPHONE
        if (access((gSaveArea + s).c_str(), F_OK) != 0) // the save area first, as GameMaker does
        {
            const std::string included = includedFile(s);
            if (!included.empty())
                return included;
        }
#endif
        return gSaveArea + s;
    }
    std::string path = gm::files::ResolveReadPath(s.c_str());
#if defined(__linux__) && !defined(__ANDROID__)
    if (path.empty()) // included files have small letters there
    {
        std::string small = s;
        std::transform(small.begin(), small.end(), small.begin(), [](unsigned char c) { return static_cast<char>(c >= 'A' && c <= 'Z' ? c + 32 : c); });
        path = gm::files::ResolveReadPath(small.c_str());
    }
#endif
    return path.empty() ? s : path; // a full path
#endif
}

#if !defined(__EMSCRIPTEN__)
std::string writable(const std::string& name)
{
    std::string path = inSaveArea(name) ? gSaveArea + name : gm::files::ResolveWritePath(name.c_str());
    return path.empty() ? name : path;
}

// Jobs on the same file run in the order they were started: a write waits for everything before it, a read for the writes.
// For all of them, not only the last: that one may be cancelled while it waits. Only the game's thread comes here
struct FileUse
{
    std::vector<std::weak_ptr<Job>> writes, reads;
};
std::map<std::string, FileUse> gFiles;

std::string fileKey(std::string path)
{
#if defined(_WIN32)
    for (char& c : path)
        c = c == '/' ? '\\' : c >= 'A' && c <= 'Z' ? static_cast<char>(c + 32) : c;
#endif
    return path;
}
void pruneUses(std::vector<std::weak_ptr<Job>>& v)
{
    v.erase(std::remove_if(v.begin(), v.end(),
                           [](const std::weak_ptr<Job>& w) {
                               const JobPtr j = w.lock();
                               return !j || ended(pool().status(j));
                           }),
            v.end());
}
std::vector<JobPtr> usersOf(const std::string& path, bool write)
{
    for (auto it = gFiles.begin(); it != gFiles.end();)
    {
        pruneUses(it->second.writes);
        pruneUses(it->second.reads);
        it = it->second.reads.empty() && it->second.writes.empty() ? gFiles.erase(it) : std::next(it);
    }
    std::vector<JobPtr> all;
    const auto it = gFiles.find(fileKey(path));
    if (it == gFiles.end())
        return all;
    for (auto* v : {&it->second.writes, &it->second.reads})
        if (v == &it->second.writes || write)
            for (auto& w : *v)
                if (JobPtr j = w.lock())
                    all.push_back(std::move(j));
    return all;
}
double remember(const std::string& path, bool write, double id)
{
    const JobPtr j = id > 0 ? pool().find(idOf(id)) : nullptr;
    if (!j)
        return id;
    FileUse& f = gFiles[fileKey(path)];
    (write ? f.writes : f.reads).push_back(j);
    return id;
}
#endif

double fileWrite([[maybe_unused]] std::string_view path, double source, bool append, const Callback& cb)
{
    Spec s = specOf(OpFileWrite, {double(append)});
#if defined(__EMSCRIPTEN__)
    bool ok = false;
    bad(NotSupported, "a browser has no files: use buffer_save_async");
    return start(ok, std::move(s), {source}, cb);
#else
    bool ok = !path.empty();
    if (!ok)
        bad(InvalidArgument, "the file name is empty");
    const std::string name = writable(std::string(path));
    s.s1 = name;
    return remember(name, true, start(ok, std::move(s), {source}, cb, usersOf(name, true)));
#endif
}

// ---------------------------------------------------------------------------------------------------------------------
// JSON
// ---------------------------------------------------------------------------------------------------------------------

// false = no such value; v keeps the block alive in `d`
bool jsonAt(double source, double value, DataPtr& d, JsonView& v, std::int64_t& node)
{
    d = contentOf(source);
    if (!d)
        return false;
    if (!JsonView::valid(d->p, d->size))
    {
        bad(BadData, "this is not the result of jobs_json_parse");
        return false;
    }
    v = JsonView{d->p, d->size};
    node = value >= 0 && value < 4294967296.0 ? static_cast<std::int64_t>(value) : -1;
    return v.has(node);
}

} // namespace

// =====================================================================================================================
// General
// =====================================================================================================================

std::string jobs_get_version() { return "GMJobs " GMJOBS_VERSION; }
bool jobs_is_ready() { return true; }
std::int32_t jobs_last_error_code() { return gErrorCode; }
std::string jobs_last_error() { return gError; }

std::optional<gm_structs::JobsInfo> jobs_get_info()
{
    const Info i = pool().info();
    gm_structs::JobsInfo o;
    o.workers = i.workers;
    o.web_workers = i.webWorkers;
    o.cores = webCores(i.cpus);
    o.waiting = i.waiting;
    o.queued = i.queued;
    o.running = i.running;
    o.jobs = i.jobs;
    o.finished = static_cast<double>(i.finished);
    o.data_blocks = Data::totalBlocks;
    o.data_bytes = static_cast<double>(Data::totalBytes);
    fine();
    return o;
}

std::int32_t jobs_set_workers(std::int32_t count)
{
    fine();
#if defined(__EMSCRIPTEN__)
    return webSetWorkers(count);
#else
    pool().setWorkers(count);
    return pool().workers();
#endif
}

std::int32_t jobs_set_frame_budget(double ms)
{
    if (!(ms > 0) || ms > 1000)
        return bad(InvalidArgument, "the frame budget must be above 0 and at most 1000 milliseconds");
    gBudget = ms;
    return good();
}

void jobs_shutdown()
{
    pool().shutdown(10000);
    removeAllData();
    fine();
}

std::int32_t __jobs_set_save_area(std::string_view path)
{
    gSaveArea = path;
    if (!gSaveArea.empty() && gSaveArea.back() != '/')
        gSaveArea += '/';
    return Ok;
}

std::int32_t __jobs_frame()
{
    webStart();
    pool().frame(gBudget);
    return Ok;
}

// =====================================================================================================================
// Jobs
// =====================================================================================================================

std::int32_t jobs_get_status(double job)
{
    fine();
    const JobPtr j = pool().find(idOf(job));
    return j ? static_cast<std::int32_t>(pool().status(j)) : 0;
}

bool jobs_is_finished(double job)
{
    const int s = jobs_get_status(job);
    return s == 0 || s >= static_cast<int>(Status::Done);
}

double jobs_get_progress(double job)
{
    const JobPtr j = jobOf(job);
    if (!j)
        return 0;
    fine();
    return pool().progress(j);
}

std::int32_t jobs_get_error_code(double job)
{
    const JobPtr j = jobOf(job);
    if (!j)
        return InvalidHandle;
    fine();
    return ended(pool().status(j)) ? pool().outcome(j).code : static_cast<int>(NotFinished);
}

std::string jobs_get_error(double job)
{
    const JobPtr j = jobOf(job);
    if (!j)
        return gError;
    fine();
    return pool().outcome(j).message;
}

double jobs_get_value(double job, std::int32_t index)
{
    const JobPtr j = jobOf(job);
    if (!j || !inside(index, 0, kValues - 1, "the index"))
        return 0;
    if (!ended(pool().status(j)))
    {
        bad(NotFinished, "the job has not finished");
        return 0;
    }
    fine();
    return pool().outcome(j).values[index];
}

std::string jobs_get_text(double job)
{
    const JobPtr j = jobOf(job);
    if (!j)
        return {};
    fine();
    return pool().outcome(j).text;
}

double jobs_get_time(double job)
{
    const JobPtr j = jobOf(job);
    if (!j)
        return 0;
    fine();
    return pool().milliseconds(j, true);
}

double jobs_get_work_time(double job)
{
    const JobPtr j = jobOf(job);
    if (!j)
        return 0;
    fine();
    return pool().milliseconds(j, false);
}

bool jobs_cancel(double job)
{
    const JobPtr j = jobOf(job);
    if (!j)
        return false;
    fine();
    return pool().cancel(j);
}

std::int32_t jobs_cancel_all() { return good(pool().cancelAll()); }

std::int32_t jobs_destroy(double job)
{
    const JobPtr j = jobOf(job);
    if (!j)
        return InvalidHandle;
    pool().destroy(j);
    return good();
}

std::int32_t jobs_keep(double job)
{
    const JobPtr j = jobOf(job);
    if (!j)
        return InvalidHandle;
    pool().keep(j);
    return good();
}

std::int32_t jobs_set_priority(double job, std::int32_t priority)
{
    const JobPtr j = jobOf(job);
    if (!j)
        return InvalidHandle;
    if (!inside(priority, 0, 2, "the priority"))
        return gErrorCode;
    pool().setPriority(j, priority);
    return good();
}

std::int32_t jobs_set_default_priority(std::int32_t priority)
{
    if (!inside(priority, 0, 2, "the priority"))
        return gErrorCode;
    pool().setDefaultPriority(priority);
    return good();
}

std::int32_t jobs_add_dependency(double job, double needed)
{
    const JobPtr j = jobOf(job), other = j ? jobOf(needed) : nullptr;
    if (!other)
        return InvalidHandle;
    const int r = pool().addDependency(j, other);
    if (r == TooLate)
        return bad(r, "the job has started already: start the jobs between jobs_hold(true) and jobs_hold(false)");
    if (r != Ok)
        return bad(r, "the jobs would wait for each other");
    return good();
}

std::int32_t jobs_hold(bool hold)
{
    pool().hold(hold);
    return good();
}

std::int32_t jobs_wait(double job, std::int32_t milliseconds)
{
    const JobPtr j = jobOf(job);
    if (!j)
        return 0;
    fine();
    return static_cast<std::int32_t>(pool().wait(j, milliseconds));
}

bool jobs_wait_all(std::int32_t milliseconds)
{
    fine();
    return pool().waitAll(milliseconds);
}

double jobs_group(const std::vector<double>& jobs, const Callback& callback)
{
    for (const double v : jobs)
        if (!jobOf(v))
            return gErrorCode;
    return start(true, specOf(OpGroup), jobs, callback);
}

std::int32_t jobs_on_finish(double job, const GMFunction& callback)
{
    const JobPtr j = jobOf(job);
    if (!j)
        return InvalidHandle;
    pool().onFinish(j, tell(callback));
    return good();
}

// =====================================================================================================================
// Data
// =====================================================================================================================

double jobs_source(GMBuffer buffer, std::optional<double> offset, std::optional<double> size) { return store(buffer, offset, size, true); }
double jobs_data_from_buffer(GMBuffer buffer, std::optional<double> offset, std::optional<double> size) { return store(buffer, offset, size, false); }

double jobs_source_text(std::string_view text)
{
    const DataPtr d = Data::create(text.size(), false);
    if (!d)
        return bad(OutOfMemory, "not enough memory");
    if (!text.empty())
        std::memcpy(d->p, text.data(), text.size());
    d->once = true;
    fine();
    return static_cast<double>(addData(d));
}

double jobs_data_create(double size)
{
    if (!(size >= 0) || size > 2147483647.0)
        return bad(InvalidArgument, "the size must be 0 to 2147483647 bytes");
    const DataPtr d = Data::create(static_cast<std::size_t>(size));
    if (!d)
        return bad(OutOfMemory, "not enough memory");
    fine();
    return static_cast<double>(addData(d));
}

std::int32_t jobs_data_write(double data, double data_offset, GMBuffer buffer, double offset, double size)
{
    const DataPtr d = dataOf(data);
    if (!d)
        return InvalidHandle;
    std::size_t from, n, to, room;
    if (!rangeOf(offset, size, static_cast<std::size_t>(buffer.length()), from, n, "buffer") || !rangeOf(data_offset, static_cast<double>(n), d->size, to, room, "data"))
        return gErrorCode;
    if (d->users > 0)
        return bad(Busy, "a job is reading this data");
    const auto* p = reinterpret_cast<const std::uint8_t*>(buffer.data()) + from;
    webReading(p, n);
    if (n)
        std::memcpy(d->p + to, p, n);
    return good();
}

std::int32_t jobs_data_destroy(double data)
{
    if (!dataOf(data))
        return InvalidHandle;
    removeData(idOf(data));
    return good();
}

double jobs_data_take(double job)
{
    const JobPtr j = jobOf(job);
    if (!j)
        return InvalidHandle;
    const DataPtr d = contentOf(job);
    return d ? static_cast<double>(addData(d)) : gErrorCode;
}

double jobs_data_size(double source)
{
    const DataPtr d = contentOf(source);
    return d ? static_cast<double>(d->size) : gErrorCode;
}

std::int32_t jobs_data_width(double source)
{
    const DataPtr d = contentOf(source);
    return d ? d->width : 0;
}

std::int32_t jobs_data_height(double source)
{
    const DataPtr d = contentOf(source);
    return d ? d->height : 0;
}

double jobs_data_to_buffer(double source, double source_offset, double size, GMBuffer buffer, double offset)
{
    const DataPtr d = contentOf(source);
    if (!d)
        return gErrorCode;
    std::size_t from, n, to, room;
    if (!rangeOf(source_offset, size, d->size, from, n, "data") || !rangeOf(offset, static_cast<double>(n), static_cast<std::size_t>(buffer.length()), to, room, "buffer"))
        return gErrorCode;
    auto* p = reinterpret_cast<std::uint8_t*>(buffer.data()) + to;
    if (n)
        std::memcpy(p, d->p + from, n);
    webWritten(p, n);
    fine();
    return static_cast<double>(n);
}

double jobs_data_read(double source, double offset, std::int32_t type)
{
    const DataPtr d = contentOf(source);
    std::size_t at, n;
    if (!d || !typeOk(type) || !rangeOf(offset, typeSize(type), d->size, at, n, "data"))
        return 0;
    return loadNumber(type, d->p + at);
}

std::string jobs_data_read_text(double source, double offset, double size)
{
    const DataPtr d = contentOf(source);
    std::size_t at, n;
    if (!d || !rangeOf(offset, size, d->size, at, n, "data") || !n)
        return {};
    const char* p = reinterpret_cast<const char*>(d->p) + at;
    const void* zero = std::memchr(p, 0, n);
    return std::string(p, zero ? static_cast<std::size_t>(static_cast<const char*>(zero) - p) : n);
}

// =====================================================================================================================
// Numbers
// =====================================================================================================================

double jobs_sort(double source, std::int32_t type, bool descending, const Callback& callback)
{
    return start(typeOk(type), specOf(OpSort, {double(type), 0, 0, double(descending), 0}), {source}, callback);
}

double jobs_sort_records(double source, std::int32_t record_size, std::int32_t key_type, std::int32_t key_offset, bool descending, bool indices, const Callback& callback)
{
    return start(recordOk(record_size, key_type, key_offset), specOf(OpSort, {double(key_type), double(record_size), double(key_offset), double(descending), double(indices)}), {source}, callback);
}

double jobs_filter(double source, std::int32_t type, std::int32_t compare, double a, double b, const Callback& callback)
{
    return start(typeOk(type) && inside(compare, 0, 7, "the comparison"), specOf(OpFilter, {double(type), 0, 0, double(compare), a, b, 0}), {source}, callback);
}

double jobs_filter_records(double source, std::int32_t record_size, std::int32_t key_type, std::int32_t key_offset, std::int32_t compare, double a, double b, bool indices,
                           const Callback& callback)
{
    return start(recordOk(record_size, key_type, key_offset) && inside(compare, 0, 7, "the comparison"),
                 specOf(OpFilter, {double(key_type), double(record_size), double(key_offset), double(compare), a, b, double(indices)}), {source}, callback);
}

static double math(const std::vector<double>& sources, std::string_view layouts, std::string_view program, std::string_view result, const std::optional<std::vector<double>>& parameters,
                   const Callback& cb)
{
    Spec s = specOf(OpMath);
    s.s1 = std::string(layouts);
    s.s2 = std::string(program);
    s.s3 = std::string(result);
    if (parameters)
        s.list = *parameters;
    std::string error;
    const bool ok = !sources.empty() && checkMath(s, sources.size(), error);
    if (!ok)
        bad(InvalidArgument, sources.empty() ? "there is no source" : "math: " + error);
    return start(ok, std::move(s), sources, cb);
}

double jobs_math(double source, std::string_view layout, std::string_view program, const std::optional<std::vector<double>>& parameters, const Callback& callback)
{
    return math({source}, layout, program, {}, parameters, callback);
}

double jobs_math_multi(const std::vector<double>& sources, std::string_view layouts, std::string_view program, std::string_view result_layout, const std::optional<std::vector<double>>& parameters,
                       const Callback& callback)
{
    return math(sources, layouts, program, result_layout, parameters, callback);
}

std::string jobs_math_check(std::string_view layouts, std::string_view program, std::string_view result_layout)
{
    Spec s = specOf(OpMath);
    s.s1 = std::string(layouts);
    s.s2 = std::string(program);
    s.s3 = std::string(result_layout);
    s.list.assign(64, 0); // every parameter exists
    std::string error;
    fine();
    checkMath(s, static_cast<std::size_t>(std::count(layouts.begin(), layouts.end(), '|')) + 1, error);
    return error;
}

double jobs_stats(double source, std::int32_t type, const Callback& callback) { return start(typeOk(type), specOf(OpStats, {double(type)}), {source}, callback); }

double jobs_stats_records(double source, std::int32_t record_size, std::int32_t key_type, std::int32_t key_offset, const Callback& callback)
{
    return start(recordOk(record_size, key_type, key_offset), specOf(OpStats, {double(key_type), double(record_size), double(key_offset)}), {source}, callback);
}

// =====================================================================================================================
// Bytes and files
// =====================================================================================================================

double jobs_hash(double source, std::int32_t algorithm, const Callback& callback)
{
    return start(inside(algorithm, 0, 4, "the algorithm"), specOf(OpHash, {double(algorithm)}), {source}, callback);
}

double jobs_compress(double source, std::int32_t format, std::int32_t level, const Callback& callback)
{
    return start(inside(format, 0, 2, "the format") && inside(level, 1, 9, "the level"), specOf(OpCompress, {double(format), double(level)}), {source}, callback);
}

double jobs_decompress(double source, std::int32_t format, double max_size, const Callback& callback)
{
    return start(inside(format, 0, 3, "the format"), specOf(OpDecompress, {double(format), max_size}), {source}, callback);
}

double jobs_file_read(std::string_view path, const Callback& callback) { return jobs_file_read_part(path, 0, -1, callback); }

double jobs_file_read_part(std::string_view path, double offset, double size, const Callback& callback)
{
    Spec s = specOf(OpFileRead, {offset, size});
    const bool ok = !path.empty() && offset >= 0;
    if (!ok)
    {
        bad(InvalidArgument, path.empty() ? "the file name is empty" : "the offset is below 0");
        return start(ok, std::move(s), {}, callback);
    }
#if defined(__EMSCRIPTEN__)
    s.s1 = readable(path);
    return start(ok, std::move(s), {}, callback);
#else
    std::string name = writable(std::string(path));
    const std::vector<JobPtr> after = usersOf(name, false);
    if (after.empty())
        name = readable(path); // else the file is being written: it may not be there yet
    s.s1 = name;
    return remember(name, false, start(ok, std::move(s), {}, callback, after));
#endif
}

double jobs_file_write(std::string_view path, double source, const Callback& callback) { return fileWrite(path, source, false, callback); }
double jobs_file_append(std::string_view path, double source, const Callback& callback) { return fileWrite(path, source, true, callback); }

// =====================================================================================================================
// JSON
// =====================================================================================================================

double jobs_json_parse(double source, const Callback& callback) { return start(true, specOf(OpJson), {source}, callback); }

std::int32_t jobs_json_type(double source, double value)
{
    DataPtr d;
    JsonView v;
    std::int64_t i;
    return jsonAt(source, value, d, v, i) ? v.type(i) : -1;
}

double jobs_json_count(double source, double value)
{
    DataPtr d;
    JsonView v;
    std::int64_t i;
    return jsonAt(source, value, d, v, i) && v.holds(i) ? static_cast<double>(v.node(i).s.at) : 0;
}

double jobs_json_find(double source, double value, std::string_view path)
{
    DataPtr d;
    JsonView v;
    std::int64_t i;
    return jsonAt(source, value, d, v, i) ? static_cast<double>(v.find(i, std::string(path))) : -1;
}

double jobs_json_get(double source, double value, std::string_view name)
{
    DataPtr d;
    JsonView v;
    std::int64_t i;
    const std::string s(name);
    return jsonAt(source, value, d, v, i) ? static_cast<double>(v.member(i, s.c_str(), s.size())) : -1;
}

double jobs_json_at(double source, double value, double index)
{
    DataPtr d;
    JsonView v;
    std::int64_t i;
    return jsonAt(source, value, d, v, i) && index >= 0 && index < 4294967296.0 ? static_cast<double>(v.child(i, static_cast<std::int64_t>(index))) : -1;
}

double jobs_json_next(double source, double value)
{
    DataPtr d;
    JsonView v;
    std::int64_t i;
    if (!jsonAt(source, value, d, v, i))
        return -1;
    const std::int64_t n = v.after(i);
    return v.has(n) ? static_cast<double>(n) : -1;
}

std::string jobs_json_name(double source, double value)
{
    DataPtr d;
    JsonView v;
    std::int64_t i;
    return jsonAt(source, value, d, v, i) ? v.name(i) : "";
}

double jobs_json_real(double source, double value)
{
    DataPtr d;
    JsonView v;
    std::int64_t i;
    if (!jsonAt(source, value, d, v, i))
        return 0;
    return v.type(i) == JNumber ? v.node(i).number : v.type(i) == JTrue ? 1 : 0;
}

std::string jobs_json_string(double source, double value)
{
    DataPtr d;
    JsonView v;
    std::int64_t i;
    return jsonAt(source, value, d, v, i) && v.type(i) == JString ? v.text(v.node(i).s.at) : "";
}

// =====================================================================================================================
// Images
// =====================================================================================================================

double jobs_image_resize(double source, std::int32_t width, std::int32_t height, std::int32_t new_width, std::int32_t new_height, std::int32_t filter, const Callback& callback)
{
    return start(sizeOk(width, height) && inside(new_width, 1, 32768, "the new width") && inside(new_height, 1, 32768, "the new height") && inside(filter, 0, 2, "the filter"),
                 specOf(OpResize, {double(width), double(height), double(new_width), double(new_height), double(filter)}), {source}, callback);
}

double jobs_image_blur(double source, std::int32_t width, std::int32_t height, double radius, const Callback& callback)
{
    const bool ok = radius >= 0 && radius <= 10000;
    if (!ok)
        bad(InvalidArgument, "the radius must be 0 to 10000");
    return start(ok && sizeOk(width, height), specOf(OpBlur, {double(width), double(height), radius}), {source}, callback);
}

double jobs_image_convert(double source, std::int32_t width, std::int32_t height, std::int32_t operation, const Callback& callback)
{
    return start(sizeOk(width, height) && inside(operation, 0, 12, "the operation"), specOf(OpConvert, {double(width), double(height), double(operation)}), {source}, callback);
}

double jobs_image_color_matrix(double source, std::int32_t width, std::int32_t height, const std::vector<double>& matrix, const Callback& callback)
{
    Spec s = specOf(OpColorMatrix, {double(width), double(height)});
    s.list = matrix;
    const bool ok = matrix.size() == 20;
    if (!ok)
        bad(InvalidArgument, "the matrix needs 20 numbers: 4 rows of 5");
    return start(ok && sizeOk(width, height), std::move(s), {source}, callback);
}

double jobs_image_encode_png(double source, std::int32_t width, std::int32_t height, std::int32_t level, const Callback& callback)
{
    return start(sizeOk(width, height) && inside(level, 1, 9, "the level"), specOf(OpEncodePng, {double(width), double(height), double(level)}), {source}, callback);
}

double jobs_image_decode_png(double source, const Callback& callback) { return start(true, specOf(OpDecodePng), {source}, callback); }

// =====================================================================================================================
// Grids
// =====================================================================================================================

double jobs_grid_distance(double source, std::int32_t width, std::int32_t height, const std::vector<double>& goals, bool diagonal, double max_distance, const Callback& callback)
{
    Spec s = specOf(OpGridDistance, {double(width), double(height), double(diagonal), max_distance});
    s.list = goals;
    const bool ok = !goals.empty() && goals.size() % 2 == 0;
    if (!ok)
        bad(InvalidArgument, "goals is [x0, y0, x1, y1, ...]");
    return start(ok && sizeOk(width, height), std::move(s), {source}, callback);
}

double jobs_grid_flow(double source, std::int32_t width, std::int32_t height, const Callback& callback)
{
    return start(sizeOk(width, height), specOf(OpGridFlow, {double(width), double(height)}), {source}, callback);
}

double jobs_grid_path(double source, std::int32_t width, std::int32_t height, std::int32_t x1, std::int32_t y1, std::int32_t x2, std::int32_t y2, bool diagonal, const Callback& callback)
{
    return start(sizeOk(width, height), specOf(OpGridPath, {double(width), double(height), double(x1), double(y1), double(x2), double(y2), double(diagonal)}), {source}, callback);
}

double jobs_grid_distance_field(double source, std::int32_t width, std::int32_t height, std::int32_t threshold, const Callback& callback)
{
    return start(sizeOk(width, height), specOf(OpGridSdf, {double(width), double(height), double(threshold)}), {source}, callback);
}
