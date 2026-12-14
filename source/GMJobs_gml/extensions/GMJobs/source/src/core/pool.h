// GMJobs: the worker pool. Nothing here knows GameMaker.
//
// A job is a Kernel: step() is called by one thread at a time until it says Done. step() may return Parallel after
// ctx.parallel(count): run(index) is then called for every index by any free threads, and step() again afterwards. No
// thread ever waits for another one inside a job, so a job can't deadlock the pool, and the same kernels run in slices of a
// few milliseconds on the game thread when there are no threads (HTML5, or jobs_set_workers(0)).
#pragma once

#include <atomic>
#include <chrono>
#include <condition_variable>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <functional>
#include <memory>
#include <mutex>
#include <string>
#include <thread>
#include <unordered_map>
#include <vector>

#if defined(__EMSCRIPTEN__)
#define GMJOBS_THREADS 0
#else
#define GMJOBS_THREADS 1
#endif

namespace gmjobs
{

using Clock = std::chrono::steady_clock;

enum Err
{
    Ok = 0,
    InvalidHandle = -1,
    InvalidArgument = -2,
    OutOfMemory = -3,
    NotFinished = -4,
    NotSupported = -5,
    FileNotFound = -6,
    FileFailed = -7,
    BadData = -8,
    WasCancelled = -9,
    SourceFailed = -10,
    TooLate = -11,
    BufferTooSmall = -12,
    Busy = -13,
    JobFailed = -14
};

enum class Status { None = 0, Waiting = 1, Queued = 2, Running = 3, Done = 4, Failed = 5, Cancelled = 6 };
inline bool ended(Status s) { return s >= Status::Done; }

// ---------------------------------------------------------------------------------------------------------------------
// Memory blocks
// ---------------------------------------------------------------------------------------------------------------------

struct Data
{
    std::uint8_t* p = nullptr;
    std::size_t size = 0;
    std::int32_t width = 0, height = 0; // of an image or grid, when a job knows them
    std::atomic<int> users{0};          // unfinished jobs that read it
    bool once = false;                  // jobs_source: its number is gone after one job

    ~Data();
    // nullptr when there is not enough memory. zero = false leaves the bytes undefined
    static std::shared_ptr<Data> create(std::size_t size, bool zero = true);
    // Shrinks or grows, keeping the content. false = no memory, nothing changed
    bool resize(std::size_t n);
    static std::atomic<std::int64_t> totalBytes;
    static std::atomic<std::int32_t> totalBlocks;
};
using DataPtr = std::shared_ptr<Data>;

// ---------------------------------------------------------------------------------------------------------------------
// Kernels
// ---------------------------------------------------------------------------------------------------------------------

enum class Step { Failed = -1, Done = 0, More = 1, Parallel = 2 };

class Pool;
struct Job;

// What a kernel sees of its job
struct Ctx
{
    Job* job = nullptr;
    Pool* pool = nullptr;
    Clock::time_point deadline{}; // zero = none
    std::uint32_t parallelCount = 0;

    std::uint64_t id() const;
    const std::vector<DataPtr>& in() const;
    DataPtr input(std::size_t i = 0) const { return i < in().size() ? in()[i] : nullptr; }
    Step parallel(std::uint32_t count, float from = -1, float to = -1); // the progress this part covers
    bool cancelled() const;
    bool shouldYield() const;
    void progress(double p);
    Step fail(int code, std::string message); // from step() and run()
    Step noMemory() { return fail(OutOfMemory, "not enough memory"); }
    void result(DataPtr d);
    void text(std::string s);
    void value(int index, double v);
};

struct Kernel
{
    virtual ~Kernel() = default;
    virtual Step step(Ctx& ctx) = 0;
    virtual void run(Ctx&, std::uint32_t) {}
    virtual void finished(std::uint64_t, Status) {} // exactly once, any thread
    virtual bool wantsFailedSources() const { return false; } // a group looks at them itself
};

constexpr int kValues = 8;

// What a finished job leaves behind
struct Outcome
{
    int code = Ok;
    std::string message, text;
    DataPtr data;
    double values[kValues] = {};
};

// A built-in job as plain values: how GML asks for it, and how it travels to a Web Worker
struct Spec
{
    int op = 0;
    double n[12] = {};
    std::string s1, s2, s3;
    std::vector<double> list;
};

using FinishFn = std::function<void(std::uint64_t id, Status, const std::string& message)>;

struct Job
{
    std::uint64_t id = 0;
    std::string name;
    std::unique_ptr<Kernel> kernel;
    Spec spec;             // op 0 = not a built-in
    std::vector<DataPtr> in;

    // guarded by the pool's mutex
    Status status = Status::Waiting;
    int priority = 1;
    bool held = false, linked = false, parallel = false, finishing = false, keep = false, autoRelease = false;
    int remote = 0;        // run by a Web Worker: the number of this attempt
    int waiting = 0;       // sources that have not ended
    int active = 0;        // threads inside it
    std::vector<std::shared_ptr<Job>> sources;
    std::vector<int> sourceInput; // index into `in` that a source's result fills, -1 = only an order
    std::vector<std::shared_ptr<Job>> dependents;
    std::vector<FinishFn> onFinish;
    std::vector<std::function<void()>> onGame; // game thread, later
    Outcome out;
    Clock::time_point submitted{}, started{}, endedAt{};
    Job *prev = nullptr, *next = nullptr; // queue
    std::shared_ptr<Job> self;            // while linked or running

