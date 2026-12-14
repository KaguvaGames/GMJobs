#include "pool.h"

#include <algorithm>
#include <new>
#include <unordered_set>

#if defined(_WIN32)
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#elif defined(__APPLE__)
#include <pthread.h>
#include <sys/qos.h>
#elif defined(__linux__)
#include <pthread.h>
#endif

#if defined(__cpp_exceptions) || defined(__EXCEPTIONS) || defined(_CPPUNWIND)
#define GMJOBS_TRY try
#define GMJOBS_CATCH(handler)                                                                                                    \
    catch (const std::bad_alloc&) { handler("not enough memory"); }                                                              \
    catch (const std::exception& e) { handler(e.what()); }                                                                       \
    catch (...) { handler("the job's code threw an exception"); }
#else
#define GMJOBS_TRY
#define GMJOBS_CATCH(handler)
#endif

namespace gmjobs
{

namespace
{
#if GMJOBS_THREADS
thread_local bool tInside = false; // this thread is running a step: waiting would deadlock
#else
bool tInside = false;
#endif

struct Inside
{
    bool before = tInside;
    Inside() { tInside = true; }
    ~Inside() { tInside = before; }
};

// Visits j and every unfinished job it needs, each once, nearest first, until f says true
template<class F>
Job* walk(Job* j, std::size_t limit, F f)
{
    std::vector<Job*> todo{j};
    std::unordered_set<Job*> seen{j};
    for (std::size_t i = 0; i < todo.size() && i < limit; i++)
    {
        if (f(todo[i]))
            return todo[i];
        for (auto& s : todo[i]->sources)
            if (!ended(s->status) && seen.insert(s.get()).second)
                todo.push_back(s.get());
    }
    return nullptr;
}

std::int64_t ns(Clock::duration d) { return std::chrono::duration_cast<std::chrono::nanoseconds>(d).count(); }
} // namespace

// ---------------------------------------------------------------------------------------------------------------------
// Data
// ---------------------------------------------------------------------------------------------------------------------

std::atomic<std::int64_t> Data::totalBytes{0};
std::atomic<std::int32_t> Data::totalBlocks{0};

DataPtr Data::create(std::size_t size, bool zero)
{
    DataPtr d(new (std::nothrow) Data);
    if (!d)
        return nullptr;
    totalBlocks++;
    const std::size_t n = size ? size : 1;
    d->p = static_cast<std::uint8_t*>(zero ? std::calloc(n, 1) : std::malloc(n));
    if (!d->p)
        return nullptr;
    d->size = size;
    totalBytes += static_cast<std::int64_t>(size);
    return d;
}

Data::~Data()
{
    std::free(p);
    totalBytes -= static_cast<std::int64_t>(size);
    totalBlocks--;
}

bool Data::resize(std::size_t n)
{
    void* q = std::realloc(p, n ? n : 1);
    if (!q)
        return false;
    p = static_cast<std::uint8_t*>(q);
    totalBytes += static_cast<std::int64_t>(n) - static_cast<std::int64_t>(size);
    size = n;
    return true;
}

// ---------------------------------------------------------------------------------------------------------------------
// Ctx
// ---------------------------------------------------------------------------------------------------------------------

std::uint64_t Ctx::id() const { return job->id; }
const std::vector<DataPtr>& Ctx::in() const { return job->in; }

Step Ctx::parallel(std::uint32_t count, float from, float to)
{
    parallelCount = count;
    if (from >= 0)
    {
        job->progress = from;
        job->progressTo = to;
    }
    else
        job->progressTo = job->progress.load();
    return Step::Parallel;
}

bool Ctx::cancelled() const { return job->cancel.load(std::memory_order_relaxed); }

bool Ctx::shouldYield() const
{
    if (cancelled() || pool->urgent_.load(std::memory_order_relaxed) > job->priority)
        return true;
    return deadline != Clock::time_point{} && Clock::now() >= deadline;
}

void Ctx::progress(double p) { job->progress = static_cast<float>(p < 0 ? 0 : p > 1 ? 1 : p); }

Step Ctx::fail(int code, std::string message)
{
    std::lock_guard<std::mutex> lk(job->failMutex);
    if (!job->failed)
    {
        job->failed = true;
        job->out.code = code;
        job->out.message = std::move(message);
    }
    return Step::Failed;
}

void Ctx::result(DataPtr d) { job->out.data = std::move(d); }
void Ctx::text(std::string s) { job->out.text = std::move(s); }
void Ctx::value(int index, double v)
{
    if (index >= 0 && index < kValues)
        job->out.values[index] = v;
}

// ---------------------------------------------------------------------------------------------------------------------
// Queues
// ---------------------------------------------------------------------------------------------------------------------

Pool& pool()
{
    static Pool* p = new Pool;
    return *p;
}

Pool::Pool()
{
#if GMJOBS_THREADS
    target_ = std::max(1, cpus() - 1);
#endif
}

int Pool::cpus()
{
#if GMJOBS_THREADS
    const unsigned n = std::thread::hardware_concurrency();
    return n ? static_cast<int>(std::min(n, 64u)) : 2;
#else
    return 1;
#endif
}

void Pool::link(Job* j, bool front)
{
    Job *&h = head_[j->priority], *&t = tail_[j->priority];
    if (front)
    {
        j->prev = nullptr;
        j->next = h;
        (h ? h->prev : t) = j;
        h = j;
    }
    else
    {
        j->next = nullptr;
        j->prev = t;
        (t ? t->next : h) = j;
        t = j;
    }
    j->linked = true;
    updateUrgent();
}

void Pool::unlink(Job* j)
{
    if (!j->linked)
        return;
    (j->prev ? j->prev->next : head_[j->priority]) = j->next;
    (j->next ? j->next->prev : tail_[j->priority]) = j->prev;
    j->prev = j->next = nullptr;
    j->linked = false;
    updateUrgent();
}

void Pool::updateUrgent() { urgent_ = head_[2] ? 2 : head_[1] ? 1 : head_[0] ? 0 : -1; }

// The most urgent job that can run here. Every 16th time the least urgent one, so a stream of urgent jobs can't starve it
Job* Pool::pick()
{
    const bool lowFirst = (++picks_ & 15) == 0;
    for (int i = 0; i < 3; i++)
        for (Job* j = head_[lowFirst ? i : 2 - i]; j; j = j->next)
        {
            if (wantsRemote(j))
            {
                if (remoteBusy_ >= remoteSlots_)
                    continue; // waits for a Web Worker
                sendRemote(j);
                return pick();
            }
            return j;
        }
    return nullptr;
}

bool Pool::wantsRemote(const Job* j) const
{
    if (!remote_ || remoteSlots_ <= 0 || j->spec.op < kFirstRemoteOp || j->started != Clock::time_point{})
        return false;
    std::size_t bytes = 0;
    for (auto& d : j->in)
        bytes += d ? d->size : 0;
    return bytes >= 4096; // less is done here sooner than it is sent
}

void Pool::sendRemote(Job* j)
{
    unlink(j);
    j->remote = ++remoteAttempt_;
    j->status = Status::Running;
    j->started = Clock::now();
    if (j->spec.op >= kFirstRemoteOp)
        remoteBusy_++;
    remote_->start(*j, j->remote);
}

void Pool::dropRemote(Job* j)
{
    remote_->cancel(*j, j->remote);
    j->remote = 0;
    if (j->spec.op >= kFirstRemoteOp)
        remoteBusy_--;
}

// ---------------------------------------------------------------------------------------------------------------------
// Submitting
// ---------------------------------------------------------------------------------------------------------------------

JobPtr Pool::submit(Submit s)
{
    JobPtr j(new (std::nothrow) Job);
    if (!j)
        return nullptr;
    j->id = newId();
    j->name = std::move(s.name);
    j->kernel = std::move(s.kernel);
    j->spec = std::move(s.spec);
    j->keep = s.keep;
    j->submitted = Clock::now();
    if (s.onFinish)
        j->onFinish.push_back(std::move(s.onFinish));
    if (s.onGame)
        j->onGame.push_back(std::move(s.onGame));

    Lock lk(mutex_);
    j->priority = s.priority < 0 ? defaultPriority_ : std::min(s.priority, 2);
    j->autoRelease = !j->onFinish.empty() || !j->onGame.empty();
    j->held = hold_;
    j->self = j;
    jobs_[j->id] = j;
    alive_++;
    for (auto& src : s.sources)
    {
        const int input = src.anyEnd ? -2 : src.onlyAfter ? -1 : static_cast<int>(j->in.size());
        if (!src.onlyAfter)
            j->in.push_back(src.data);
        if (src.data)
            src.data->users++;
        if (!src.job)
            continue;
        j->sources.push_back(src.job);
        j->sourceInput.push_back(input);
        if (!src.onlyAfter && !src.job->autoRelease)
        {
            // somebody uses its result, so nobody has to destroy it by hand
            src.job->autoRelease = true;
            if (ended(src.job->status))
                release_.emplace_back(frame_, src.job->id);
        }
        if (!ended(src.job->status))
        {
            j->waiting++;
            src.job->dependents.push_back(j);
        }
    }
    if (j->waiting == 0 && !j->held)
        ready(lk, j);
    return j;
}

// Every source has ended: take their results. Queued = it can run, else how it has to end
Status Pool::prepare(Job& j)
{
    const bool tolerant = j.kernel && j.kernel->wantsFailedSources();
    for (std::size_t i = 0; i < j.sources.size(); i++)
    {
        Job& s = *j.sources[i];
        const int input = j.sourceInput[i];
        if (tolerant || input == -2)
            continue;
        if (s.status != Status::Done)
        {
            const bool cancelled = s.status == Status::Cancelled;
            j.out.code = SourceFailed;
            // a long chain passes the first message on as it is
            j.out.message = s.out.code == SourceFailed ? s.out.message
                                                       : std::string(cancelled ? "a job it needs was cancelled" : "a job it needs failed") +
                                                             (s.name.empty() ? "" : " (" + s.name + ")") + (cancelled || s.out.message.empty() ? "" : ": " + s.out.message);
            return cancelled ? Status::Cancelled : Status::Failed;
        }
        if (input < 0)
            continue;
        if (!s.out.data)
        {
            j.out.code = SourceFailed;
            j.out.message = "the job it needs has no result" + (s.name.empty() ? "" : " (" + s.name + ")");
            return Status::Failed;
        }
        j.in[static_cast<std::size_t>(input)] = s.out.data;
        s.out.data->users++;
    }
    return Status::Queued;
}

void Pool::ready(Lock& lk, const JobPtr& j)
{
    if (j->status != Status::Waiting || j->finishing)
        return;
    const Status s = prepare(*j);
    if (s == Status::Queued)
        enqueue(j);
    else
        finish(lk, j, s);
}

void Pool::enqueue(const JobPtr& j)
{
    if (remote_ && j->spec.op == kFileReadOp)
    {
        sendRemote(j.get());
        return;
    }
    j->status = Status::Queued;
    link(j.get(), false);
#if GMJOBS_THREADS
    if (target_ > 0)
    {
        startThreads();
        work_.notify_one();
    }
#endif
}

void Pool::startThreads()
{
#if GMJOBS_THREADS
    while (static_cast<int>(threads_.size()) < target_)
    {
        const int index = static_cast<int>(threads_.size());
        GMJOBS_TRY { threads_.emplace_back([this, index] { worker(index); }); }
#if defined(__cpp_exceptions) || defined(__EXCEPTIONS) || defined(_CPPUNWIND)
        catch (...)
        {
            target_ = index; // the system has no more threads: 0 = slices on the game thread
        }
#endif
    }
#endif
}

void Pool::hold(bool on)
{
    Lock lk(mutex_);
    hold_ = on;
    if (on)
        return;
    std::vector<JobPtr> waiting;
    for (auto& [id, j] : jobs_)
        if (j->held)
            waiting.push_back(j);
    std::sort(waiting.begin(), waiting.end(), [](const JobPtr& a, const JobPtr& b) { return a->id < b->id; });
    for (auto& j : waiting)
        j->held = false;
    for (auto& j : waiting)
        if (j->waiting == 0)
            ready(lk, j);
}

int Pool::addDependency(const JobPtr& j, const JobPtr& other)
{
    Lock lk(mutex_);
    if (j->status > Status::Queued || j->started != Clock::time_point{} || j->finishing)
        return TooLate;
    // no circles: `other` must not need `j`
    if (walk(other.get(), static_cast<std::size_t>(-1), [&](Job* x) { return x == j.get(); }))
        return InvalidArgument;
    if (j->status == Status::Queued)
    {
        // back to waiting; its inputs are taken again when it is ready
        unlink(j.get());
        j->status = Status::Waiting;
        for (std::size_t i = 0; i < j->sources.size(); i++)
            if (j->sourceInput[i] >= 0)
            {
                DataPtr& d = j->in[static_cast<std::size_t>(j->sourceInput[i])];
                if (d)
                    d->users--;
                d = nullptr;
            }
    }
    j->sources.push_back(other);
    j->sourceInput.push_back(-1);
    if (!ended(other->status))
    {
        j->waiting++;
        other->dependents.push_back(j);
    }
    else if (j->waiting == 0 && !j->held)
        ready(lk, j);
    return Ok;
}

// ---------------------------------------------------------------------------------------------------------------------
// Running
// ---------------------------------------------------------------------------------------------------------------------

void Pool::runJob(Lock& lk, Job* raw, Clock::time_point deadline)
{
    const JobPtr j = raw->self;
    Ctx ctx;
    ctx.job = raw;
    ctx.pool = this;
    ctx.deadline = deadline;
    const Clock::time_point t0 = Clock::now();
    auto broken = [&](const char* what) { ctx.fail(JobFailed, what); };
    (void)broken;

    if (j->parallel)
    {
        j->active++;
        lk.unlock();
        {
            Inside in;
            for (;;)
            {
                const std::uint32_t i = j->nextIndex.fetch_add(1);
                if (i >= j->count)
                    break;
                if (!j->cancel && !j->failed)
                {
                    GMJOBS_TRY { j->kernel->run(ctx, i); }
                    GMJOBS_CATCH(broken)
                }
                j->doneCount++;
                if (ctx.shouldYield())
                    break;
            }
        }
        j->busyNs += ns(Clock::now() - t0);
        lk.lock();
        j->active--;
        if (j->nextIndex >= j->count || j->cancel || j->failed)
        {
            unlink(raw);
            if (j->active == 0)
            {
                j->parallel = false;
                j->progress = j->progressTo.load();
                if (j->cancel)
                    finish(lk, j, Status::Cancelled);
                else if (j->failed)
                    finish(lk, j, Status::Failed);
                else
                    link(raw, true); // its next step: first in line
            }
        }
        return;
    }

    unlink(raw);
    if (j->started == Clock::time_point{})
        j->started = t0;
    j->status = Status::Running;
    j->active = 1;
    lk.unlock();
    Step s = Step::Failed;
    {
        Inside in;
        do
        {
            if (j->cancel)
                break;
            GMJOBS_TRY { s = j->kernel->step(ctx); }
            GMJOBS_CATCH(broken)
            if (j->failed)
                s = Step::Failed;
        } while (s == Step::More && !ctx.shouldYield());
    }
    j->busyNs += ns(Clock::now() - t0);
    lk.lock();
    j->active = 0;
    if (j->cancel)
        finish(lk, j, Status::Cancelled);
    else if (s == Step::Done || s == Step::Failed)
    {
        if (s == Step::Failed && !j->failed)
        {
            j->failed = true;
            j->out.code = JobFailed;
            if (j->out.message.empty())
                j->out.message = "the job failed";
        }
        finish(lk, j, s == Step::Done ? Status::Done : Status::Failed);
    }
    else
    {
        if (s == Step::Parallel)
        {
            j->count = ctx.parallelCount;
            j->nextIndex = 0;
            j->doneCount = 0;
            if (ctx.parallelCount > 0)
                j->parallel = true;
            else
                j->progress = j->progressTo.load();
        }
        link(raw, true);
#if GMJOBS_THREADS
        // this thread goes on with it; others join
        for (std::uint32_t i = 1; i < ctx.parallelCount && static_cast<int>(i) <= idle_; i++)
            work_.notify_one();
#endif
    }
}

// The job is ours: not linked, no thread inside. Tells everybody exactly once
void Pool::finish(Lock& lk, JobPtr j, Status s)
{
    std::vector<std::pair<JobPtr, Status>> todo;
    todo.emplace_back(std::move(j), s);
    while (!todo.empty())
    {
        JobPtr x = std::move(todo.back().first);
        const Status end = todo.back().second;
        todo.pop_back();
        if (x->finishing || ended(x->status))
            continue;
        x->finishing = true;
        unlink(x.get());
        if (end == Status::Cancelled)
        {
            x->out.code = x->out.code == SourceFailed ? SourceFailed : WasCancelled;
            if (x->out.message.empty())
                x->out.message = "cancelled";
        }
        if (end != Status::Done)
            x->out.data = nullptr;
        lk.unlock();
        std::unique_ptr<Kernel> kernel = std::move(x->kernel);
        if (kernel)
        {
            Inside in;
            GMJOBS_TRY { kernel->finished(x->id, end); }
#if defined(__cpp_exceptions) || defined(__EXCEPTIONS) || defined(_CPPUNWIND)
            catch (...) {}
#endif
        }
        kernel.reset(); // frees what it worked with
        for (auto& d : x->in)
            if (d)
                d->users--;
        std::vector<DataPtr>().swap(x->in);
        lk.lock();

        x->status = end;
        x->endedAt = Clock::now();
        if (x->started == Clock::time_point{})
            x->started = x->endedAt;
        x->progress = end == Status::Done ? 1.0f : x->progress.load();
        x->parallel = false;
        alive_--;
        finishedCount_++;
        for (auto& f : x->onGame)
            onGame_.push_back(std::move(f));
        x->onGame.clear();
        std::vector<FinishFn> tell = std::move(x->onFinish);
        x->onFinish.clear();
        std::vector<JobPtr> next = std::move(x->dependents);
        x->dependents.clear();
        x->sources.clear();
        x->sourceInput.clear();
        if (x->autoRelease)
            release_.emplace_back(frame_, x->id);
        const std::string message = x->out.message;
        const std::uint64_t id = x->id;
        if (!tell.empty())
        {
            lk.unlock(); // callbacks only queue something, but never call out with the lock
            for (auto& f : tell)
                f(id, end, message);
            lk.lock();
        }
        for (auto& d : next)
            if (--d->waiting == 0 && !d->held && d->status == Status::Waiting && !d->finishing)
            {
                const Status t = prepare(*d);
                if (t == Status::Queued)
                    enqueue(d);
                else
                    todo.emplace_back(d, t);
            }
        x->self = nullptr;
#if GMJOBS_THREADS
        ended_.notify_all();
#endif
    }
}

void Pool::worker(int index)
{
#if GMJOBS_THREADS
#if defined(_WIN32)
    SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_BELOW_NORMAL); // the game's own thread comes first
    using Describe = HRESULT(WINAPI*)(HANDLE, PCWSTR);
    if (HMODULE k = GetModuleHandleW(L"kernel32.dll"))
        if (auto f = reinterpret_cast<Describe>(reinterpret_cast<void*>(GetProcAddress(k, "SetThreadDescription"))))
            f(GetCurrentThread(), L"GMJobs");
#elif defined(__APPLE__)
    pthread_set_qos_class_self_np(QOS_CLASS_USER_INITIATED, 0);
    pthread_setname_np("GMJobs");
#elif defined(__linux__)
    pthread_setname_np(pthread_self(), "GMJobs");
#endif
    Lock lk(mutex_);
    while (!stop_ && index < target_)
    {
        Job* j = pick();
        if (j)
        {
            if (j->next || j->parallel)
                if (idle_ > 0)
                    work_.notify_one();
            runJob(lk, j, Clock::time_point{});
            continue;
        }
        idle_++;
        work_.wait(lk);
        idle_--;
    }
#else
    (void)index;
#endif
}

