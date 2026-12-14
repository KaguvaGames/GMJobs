// GMJobs: the C functions other extensions use (include/gmjobs.h).
#define GMJOBS_NO_LOADER
#include "gmjobs.h"

#include "table.h"

#if defined(_WIN32)
#define GMJOBS_EXPORT extern "C" __declspec(dllexport)
#else
#define GMJOBS_EXPORT extern "C" __attribute__((visibility("default"), used))
#endif

namespace gmjobs
{

namespace
{
std::mutex gDataMutex;
std::unordered_map<std::uint64_t, DataPtr>& dataMap()
{
    static auto* m = new std::unordered_map<std::uint64_t, DataPtr>; // never destroyed, like the pool
    return *m;
}
} // namespace

std::uint64_t addData(DataPtr d)
{
    if (!d)
        return 0;
    const std::uint64_t id = pool().newId();
    std::lock_guard<std::mutex> lk(gDataMutex);
    dataMap()[id] = std::move(d);
    return id;
}

DataPtr findData(std::uint64_t id)
{
    std::lock_guard<std::mutex> lk(gDataMutex);
    auto it = dataMap().find(id);
    return it == dataMap().end() ? nullptr : it->second;
}

bool removeData(std::uint64_t id)
{
    DataPtr d; // freed without the lock
    std::lock_guard<std::mutex> lk(gDataMutex);
    auto it = dataMap().find(id);
    if (it == dataMap().end())
        return false;
    d = std::move(it->second);
    dataMap().erase(it);
    return true;
}

void removeAllData()
{
    std::unordered_map<std::uint64_t, DataPtr> all;
    std::lock_guard<std::mutex> lk(gDataMutex);
    all.swap(dataMap());
}

namespace
{

struct NativeKernel : Kernel
{
    struct End
    {
        std::uint64_t id = 0;
        int status = 0;
    };
    gmjobs_step_fn stepFn;
    gmjobs_finish_fn finishFn;
    void* user;
    gmjobs_parallel_fn part = nullptr;
    std::shared_ptr<End> end = std::make_shared<End>();

    explicit NativeKernel(const gmjobs_desc& d) : stepFn(d.step), finishFn(d.finish), user(d.user) {}

    static gmjobs_ctx* handle(Ctx& c) { return reinterpret_cast<gmjobs_ctx*>(&c); }

