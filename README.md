# GMJobs

![A million points on the lines of a strange attractor, in the demo](docs/million.jpg)

Work on other threads for GameMaker. GML runs on one thread, so a long sort, a save game or a big grid makes the game stand still. GMJobs
does such work on the processor's other cores while the game goes on drawing. Every function starts with `jobs_`.

- **Numbers:** sort, filter, statistics, and `jobs_math`: your own formula over a million records.
- **Bytes:** CRC32, MD5, SHA-1, SHA-256, XXH64; zlib, gzip and deflate.
- **Files:** reading and writing, with no half-written save games.
- **JSON** into one compact block, read piece by piece.
- **Images:** resize, blur, convert, colour matrix, PNG.
- **Grids:** distances, flow fields for crowds, paths (A*), distance fields.
- **Order:** chains, groups, priorities, cancelling, progress, and callbacks that always come on the game's thread.
- **For other extensions:** a small [C API](docs/NATIVE_API.md) to run their own C++ on the same threads.

```gml
// a save game: compressed and written without a hitch
jobs_file_write("save.gz", jobs_compress(jobs_source_text(json_stringify(global.save)), JobsCompression.Gzip, 6),
    function(_job, _status, _message) { show_debug_message(_status == JobsStatus.Done ? "saved" : _message); });

// 20,000 bullets, in a buffer of x, y, vx, vy
jobs_math(jobs_source(bullets), "x:f32 y:f32 vx:f32 vy:f32", "x += vx * p0; y += vy * p0", [delta_time / 1000000],
    function(_job, _status) { if (_status == JobsStatus.Done) jobs_data_to_buffer(_job, 0, -1, bullets, 0); });

// a hundred enemies, one map of directions
var _distance = jobs_grid_distance(jobs_source(walls), 80, 45, [player_x div 16, player_y div 16], true, 0);
jobs_grid_flow(_distance, 80, 45, function(_job, _status) { if (_status == JobsStatus.Done) flow = jobs_result_buffer(_job); });
```

## When to use it

**A good choice for:**

- Heavy work without a pause: the game waited 0.12 ms instead of 5.5 ms to sort 10,000 numbers on our Windows PC.
- Paths and direction maps for crowds, big JSON files, image work and checksums while the game keeps drawing.
- Safe saves: the file is written beside the old one, so a crash leaves the old save whole.

**Better with something else:**

- Small work, such as sorting under 200 numbers: plain GML is quicker than starting a job.
- Only saving a file in the background: buffer_save_async is built in, and in browsers this extension can't write files.
- Moving instances, collisions and drawing: GML stays on one thread, and a job works only on copies of your data.

## Status

| Platform | Built | Verified |
|---|---|---|
| Windows x64 | yes | autotest 713/0 (i7-7700HQ, 7 threads) |
| macOS (arm64, x86_64) | yes | autotest 713/0 (M1, 7 threads, 2026-12-31). x86_64 not run |
| Linux x64 | yes | autotest 713/0 (Ubuntu 24.04 VM, 3 threads), core test |
| HTML5 | yes | autotest 667/0 (headless Edge, 4 Web Workers). No other browser; no file writing |
| Android arm64, x86_64, armv7 | yes, 16 KB pages | autotest 713/0 on a real Pixel 9 (Android 17) and on the Android 15 emulator (arm64). x86_64 and armv7 not run |
| iOS 15+ (device, simulator) | yes | autotest 713/0 on a real iPhone 13; the C API also runs jobs on threads in the iOS 27 simulator (`tests/client_ios.sh`) |

"Core test" is the C++ without GameMaker (`tests/run.sh`): 1,846 checks, also with the thread and address sanitizers on the Mac (no reports).
The C API was tested from a separate library that doesn't link to GMJobs (`tests/client.sh`) on macOS, Windows and Linux, and linked into one
program, with and without GMJobs, for iOS (`tests/client_ios.sh`).

## What happens to my buffers

A job never touches a GameMaker buffer.

- `jobs_source(buffer)` copies the bytes **at once**. From the next line on you may write to the buffer, resize it or delete it; the job works on its copy.
- The result stays in native memory until you copy it out with `jobs_data_to_buffer`, `jobs_result_buffer` or `jobs_result_array`.
  A buffer that is gone by then is an ordinary error in your own callback, never a crash in a thread.