bool Pool::slice(double ms)
{
    if (tInside)
        return false;
    const Clock::time_point end = Clock::now() + std::chrono::duration_cast<Clock::duration>(std::chrono::duration<double, std::milli>(ms));
    Lock lk(mutex_);
    bool any = false;
    while (Job* j = pick())
    {
        any = true;
        runJob(lk, j, end);
        if (Clock::now() >= end)
            break;
    }
    return any;
}

void Pool::frame(double budgetMs)
{
    if (tInside)
        return;
    if (target_ == 0)
        slice(budgetMs);
    std::vector<std::function<void()>> calls;
    std::vector<JobPtr> dropped; // destroyed without the lock
    {
        Lock lk(mutex_);
        frame_++;
        calls.swap(onGame_);
        // Callbacks were queued when the job ended and GML ran them in the frame after: 3 frames later nobody uses it
        std::size_t kept = 0;
        for (auto& r : release_)
        {
            auto it = jobs_.find(r.second);
            if (it == jobs_.end())
                continue;
            if (it->second->keep)
            {
                it->second->autoRelease = false;
                continue;
            }
            if (frame_ < r.first + 4)
                release_[kept++] = r;
            else
            {
                dropped.push_back(it->second);
                jobs_.erase(it);
            }
        }
        release_.resize(kept);
    }
    for (auto& f : calls)
        f();
}