    // any thread
    std::atomic<bool> cancel{false};
    std::atomic<std::uint32_t> count{0}, nextIndex{0}, doneCount{0};
    std::atomic<float> progress{0}, progressTo{0};
    std::atomic<std::int64_t> busyNs{0};
    std::mutex failMutex; // fail() from run()
    std::atomic<bool> failed{false};
};
using JobPtr = std::shared_ptr<Job>;

struct Source
{
    JobPtr job;   // one of the two
    DataPtr data;
    bool onlyAfter = false;
    bool anyEnd = false; // with onlyAfter: also when that job failed or was cancelled
};

constexpr int kFileReadOp = 2, kFirstRemoteOp = 10; // kernels.h: Op. A browser fetches files; from 10 on Web Workers can help

struct Submit
{
    std::string name;
    std::unique_ptr<Kernel> kernel;
    Spec spec;
    std::vector<Source> sources;
    int priority = -1; // -1 = the default
    bool keep = false;
    FinishFn onFinish;
    std::function<void()> onGame;
};

// Sends jobs to Web Workers and fetches files (HTML5). Calls come on the game thread with the pool's mutex held. After cancel()
// it must not report that attempt any more
struct Remote
{
    virtual ~Remote() = default;
    virtual void start(Job& job, int attempt) = 0;
    virtual void cancel(Job& job, int attempt) = 0;
};

struct Info
{
    int workers = 0, cpus = 0, webWorkers = 0;
    int waiting = 0, queued = 0, running = 0, jobs = 0;
    std::int64_t finished = 0;
};

class Pool
{
public:
    Pool();

    JobPtr submit(Submit s); // nullptr = no memory
    JobPtr find(std::uint64_t id);
    Status status(const JobPtr& j);
    bool cancel(const JobPtr& j);
    int cancelAll();
    void destroy(const JobPtr& j);
    void setPriority(const JobPtr& j, int priority);
    void setDefaultPriority(int p) { defaultPriority_ = p; }
    int defaultPriority() const { return defaultPriority_; }
    int addDependency(const JobPtr& j, const JobPtr& other);
    void onFinish(const JobPtr& j, FinishFn f);
    void keep(const JobPtr& j);
    void hold(bool on);
    bool isHolding() const { return hold_; }
    double progress(const JobPtr& j);
    Outcome outcome(const JobPtr& j);
    double milliseconds(const JobPtr& j, bool wall);
    Status wait(const JobPtr& j, int timeoutMs); // < 0 = for ever
    bool waitAll(int timeoutMs);

    // Once per frame on the game thread: slices without threads, game-thread callbacks, forgets finished jobs
    void frame(double budgetMs);
    // Runs steps on this thread until the time is over; false = there was nothing to run
    bool slice(double ms);
    void setWorkers(int n); // -1 = automatic
    int workers() const { return target_; }
    static int cpus();
    void shutdown(int fileTimeoutMs);
    Info info();

    void setRemote(Remote* r, int slots);
    void remoteDone(std::uint64_t id, int attempt, Status s, Outcome o);
    void remoteProgress(std::uint64_t id, int attempt, float p);

    std::uint64_t newId() { return ++lastId_; } // jobs and data share the numbers

private:
    friend struct Ctx;
    using Lock = std::unique_lock<std::mutex>;

    void link(Job* j, bool front);
    void unlink(Job* j);
    void updateUrgent();
    Job* pick();
    Status prepare(Job& j);
    void ready(Lock& lk, const JobPtr& j); // every source has ended
    void enqueue(const JobPtr& j);
    void runJob(Lock& lk, Job* j, Clock::time_point deadline);
    void finish(Lock& lk, JobPtr j, Status s);
    Job* runnableFor(Job* j);
    void worker(int index);
    void startThreads();
    void takeBack(Job* j);
    void sendRemote(Job* j);
    void dropRemote(Job* j);
    bool wantsRemote(const Job* j) const;

    std::mutex mutex_;
    std::condition_variable work_, ended_;
    Job* head_[3] = {};
    Job* tail_[3] = {};
    std::atomic<int> urgent_{-1}; // the highest priority that waits
    std::unordered_map<std::uint64_t, JobPtr> jobs_;
    std::atomic<std::uint64_t> lastId_{0};
    std::vector<std::thread> threads_;
    int target_ = 0;
    [[maybe_unused]] int idle_ = 0;
    unsigned picks_ = 0;
    int defaultPriority_ = 1;
    bool hold_ = false, stop_ = false;
    int alive_ = 0; // unfinished jobs
    std::int64_t finishedCount_ = 0;
    std::uint64_t frame_ = 0;
    std::vector<std::pair<std::uint64_t, std::uint64_t>> release_; // frame, job
    std::vector<std::function<void()>> onGame_;
    Remote* remote_ = nullptr;
    int remoteSlots_ = 0, remoteBusy_ = 0, remoteAttempt_ = 0;
};

Pool& pool(); // never destroyed: its threads may outlive static destructors

} // namespace gmjobs
