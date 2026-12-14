# Running your own C or C++ on GMJobs' threads

For other extensions: mesh building, terrain, world generation, path finding. One header, plain C99, nothing to link.

1. Copy [gmjobs.h](../source/GMJobs_gml/extensions/GMJobs/source/src/include/gmjobs.h) into your extension, and
   [gmjobs_local.h](../source/GMJobs_gml/extensions/GMJobs/source/src/include/gmjobs_local.h) if it must also work without GMJobs or
   on HTML5.
2. Call `gmjobs_api()`. It finds the GMJobs library the game has loaded, or gives `NULL`.
3. Fill in a `gmjobs_desc`, and `submit` it.

```cpp
#include "gmjobs.h"

struct Mesh { int row = 0, rows = 0; std::vector<float> vertices; const Voxels* voxels; };

static gmjobs_step GMJOBS_CALL meshStep(gmjobs_ctx* ctx, void* user)
{
    auto* m = static_cast<Mesh*>(user);
    const gmjobs_table* jobs = gmjobs_api();
    while (m->row < m->rows)
    {
        buildRow(*m, m->row++);
        jobs->set_progress(ctx, double(m->row) / m->rows);
        if (jobs->should_yield(ctx))
            return GMJOBS_MORE; // cancelled, or something more urgent waits
    }
    const gmjobs_data out = jobs->data_create(m->vertices.size() * sizeof(float));
    if (!out)
    {
        jobs->set_error(ctx, "not enough memory");
        return GMJOBS_FAILED;
    }
    std::memcpy(jobs->data_pointer(out), m->vertices.data(), jobs->data_size(out));
    jobs->set_result(ctx, out); // GML reads it like the result of any job
    jobs->data_release(out);
    return GMJOBS_DONE;
}

static void GMJOBS_CALL meshEnd(gmjobs_id, int, void* user) { delete static_cast<Mesh*>(user); }

double voxel_mesh_start(...)
{
    const gmjobs_table* jobs = gmjobs_api();
    if (!jobs)
        return 0; // or do the work here, or use gmjobs_local.h
    gmjobs_desc d = GMJOBS_DESC_INIT;
    d.name = "voxel mesh";
    d.step = meshStep;
    d.finish = meshEnd;
    d.user = new Mesh{...};
    return double(jobs->submit(&d));
}
```

The number that comes back is a GML job: `jobs_on_finish(job, function)`, `jobs_result_buffer(job)`, `jobs_cancel(job)`, or the source
of `jobs_compress(job, ...)`.

## The rules

- **One step at a time.** `step` is called again and again, never by two threads at once, until it returns `GMJOBS_DONE`. It may be
  another thread each time, so use no thread-local variables and hold no lock between steps.
- **Short steps.** 0.1 to 1 ms. Cancelling and priorities are looked at between steps. With `jobs_set_workers(0)` the steps run inside the
  game's frames, and a long one is a visible jerk.
- **Never wait inside a step** for another job (`wait` there returns at once). Give the jobs you need in `after`, or split the work
  with `parallel`.
- **Parallel parts.** `ctx->parallel(ctx, count, fn)` and `return GMJOBS_PARALLEL`: `fn` runs once for each index, on as many threads
  as are free, then `step` is called again. Make an index worth 50 microseconds or more, and let each write only its own part.
- **No exceptions out of your functions.** Catch them and use `set_error`.
- **No GameMaker functions** (buffers, the runner interface) in `step`, `parallel` or `finish`: they run on other threads. `game_finish`
  runs on the game's thread.

## Memory

- `user` is yours. `finish` is called exactly once, however the job ended and also when it never started: free it there, unless
  `game_finish` needs it. `game_finish` doesn't come any more when the game ends, so what it would free is then left to the system.
- A block from `data_create` has one reference, yours: give it back with `data_release`. `set_result` and jobs that use the block as a source
  keep their own. Its address stays the same as long as it lives, and it is aligned for doubles.
- A GML buffer may be deleted at any moment: never keep its address for a job. Copy the bytes at the start, in the function GML called.

## When the game or your extension ends

`jobs_shutdown` runs by itself at the end: it cancels, lets running steps end, and calls every `finish`. If your extension is
unloaded or shut down before that, cancel your jobs and `wait` for them first, since their code goes away.

## Platforms

| | How `gmjobs_api()` finds the library |
|---|---|
| Windows | `GetModuleHandle("GMJobs.dll")` |
| macOS | the loaded image called `libGMJobs.dylib`, in capitals or not |
| Linux, Android | `dlopen("libGMJobs.so", RTLD_NOLOAD)` |
| iOS | one symbol, `gmjobs_get_table`: everything is linked into the app itself, see below |
| HTML5 | always `NULL` |

GameMaker may load GMJobs after your extension. Call `gmjobs_api()` when you need it, not while your library loads; it looks again until it finds it.

**iOS:** `gmjobs.h` defines a weak `gmjobs_get_table` that returns `NULL`, and GMJobs' own takes its place when the game has it. So a game links
with or without GMJobs, in any order. Two things follow:

- Include the header in a static library, which is what extgen makes for iOS. In a dynamic framework (`EXT_APPLE_NATIVE_FRAMEWORK`) the
  weak function may be the one that is found, and `gmjobs_api()` is then `NULL`.
- Copies of `gmjobs.h` from before 2026-12-12 only declared the symbol, and a game without GMJobs didn't link. Replace them.

All C names of all extensions meet in the one app. If you carry a C library that others may carry too, rename its functions, as
[gmjobs_miniz.h](../source/GMJobs_gml/extensions/GMJobs/source/third_party/gmjobs_miniz.h) does for miniz, with your own prefix.

**HTML5:** each extension is a WebAssembly module with memory of its own, so one can't call another. `gmjobs_local.h` has the same table
of functions and runs the jobs in slices on the game's thread. Use it whenever `gmjobs_api()` is `NULL`:

```c
const gmjobs_table* jobs = gmjobs_api();
if (!jobs) jobs = gmjobs_local_api();
/* once per frame */ gmjobs_local_frame(4); /* at most 4 ms */
```

Its job numbers are its own: GML's `jobs_*` functions don't know them.

## Versions

`GMJOBS_API_VERSION` changes only when something in the table changes its meaning; then `gmjobs_api()` of an older header keeps working or gives
`NULL`, never a wrong table. New functions go at the end: check `struct_size` before using one that your oldest supported GMJobs may not have.

`tests/client_lib.c` is a complete example, and `tests/client.sh` runs it against the real library. `tests/client_ios.sh` does it for iOS, with and without GMJobs.