// Something this thread can do so that j gets on: waiting also helps
Job* Pool::runnableFor(Job* j)
{
    Job* r = walk(j, 200, [](Job* x) { return x->linked; });
    return r || target_ > 0 ? r : pick(); // without threads any job is better than none
}

// Waiting on the only thread for a Web Worker would never end: do it here instead
void Pool::takeBack(Job* j)
{
    walk(j, 1000, [this](Job* x) {
        if (x->remote && x->spec.op != kFileReadOp) // only the browser can get a file, and not while this thread waits
        {
            dropRemote(x);
            x->progress = 0;
            link(x, true);
        }
        else if (x->linked && x->started == Clock::time_point{})
            x->started = Clock::now(); // never to a Web Worker
        return false;
    });
}

Status Pool::wait(const JobPtr& j, int timeoutMs)
{
    Lock lk(mutex_);
    if (tInside)
        return j->status;
    const Clock::time_point end = timeoutMs < 0 ? Clock::time_point::max() : Clock::now() + std::chrono::milliseconds(timeoutMs);
    if (remote_)
        takeBack(j.get());
    while (!ended(j->status))
    {
        if (Clock::now() >= end)
            break;
        if (Job* r = runnableFor(j.get()))
        {
            runJob(lk, r, std::min(end, Clock::now() + std::chrono::milliseconds(4)));
            continue;
        }
        if (remote_)
        {
            const bool before = j->linked;
            takeBack(j.get());
            if (j->linked != before || runnableFor(j.get()))
                continue;
        }
#if GMJOBS_THREADS
        if (target_ > 0)
        {
            // a held job can only be released by this thread
            if (j->held)
                break;
            if (timeoutMs < 0)
                ended_.wait_for(lk, std::chrono::milliseconds(2));
            else
                ended_.wait_until(lk, std::min(end, Clock::now() + std::chrono::milliseconds(2)));
            continue;
        }
#endif
        break; // nothing can run here
    }
    return j->status;
}