- A `jobs_source` is for **one** job, which frees it. It is used up even if the function refuses its other arguments. For data that several
  jobs read, make a block with `jobs_data_from_buffer` and free it with `jobs_data_destroy`; jobs still reading it are not disturbed, and
  `jobs_data_write` answers `Busy` meanwhile.
- `jobs_source(buffer)` takes the whole buffer. For a growing buffer give offset and size (`buffer_tell`), because its size is larger than what you wrote.

The copy is the price: about 0.1 ms per megabyte on the Mac, 1 ms on an older PC.

## Jobs

- Starting one returns a number above 0, or a negative `JobsError`; `jobs_last_error()` says why. Numbers are never used again.
- The callback, `function(job, status, message)`, comes exactly once, in a later frame, never inside the function that started the job.
- Jobs with a callback, or used as a source, are forgotten a few frames after they ended. `jobs_keep(job)` keeps one, `jobs_data_take(job)`
  keeps only its result, without copying. Destroy all others with `jobs_destroy`, or their results stay in memory.
- **Chains:** use a job as the source of the next one. A chain in which one job fails ends with `SourceFailed`; behind a cancelled job the rest is cancelled too.
- **Cancelling** takes effect between two steps, normally in less than a millisecond.
- **Waiting:** `jobs_wait(job, milliseconds)` blocks the game and helps with the work.
- **The end of the game:** files being written are finished, with everything they need. All else is cancelled without callbacks.
- Threads: one less than the processor has cores (`jobs_set_workers`). With 0, jobs run in slices on the game's thread,
  `jobs_set_frame_budget` milliseconds per frame.

Copy these scripts with the extension: `GMJobs_API`, `GMJobs_Tools`, `ExtensionCore_api` and `ExtensionCore_exports`, plus the `ExtensionCore` extension.
`GMJobs_Tools` is needed: it runs the callbacks every frame.

## When is a job worth it?

Less data than this is better done in GML. Two limits: from the first on, the frame is shorter with a job; from the second on, the result is there
sooner even if the game does nothing but wait for it.

Frame shorter from / faster from:

| Work (against) | Windows | Mac M1 | HTML5 |
|---|---|---|---|
| sort numbers (array_sort) | 200 numbers / 200 | 200 numbers / 400 | 100 numbers / 200 |
| move records (a loop) | 40 records / 70 | 30 records / 40 | 200 records / 300 |
| sum, smallest, largest (a loop) | 20 numbers / 30 | 20 numbers / 40 | 300 numbers / 900 |
| keep some (a loop) | 40 numbers / 60 | 50 numbers / 80 | 300 numbers / 1,000 |
| distances on a grid (a loop) | under 100 cells / under 100 | under 100 cells / under 100 | 100 cells / 300 |
| invert an image (a loop) | 20 pixels / 30 | 20 pixels / 30 | 70 pixels / 200 |
| compress (buffer_compress) | 500 bytes / 30,000 | 100 bytes / over 8,000,000 | under 100 bytes / under 100 |
| SHA-1 (buffer_sha1) | 3,000 bytes / 20,000 | 600 bytes / 7,000 | under 100 bytes / under 100 |
| JSON (json_parse) | 100 bytes / 200 | 100 bytes / 100 | 100 bytes / 100 |

All numbers, how they were measured, and Windows and HTML5: [docs/BENCHMARK.md](docs/BENCHMARK.md). The VM was measured; with YYC, loops are faster and the limits
higher. Compression and SHA-1 already are native code in GameMaker, so there a job isn't faster, but the game doesn't stand still.

Fewer, larger jobs are better than many small ones: starting one costs about 0.01 to 0.1 ms.

## HTML5

A browser can share memory between threads only on pages that the server sends with two special headers (COOP and COEP). Most game portals don't send them, so
GMJobs doesn't need them. Instead:

- Jobs with 4 KB of data or more go to **Web Workers**, up to 4, each with its own copy of the WebAssembly module. The data is copied there and back, so very
  large inputs cost more time on the game's thread than elsewhere. One job runs on one worker: it isn't split over several.
