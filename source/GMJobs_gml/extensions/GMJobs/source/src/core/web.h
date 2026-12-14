// GMJobs on HTML5: what the C++ asks of tools/web/bridge.js. Nothing on the other platforms.
#pragma once

#include <cstddef>
#include <cstdint>

#if defined(__EMSCRIPTEN__)

// The game's buffers live outside WebAssembly's memory: the bridge copies just the bytes named here
extern "C" void gmj_reading(const void* p, std::uint32_t bytes);
extern "C" void gmj_written(const void* p, std::uint32_t bytes);
inline void webReading(const void* p, std::size_t n)
{
    if (n)
        gmj_reading(p, static_cast<std::uint32_t>(n));
}
inline void webWritten(const void* p, std::size_t n)
{
    if (n)
        gmj_written(p, static_cast<std::uint32_t>(n));
}

namespace gmjobs
{
void webStart();              // once, before the first job is sent away
int webSetWorkers(int count); // returns the number in use
double webCores(int);
} // namespace gmjobs

#else

inline void webReading(const void*, std::size_t) {}
inline void webWritten(const void*, std::size_t) {}
namespace gmjobs
{
inline void webStart() {}
inline double webCores(int n) { return n; }
} // namespace gmjobs

#endif