bool Pool::waitAll(int timeoutMs)
{
    const Clock::time_point end = timeoutMs < 0 ? Clock::time_point::max() : Clock::now() + std::chrono::milliseconds(timeoutMs);
    for (;;)
    {
        JobPtr j;
        {
            Lock lk(mutex_);
            for (auto& p : jobs_)
                if (!ended(p.second->status) && !p.second->held && (!j || p.first < j->id))
                    j = p.second;
        }
        if (!j)
            return true;
        const auto now = Clock::now();
        if (now >= end)
            return false;
        const int left = timeoutMs < 0 ? -1 : static_cast<int>(std::chrono::duration_cast<std::chrono::milliseconds>(end - now).count()) + 1;
        if (!ended(wait(j, left)))
            return false;
    }
}

// ---------------------------------------------------------------------------------------------------------------------
// Questions and changes
// ---------------------------------------------------------------------------------------------------------------------

JobPtr Pool::find(std::uint64_t id)
{
    Lock lk(mutex_);
    auto it = jobs_.find(id);
    return it == jobs_.end() ? nullptr : it->second;
}

Status Pool::status(const JobPtr& j)
{
    Lock lk(mutex_);
    return j->status;
}

bool Pool::cancel(const JobPtr& j)
{
    Lock lk(mutex_);
    if (ended(j->status) || j->finishing)
        return false;
    j->cancel = true;
    if (j->remote)
        dropRemote(j.get());
    if (j->active == 0)
        finish(lk, j, Status::Cancelled);
    return true;
}