- Smaller jobs, the C API's jobs, and all jobs where the page forbids workers run **in slices** on the game's thread, 4 ms per frame.
- `jobs_wait` on a job that a worker has takes it back and does it on the game's thread.
- `jobs_file_read` downloads included files. It can't be waited for with `jobs_wait`, and it doesn't see files the game saved itself.
  `jobs_file_write` and `jobs_file_append` answer `NotSupported`: use `buffer_save_async`.
- Needs a browser of 2023 or later (WebAssembly with SIMD). It adds 138 KB to the download (gzipped). Only Edge was tested.

## Things to know

- **Android:** included files stay inside the APK, where only GameMaker's own functions reach them. To read one with `jobs_file_read`, save a copy first:
  `buffer_load`, then `buffer_save` under the same name. Files in the save area work as everywhere.
- **Writing** goes to a second file that gets the name at the end, so a crash leaves the old save game whole. Jobs on the same file run in the order you started them, so a read after a write sees the new data.
- `jobs_decompress`: set `max_size` for data from other players, or a few bytes can become 2 GB.
- `jobs_image_*` wants RGBA as `buffer_get_surface` gives it. Surfaces exist only on the game's thread: `jobs_source_surface` and `jobs_result_surface` do
  the copying, and reading a surface back is slow.
- `jobs_json_to_struct` makes structs on the game's thread. Take only the part you need now.
- [The language of jobs_math](docs/MATH.md), and where it differs from GML. [The JSON block](docs/JSON_FORMAT.md).

Every function is described in [docs/extgen_docs.js](docs/extgen_docs.js) and in
[spec.gmidl](source/GMJobs_gml/extensions/GMJobs/source/spec.gmidl).

## Demo

[source/GMJobs_gml/GMJobs.yyp](source/GMJobs_gml/GMJobs.yyp): 1 a crowd on a flow field, 2 a hundred thousand particles without a GML loop, 3 blur, resize and PNG,
4 the same work with and without stopping the game, 5 the self-test, 6 the benchmark, 7 a million points, which opens first, 8 side by side.

**A million points** (`scr_jb_million`): one `jobs_math` formula moves them along the lines of four strange attractors and works out their colours. The result
has the layout of a vertex buffer and goes to the graphics card as it is. On a Mac mini M1 it takes 12.4 ms on 7 threads, and the page runs at 58 fps (150,000
points in browsers, 250,000 on phones). `GMJOBS_SHOW=1` saves it as pictures, 30 for each second, in the folder `show` of the save folder.

**Side by side** (`scr_jb_race`): six small games with heavy work: saving a world, a crowd that finds its way, leaves in the wind, loading a map while driving,
photos, and distances for every cell. Each one is first played twice in real time, without and with jobs, and every frame's time is written down. Then both
recordings play next to each other, each picture for as long as it was on the screen. Left and right change the game.

`GMJOBS_AUTOTEST=1`, the argument `-autotest`, or `?autotest=1` in a browser runs everything, writes `gmjobs_autotest_log.txt` and pictures to the save folder, and
quits. The log ends with `RESULT=PASS` or `RESULT=FAIL`.

- Windows: `tools/windows/jb_task.ps1`. macOS: `bash tools/mac/jb_run_mac.sh`. HTML5: `bash tools/web/run_web.sh`. Android: `tools/windows/jb_apk.ps1 -Autotest`.
- C++ alone: `tests/run.sh [thread|address]`.

## Building

extgen makes the glue code. Edit `spec.gmidl` and `source/src`, then run `bash tools/mac/extgen.sh`, which also puts the HTML5 fixes back.

- Windows `tools/windows/jb_build.ps1`, Linux `tools/linux/jb_build.sh` (in Ubuntu 22.04), macOS preset `macos-release`.
- Android `tools/windows/jb_android.ps1 -Root <repo> -Ndk <NDK r27+>`, iOS `tools/mac/jb_ios_build.sh`, HTML5 `tools/web/build_wasm.sh`.

## Support

GMJobs is free, also in games that you sell (see the licence). If it helps your game, you can support Kaguva
on Ko-fi: https://ko-fi.com/kaguva. Tips pay for new extensions and test devices. They are never required.

## Licences

GMJobs: free to use, also in games you sell. Your game's credits must say "Uses GMJobs by Kaguva". See [LICENSE](LICENSE). [miniz](https://github.com/richgel999/miniz) 3.0.2: MIT. See [LICENSE](LICENSE): a game that ships the extension must include miniz's notice.
