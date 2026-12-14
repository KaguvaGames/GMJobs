// GMJobs on HTML5 (only tools/web/build_wasm.sh compiles this): built-in jobs travel to Web Workers, each with its own copy of
// this module, and files come from the browser. tools/web/bridge.js is the other half.
#include "kernels.h"
#include "table.h"
#include "web.h"

#include <emscripten.h>

#include <algorithm>
#include <unordered_map>

extern "C"
{
int gmj_slots(int want); // how many workers from now on (-1 = automatic); returns the number, 0 = impossible here
int gmj_cores();
// parts: address and size of each input, to put after the head
void gmj_remote_start(int attempt, const void* head, std::uint32_t headBytes, const std::uint32_t* parts, std::uint32_t count);
void gmj_remote_cancel(int attempt);
void gmj_fetch(int attempt, const char* path);
}

namespace gmjobs
{

namespace
{

struct Writer
{
    std::vector<std::uint8_t> v;
    void raw(const void* p, std::size_t n)
    {
        const auto* b = static_cast<const std::uint8_t*>(p);
        v.insert(v.end(), b, b + n);
    }
    template<class T>
    void put(T x)
    {
        raw(&x, sizeof x);
    }
    void text(const std::string& s)
    {
        put(static_cast<std::uint32_t>(s.size()));
        raw(s.data(), s.size());
    }
};

struct Reader
{
    const std::uint8_t* p;
    template<class T>
    T take()
    {
        T x;
        std::memcpy(&x, p, sizeof x);
        p += sizeof x;
        return x;
    }
    std::string text()
    {
        const auto n = take<std::uint32_t>();
        std::string s(reinterpret_cast<const char*>(p), n);
        p += n;
        return s;
    }
    DataPtr data(std::uint32_t n)
    {
        DataPtr d = Data::create(n, false);
        if (d && n)
            std::memcpy(d->p, p, n);
        p += n;
        return d;
    }
};

std::uint32_t address(const void* p) { return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(p)); }

struct WebRemote : Remote
{
    std::unordered_map<int, std::uint64_t> ids;

    void start(Job& j, int attempt) override
    {
        ids[attempt] = j.id;
        if (j.spec.op == OpFileRead)
        {
            gmj_fetch(attempt, j.spec.s1.c_str());
            return;
        }
        Writer w;
        w.put(static_cast<std::int32_t>(j.spec.op));
        for (const double n : j.spec.n)
            w.put(n);
        w.text(j.spec.s1);
        w.text(j.spec.s2);
        w.text(j.spec.s3);
        w.put(static_cast<std::uint32_t>(j.spec.list.size()));
        w.raw(j.spec.list.data(), j.spec.list.size() * sizeof(double));
        w.put(static_cast<std::uint32_t>(j.in.size()));
        std::vector<std::uint32_t> parts;
        for (auto& d : j.in)
        {
            w.put(static_cast<std::uint32_t>(d->size));
            w.put(d->width);
            w.put(d->height);
            parts.push_back(address(d->p));
            parts.push_back(static_cast<std::uint32_t>(d->size));
        }
        gmj_remote_start(attempt, w.v.data(), static_cast<std::uint32_t>(w.v.size()), parts.data(), static_cast<std::uint32_t>(j.in.size()));
    }
    void cancel(Job&, int attempt) override
    {
        ids.erase(attempt);
        gmj_remote_cancel(attempt);
    }
    std::uint64_t take(int attempt)
    {
        auto it = ids.find(attempt);
        if (it == ids.end())
            return 0;
        const std::uint64_t id = it->second;
        ids.erase(it);
        return id;
    }
};

WebRemote gRemote;
bool gStarted = false;

// in a worker
JobPtr gJob;
Writer gHead;
std::uint32_t gResult[4];
Outcome gOut;

} // namespace

void webStart()
{
    if (gStarted)
        return;
    gStarted = true;
    pool().setRemote(&gRemote, gmj_slots(-1));
}

int webSetWorkers(int count)
{
    gStarted = true;
    const int n = gmj_slots(count);
    pool().setRemote(&gRemote, n);
    return n;
}

double webCores(int) { return gmj_cores(); }

} // namespace gmjobs

using namespace gmjobs;