int Pool::cancelAll()
{
    std::vector<JobPtr> all;
    {
        Lock lk(mutex_);
        for (auto& p : jobs_)
            if (!ended(p.second->status))
                all.push_back(p.second);
    }
    std::sort(all.begin(), all.end(), [](const JobPtr& a, const JobPtr& b) { return a->id > b->id; });
    int n = 0;
    for (auto& j : all)
        n += cancel(j) ? 1 : 0;
    return n;
}

void Pool::destroy(const JobPtr& j)
{
    {
        Lock lk(mutex_);
        j->onFinish.clear();
        jobs_.erase(j->id);
    }
    cancel(j);
}

void Pool::setPriority(const JobPtr& j, int priority)
{
    Lock lk(mutex_);
    priority = std::max(0, std::min(priority, 2));
    if (priority == j->priority)
        return;
    const bool was = j->linked;
    unlink(j.get());
    j->priority = priority;
    if (was)
        link(j.get(), false);
}

void Pool::onFinish(const JobPtr& j, FinishFn f)
{
    {
        Lock lk(mutex_);
        if (!ended(j->status))
        {
            j->onFinish.push_back(std::move(f));
            j->autoRelease = true;
            return;
        }
        if (!j->autoRelease)
        {
            j->autoRelease = true;
            release_.emplace_back(frame_, j->id);
        }
        for (auto& r : release_)
            if (r.second == j->id)
                r.first = frame_; // this callback needs it too
    }
    f(j->id, j->status, j->out.message);
}