    Step step(Ctx& c) override
    {
        part = nullptr;
        switch (stepFn(handle(c), user))
        {
        case GMJOBS_DONE: return Step::Done;
        case GMJOBS_MORE: return Step::More;
        case GMJOBS_PARALLEL: return part ? Step::Parallel : c.fail(JobFailed, "a step returned GMJOBS_PARALLEL without calling parallel()");
        case GMJOBS_FAILED: break;
        }
        return Step::Failed;
    }
    void run(Ctx& c, std::uint32_t index) override { part(handle(c), index, user); }
    void finished(std::uint64_t id, Status s) override
    {
        end->id = id;
        end->status = static_cast<int>(s);
        if (finishFn)
            finishFn(id, static_cast<int>(s), user);
    }
};

Ctx& ctxOf(gmjobs_ctx* c) { return *reinterpret_cast<Ctx*>(c); }

gmjobs_id GMJOBS_CALL apiSubmit(const gmjobs_desc* d)
{
    if (!d || d->struct_size < sizeof(gmjobs_desc) || !d->step || (d->after_count && !d->after))
        return 0;
    auto kernel = std::make_unique<NativeKernel>(*d);
    Submit s;
    s.name = d->name ? d->name : "native job";
    s.priority = d->priority < 0 ? 0 : d->priority > 2 ? 2 : d->priority;
    s.keep = (d->flags & GMJOBS_KEEP) != 0;
    for (std::uint32_t i = 0; i < d->after_count; i++)
        if (const JobPtr j = pool().find(d->after[i])) // a number that is gone belongs to a job that ended long ago
        {
            Source src;
            src.job = j;
            src.onlyAfter = true;
            s.sources.push_back(std::move(src));
        }
    const gmjobs_finish_fn game = d->game_finish;
    void* const user = d->user;
    const auto end = kernel->end;
    // always: it is also what makes the pool forget the job some frames after it ended
    s.onGame = [game, user, end] {
        if (game)
            game(end->id, end->status, user);
    };
    s.kernel = std::move(kernel);
    const JobPtr j = pool().submit(std::move(s));
    return j ? j->id : 0;
}
int GMJOBS_CALL apiStatus(gmjobs_id id)
{
    const JobPtr j = pool().find(id);
    return j ? static_cast<int>(pool().status(j)) : 0;
}
double GMJOBS_CALL apiProgress(gmjobs_id id)
{
    const JobPtr j = pool().find(id);
    return j ? pool().progress(j) : 0;
}
int GMJOBS_CALL apiCancel(gmjobs_id id)
{
    const JobPtr j = pool().find(id);
    return j && pool().cancel(j) ? 1 : 0;
}
int GMJOBS_CALL apiSetPriority(gmjobs_id id, int p)
{
    const JobPtr j = pool().find(id);
    if (j)
        pool().setPriority(j, p);
    return j ? 1 : 0;
}
int GMJOBS_CALL apiWait(gmjobs_id id, int timeout)
{
    const JobPtr j = pool().find(id);
    return j ? static_cast<int>(pool().wait(j, timeout)) : 0;
}
void GMJOBS_CALL apiDestroy(gmjobs_id id)
{
    if (const JobPtr j = pool().find(id))
        pool().destroy(j);
}
int GMJOBS_CALL apiWorkers() { return pool().workers(); }

void GMJOBS_CALL apiParallel(gmjobs_ctx* c, std::uint32_t count, gmjobs_parallel_fn fn)
{
    Ctx& x = ctxOf(c);
    static_cast<NativeKernel*>(x.job->kernel.get())->part = fn;
    x.parallel(count);
}
int GMJOBS_CALL apiCancelled(gmjobs_ctx* c) { return ctxOf(c).cancelled() ? 1 : 0; }
int GMJOBS_CALL apiShouldYield(gmjobs_ctx* c) { return ctxOf(c).shouldYield() ? 1 : 0; }
void GMJOBS_CALL apiSetProgress(gmjobs_ctx* c, double p) { ctxOf(c).progress(p); }
void GMJOBS_CALL apiSetError(gmjobs_ctx* c, const char* message) { ctxOf(c).fail(JobFailed, message ? message : "the job failed"); }
void GMJOBS_CALL apiSetResult(gmjobs_ctx* c, gmjobs_data d) { ctxOf(c).result(findData(d)); }

gmjobs_data GMJOBS_CALL apiDataCreate(std::size_t size) { return addData(Data::create(size)); }
void GMJOBS_CALL apiDataRelease(gmjobs_data d) { removeData(d); }
void* GMJOBS_CALL apiDataPointer(gmjobs_data d)
{
    const DataPtr p = findData(d);
    return p ? p->p : nullptr;
}
std::size_t GMJOBS_CALL apiDataSize(gmjobs_data d)
{
    const DataPtr p = findData(d);
    return p ? p->size : 0;
}
gmjobs_data GMJOBS_CALL apiJobResult(gmjobs_id id)
{
    const JobPtr j = pool().find(id);
    return j ? addData(pool().outcome(j).data) : 0;
}

const gmjobs_table kTable = {GMJOBS_API_VERSION, sizeof(gmjobs_table), apiSubmit,     apiStatus,      apiProgress,    apiCancel,     apiSetPriority,
                             apiWait,            apiDestroy,           apiWorkers,    apiParallel,    apiCancelled,   apiShouldYield, apiSetProgress,
                             apiSetError,        apiSetResult,         apiDataCreate, apiDataRelease, apiDataPointer, apiDataSize,   apiJobResult};

} // namespace
} // namespace gmjobs

// Later versions only add to the table, so an older caller always gets what it knows
GMJOBS_EXPORT const gmjobs_table* GMJOBS_CALL gmjobs_get_table(std::uint32_t version) { return version >= 1 && version <= GMJOBS_API_VERSION ? &gmjobs::kTable : nullptr; }