extern "C"
{

// --- in the game's thread --------------------------------------------------------------------------------------------

EMSCRIPTEN_KEEPALIVE void gmj_remote_progress(int attempt, double p)
{
    auto it = gRemote.ids.find(attempt);
    if (it != gRemote.ids.end())
        pool().remoteProgress(it->second, attempt, static_cast<float>(p));
}

// size 0 = the worker broke: the job runs here instead
EMSCRIPTEN_KEEPALIVE void gmj_remote_done(int attempt, const std::uint8_t* p, std::uint32_t size)
{
    const std::uint64_t id = gRemote.take(attempt);
    if (!id)
        return;
    Outcome o;
    if (!size)
    {
        pool().remoteDone(id, attempt, Status::None, std::move(o));
        return;
    }
    Reader r{p};
    Status s = static_cast<Status>(r.take<std::int32_t>());
    o.code = r.take<std::int32_t>();
    o.message = r.text();
    o.text = r.text();
    for (double& v : o.values)
        v = r.take<double>();
    if (r.take<std::int32_t>())
    {
        const auto w = r.take<std::int32_t>(), h = r.take<std::int32_t>();
        o.data = r.data(r.take<std::uint32_t>());
        if (o.data)
        {
            o.data->width = w;
            o.data->height = h;
        }
        else
        {
            s = Status::Failed;
            o.code = OutOfMemory;
            o.message = "not enough memory";
        }
    }
    pool().remoteDone(id, attempt, s, std::move(o));
}

// No worker can be made here (a strict content security policy): from now on jobs run in slices
EMSCRIPTEN_KEEPALIVE void gmj_no_workers() { pool().setRemote(&gRemote, 0); }

// code 0 = the whole file is at p
EMSCRIPTEN_KEEPALIVE void gmj_file_done(int attempt, const std::uint8_t* p, std::uint32_t size, int code)
{
    const std::uint64_t id = gRemote.take(attempt);
    const JobPtr j = id ? pool().find(id) : nullptr;
    if (!j)
        return;
    Outcome o;
    const double from = j->spec.n[0], want = j->spec.n[1];
    if (code)
    {
        o.code = code;
        o.message = (code == FileNotFound ? "can't open " : "can't read ") + j->spec.s1;
    }
    else if (from > size)
    {
        o.code = InvalidArgument;
        o.message = "the offset is after the end of " + j->spec.s1;
    }
    else
    {
        const std::uint32_t at = static_cast<std::uint32_t>(from), n = want >= 0 && want < size - at ? static_cast<std::uint32_t>(want) : size - at;
        Reader r{p + at};
        o.data = r.data(n);
        o.values[0] = size;
        if (!o.data)
        {
            o.code = OutOfMemory;
            o.message = "not enough memory";
        }
    }
    pool().remoteDone(id, attempt, o.code ? Status::Failed : Status::Done, std::move(o));
}

// --- in a worker -----------------------------------------------------------------------------------------------------

EMSCRIPTEN_KEEPALIVE void gmj_worker_begin(const std::uint8_t* p)
{
    Reader r{p};
    Submit s;
    s.spec.op = r.take<std::int32_t>();
    for (double& n : s.spec.n)
        n = r.take<double>();
    s.spec.s1 = r.text();
    s.spec.s2 = r.text();
    s.spec.s3 = r.text();
    s.spec.list.resize(r.take<std::uint32_t>());
    for (double& v : s.spec.list)
        v = r.take<double>();
    struct Part
    {
        std::uint32_t size;
        std::int32_t w, h;
    };
    std::vector<Part> parts(r.take<std::uint32_t>());
    for (auto& q : parts)
        q = r.take<Part>();
    for (auto& q : parts)
    {
        Source src;
        src.data = r.data(q.size);
        if (!src.data)
            __builtin_trap(); // the page then runs the job itself
        src.data->width = q.w;
        src.data->height = q.h;
        s.sources.push_back(std::move(src));
    }
    s.kernel = makeKernel(s.spec);
    s.keep = true;
    gJob = pool().submit(std::move(s));
}

// 1 = ended
EMSCRIPTEN_KEEPALIVE int gmj_worker_step(double ms)
{
    pool().slice(ms);
    return ended(pool().status(gJob)) ? 1 : 0;
}
EMSCRIPTEN_KEEPALIVE double gmj_worker_progress() { return pool().progress(gJob); }

// Addresses and sizes of the two halves of the answer, valid until the next job
EMSCRIPTEN_KEEPALIVE const std::uint32_t* gmj_worker_result()
{
    gOut = pool().outcome(gJob);
    gHead.v.clear();
    gHead.put(static_cast<std::int32_t>(pool().status(gJob)));
    gHead.put(static_cast<std::int32_t>(gOut.code));
    gHead.text(gOut.message);
    gHead.text(gOut.text);
    for (const double v : gOut.values)
        gHead.put(v);
    gHead.put(static_cast<std::int32_t>(gOut.data ? 1 : 0));
    if (gOut.data)
    {
        gHead.put(gOut.data->width);
        gHead.put(gOut.data->height);
        gHead.put(static_cast<std::uint32_t>(gOut.data->size));
    }
    gResult[0] = address(gHead.v.data());
    gResult[1] = static_cast<std::uint32_t>(gHead.v.size());
    gResult[2] = gOut.data ? address(gOut.data->p) : 0;
    gResult[3] = gOut.data ? static_cast<std::uint32_t>(gOut.data->size) : 0;
    pool().destroy(gJob);
    gJob = nullptr;
    return gResult;
}
EMSCRIPTEN_KEEPALIVE void gmj_worker_free() { gOut = Outcome{}; }
}