void Pool::keep(const JobPtr& j)
{
    Lock lk(mutex_);
    j->keep = true;
}

double Pool::progress(const JobPtr& j)
{
    Lock lk(mutex_);
    if (ended(j->status))
        return j->progress;
    if (!j->parallel || j->count == 0)
        return j->progress;
    const double f = static_cast<double>(j->doneCount) / j->count;
    return j->progress + (j->progressTo - j->progress) * std::min(1.0, f);
}

Outcome Pool::outcome(const JobPtr& j)
{
    Lock lk(mutex_);
    return ended(j->status) ? j->out : Outcome{};
}

double Pool::milliseconds(const JobPtr& j, bool wall)
{
    Lock lk(mutex_);
    if (!wall)
        return static_cast<double>(j->busyNs) / 1e6;
    if (j->started == Clock::time_point{})
        return 0;
    return static_cast<double>(ns((ended(j->status) ? j->endedAt : Clock::now()) - j->started)) / 1e6;
}

Info Pool::info()
{
    Lock lk(mutex_);
    Info i;
    i.workers = target_;
    i.cpus = cpus();
    i.webWorkers = remote_ ? remoteSlots_ : 0;
    i.jobs = static_cast<int>(jobs_.size());
    i.finished = finishedCount_;
    for (auto& p : jobs_)
        switch (p.second->status)
        {
        case Status::Waiting: i.waiting++; break;
        case Status::Queued: i.queued++; break;
        case Status::Running: i.running++; break;
        default: break;
        }
    return i;
}

