// GMJobs: the built-in jobs. Every one is a Kernel made from a Spec, so it can run on threads, in slices, or in a Web Worker.
#pragma once

#include "pool.h"

#include <cmath>
#include <limits>

namespace gmjobs
{

enum Op
{
    OpFileWrite = 1, // pool.cpp's shutdown knows this number
    OpFileRead = 2,
    OpGroup = 3,
    OpSort = kFirstRemoteOp, // from here on: no files, so a Web Worker can do them
    OpFilter,
    OpMath,
    OpStats,
    OpHash,
    OpCompress,
    OpDecompress,
    OpJson,
    OpResize,
    OpBlur,
    OpConvert,
    OpColorMatrix,
    OpEncodePng,
    OpDecodePng,
    OpGridDistance,
    OpGridFlow,
    OpGridPath,
    OpGridSdf
};

// nullptr = unknown op
std::unique_ptr<Kernel> makeKernel(const Spec& s);
const char* opName(int op);

std::unique_ptr<Kernel> makeNumbers(const Spec& s);
std::unique_ptr<Kernel> makeBytes(const Spec& s);
std::unique_ptr<Kernel> makeImage(const Spec& s);
std::unique_ptr<Kernel> makeGrid(const Spec& s);
std::unique_ptr<Kernel> makeJson(const Spec& s);

// Checks a program for jobs_math; false = error says why
bool checkMath(const Spec& s, std::size_t sources, std::string& error);

// ---------------------------------------------------------------------------------------------------------------------
// Numbers. The types are GameMaker's buffer_* constants
// ---------------------------------------------------------------------------------------------------------------------

enum Type { U8 = 1, S8 = 2, U16 = 3, S16 = 4, U32 = 5, S32 = 6, F32 = 8, F64 = 9 };

inline int typeSize(int t)
{
    switch (t)
    {
    case U8:
    case S8: return 1;
    case U16:
    case S16: return 2;
    case U32:
    case S32:
    case F32: return 4;
    case F64: return 8;
    default: return 0;
    }
}

template<class T>
inline T get(const void* p)
{
    T v;
    std::memcpy(&v, p, sizeof v);
    return v;
}
template<class T>
inline void put(void* p, T v)
{
    std::memcpy(p, &v, sizeof v);
}

inline double loadNumber(int t, const std::uint8_t* p)
{
    switch (t)
    {
    case U8: return *p;
    case S8: return static_cast<std::int8_t>(*p);
    case U16: return get<std::uint16_t>(p);
    case S16: return get<std::int16_t>(p);
    case U32: return get<std::uint32_t>(p);
    case S32: return get<std::int32_t>(p);
    case F32: return static_cast<double>(get<float>(p));
    case F64: return get<double>(p);
    default: return 0;
    }
}

// Whole numbers are rounded to the nearest (halves away from zero) and kept inside the type's range; NaN becomes 0
template<class T>
inline T toWhole(double v)
{
    constexpr double lo = static_cast<double>(std::numeric_limits<T>::min()), hi = static_cast<double>(std::numeric_limits<T>::max());
    if (!(v > lo))
        return v == v ? std::numeric_limits<T>::min() : T(0);
    if (v >= hi)
        return std::numeric_limits<T>::max();
    return static_cast<T>(v < 0 ? v - 0.5 : v + 0.5);
}

inline void storeNumber(int t, std::uint8_t* p, double v)
{
    switch (t)
    {
    case U8: *p = toWhole<std::uint8_t>(v); break;
    case S8: put(p, toWhole<std::int8_t>(v)); break;
    case U16: put(p, toWhole<std::uint16_t>(v)); break;
    case S16: put(p, toWhole<std::int16_t>(v)); break;
    case U32: put(p, toWhole<std::uint32_t>(v)); break;
    case S32: put(p, toWhole<std::int32_t>(v)); break;
    case F32: put(p, static_cast<float>(v)); break;
    case F64: put(p, v); break;
    default: break;
    }
}

inline std::uint32_t chunksOf(std::size_t n, std::size_t grain) { return static_cast<std::uint32_t>((n + grain - 1) / grain); }

// ---------------------------------------------------------------------------------------------------------------------
// Checksums and deflate, shared by compression and PNG
// ---------------------------------------------------------------------------------------------------------------------

std::uint32_t crc32(std::uint32_t crc, const std::uint8_t* p, std::size_t n);
std::uint32_t crc32Combine(std::uint32_t a, std::uint32_t b, std::size_t lengthB);
std::uint32_t adler32(std::uint32_t a, const std::uint8_t* p, std::size_t n);
std::uint32_t adler32Combine(std::uint32_t a, std::uint32_t b, std::size_t lengthB);

// Deflates blocks of 128 KB apart from each other, so that threads share the work. Together they are one valid stream
struct DeflateBlocks
{
    static constexpr std::size_t kBlock = 128 * 1024;
    const std::uint8_t* src = nullptr;
    std::size_t size = 0;
    int level = 6;
    bool wantCrc = false; // of the plain bytes
    std::vector<std::vector<std::uint8_t>> out;
    std::vector<std::uint32_t> adler, crc;

    void begin(const std::uint8_t* p, std::size_t n, int lvl);
    std::uint32_t count() const { return size ? chunksOf(size, kBlock) : 1; }
    bool run(std::uint32_t i); // false = no memory
    std::size_t total() const;
    std::uint32_t adlerOfAll() const;
    std::uint32_t crcOfAll() const;
};

// Inflates in steps
struct Inflater
{
    Inflater() = default;
    Inflater(const Inflater&) = delete;
    Inflater& operator=(const Inflater&) = delete;
    ~Inflater();
    enum Result { Broken = -1, Finished = 0, Going = 1, TooBig = 2, NoMemory = 3 };
    bool begin(const std::uint8_t* p, std::size_t n, bool zlib, std::size_t guess, std::size_t max); // false = no memory
    Result step(); // up to 128 KB of output
    DataPtr out;
    std::size_t done = 0, used = 0;

private:
    void* state_ = nullptr;
    const std::uint8_t* in_ = nullptr;
    std::size_t size_ = 0, max_ = 0;
    bool zlib_ = false;
};

} // namespace gmjobs