void Pool::setWorkers(int n)
{
#if GMJOBS_THREADS
    if (tInside)
        return;
    std::vector<std::thread> gone;
    {
        Lock lk(mutex_);
        const int want = n < 0 ? std::max(1, cpus() - 1) : std::min(n, 64);
        target_ = want;
        while (static_cast<int>(threads_.size()) > want)
        {
            gone.push_back(std::move(threads_.back()));
            threads_.pop_back();
        }
        if (want > 0 && alive_ > 0)
            startThreads();
        work_.notify_all();
    }
    for (auto& t : gone)
        t.join();
#else
    (void)n;
#endif
}

// The end of the game: file writes (and what they need) still finish, everything else is cancelled
void Pool::shutdown(int fileTimeoutMs)
{
    std::vector<JobPtr> writes, all;
    {
        Lock lk(mutex_);
        hold_ = false;
        for (auto& p : jobs_)
        {
            p.second->onFinish.clear(); // nobody is left to listen
            if (!ended(p.second->status))
            {
                all.push_back(p.second);
                if (p.second->spec.op == 1 /* OpFileWrite */ && !p.second->held)
                    writes.push_back(p.second);
            }
        }
    }
    std::unordered_set<Job*> needed;
    {
        Lock lk(mutex_);
        for (auto& w : writes)
            walk(w.get(), static_cast<std::size_t>(-1), [&](Job* x) {
                needed.insert(x);
                return false;
            });
    }
    for (auto& j : all)
        if (needed.count(j.get()) == 0)
            cancel(j);
    const Clock::time_point end = Clock::now() + std::chrono::milliseconds(fileTimeoutMs);
    for (auto& w : writes)
    {
        const auto left = std::chrono::duration_cast<std::chrono::milliseconds>(end - Clock::now()).count();
        wait(w, static_cast<int>(std::max<long long>(0, left)));
    }
    cancelAll();
#if GMJOBS_THREADS
    std::vector<std::thread> gone;
    {
        Lock lk(mutex_);
        stop_ = true;
        gone.swap(threads_);
        work_.notify_all();
    }
    for (auto& t : gone)
        t.join();
#endif
    std::unordered_map<std::uint64_t, JobPtr> dropped;
    {
        Lock lk(mutex_);
        stop_ = false;
        dropped.swap(jobs_);
        release_.clear();
        onGame_.clear();
    }
}

// ---------------------------------------------------------------------------------------------------------------------
// Web Workers
// ---------------------------------------------------------------------------------------------------------------------

void Pool::setRemote(Remote* r, int slots)
{
    Lock lk(mutex_);
    remote_ = r;
    remoteSlots_ = slots;
}

void Pool::remoteProgress(std::uint64_t id, int attempt, float p)
{
    Lock lk(mutex_);
    auto it = jobs_.find(id);
    if (it != jobs_.end() && it->second->remote == attempt)
        it->second->progress = p;
}

// s = None: the worker broke, run it here
void Pool::remoteDone(std::uint64_t id, int attempt, Status s, Outcome o)
{
    Lock lk(mutex_);
    auto it = jobs_.find(id);
    if (it != jobs_.end() && it->second->remote == attempt && attempt != 0)
    {
        const JobPtr j = it->second;
        if (j->spec.op >= kFirstRemoteOp)
            remoteBusy_--;
        if (s == Status::None)
        {
            j->remote = 0;
            link(j.get(), true);
        }
        else
        {
            j->remote = 0;
            j->out = std::move(o);
            j->failed = s == Status::Failed;
            finish(lk, j, s);
        }
    }
    // the next one for the free worker, now and not in the next frame
    for (int p = 2; p >= 0 && remoteBusy_ < remoteSlots_; p--)
        for (Job* j = head_[p]; j && remoteBusy_ < remoteSlots_;)
        {
            Job* next = j->next;
            if (wantsRemote(j))
                sendRemote(j);
            j = next;
        }
}

} // namespace gmjobs
