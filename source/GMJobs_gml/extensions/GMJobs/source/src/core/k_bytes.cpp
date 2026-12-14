// GMJobs: jobs over plain bytes: checksums and hashes, compression, files.
#include "kernels.h"

#include "gmjobs_miniz.h"

#include <algorithm>
#include <cstdio>

#if defined(_WIN32)
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#else
#include <sys/stat.h>
#include <sys/types.h>
#endif

namespace gmjobs
{

// ---------------------------------------------------------------------------------------------------------------------
// CRC-32 and Adler-32, also of two halves
// ---------------------------------------------------------------------------------------------------------------------

namespace
{
struct CrcTables
{
    std::uint32_t t[8][256];
    CrcTables()
    {
        for (std::uint32_t i = 0; i < 256; i++)
        {
            std::uint32_t c = i;
            for (int k = 0; k < 8; k++)
                c = (c & 1) ? 0xEDB88320u ^ (c >> 1) : c >> 1;
            t[0][i] = c;
        }
        for (std::uint32_t i = 0; i < 256; i++)
            for (int k = 1; k < 8; k++)
                t[k][i] = (t[k - 1][i] >> 8) ^ t[0][t[k - 1][i] & 255];
    }
};

std::uint32_t timesMatrix(const std::uint32_t* m, std::uint32_t v)
{
    std::uint32_t sum = 0;
    for (; v; v >>= 1, m++)
        if (v & 1)
            sum ^= *m;
    return sum;
}
void squareMatrix(std::uint32_t* to, const std::uint32_t* m)
{
    for (int i = 0; i < 32; i++)
        to[i] = timesMatrix(m, m[i]);
}
} // namespace

std::uint32_t crc32(std::uint32_t crc, const std::uint8_t* p, std::size_t n)
{
    static const CrcTables tables;
    const auto& t = tables.t;
    std::uint32_t c = ~crc;
    for (; n >= 8; n -= 8, p += 8)
    {
        const std::uint32_t a = get<std::uint32_t>(p) ^ c, b = get<std::uint32_t>(p + 4); // little-endian, as every GameMaker target
        c = t[7][a & 255] ^ t[6][(a >> 8) & 255] ^ t[5][(a >> 16) & 255] ^ t[4][a >> 24] ^ t[3][b & 255] ^ t[2][(b >> 8) & 255] ^
            t[1][(b >> 16) & 255] ^ t[0][b >> 24];
    }
    for (; n; n--)
        c = t[0][(c ^ *p++) & 255] ^ (c >> 8);
    return ~c;
}

// The checksum of two blocks in a row from the checksums of each: advances a by lengthB zero bytes
std::uint32_t crc32Combine(std::uint32_t a, std::uint32_t b, std::size_t lengthB)
{
    if (!lengthB)
        return a;
    std::uint32_t even[32], odd[32];
    odd[0] = 0xEDB88320u;
    for (int i = 1; i < 32; i++)
        odd[i] = 1u << (i - 1);
    squareMatrix(even, odd); // two zero bits
    squareMatrix(odd, even); // four
    for (;;)
    {
        squareMatrix(even, odd);
        if (lengthB & 1)
            a = timesMatrix(even, a);
        if (!(lengthB >>= 1))
            break;
        squareMatrix(odd, even);
        if (lengthB & 1)
            a = timesMatrix(odd, a);
        if (!(lengthB >>= 1))
            break;
    }
    return a ^ b;
}

std::uint32_t adler32(std::uint32_t a, const std::uint8_t* p, std::size_t n) { return static_cast<std::uint32_t>(mz_adler32(a, p, n)); }

std::uint32_t adler32Combine(std::uint32_t a, std::uint32_t b, std::size_t lengthB)
{
    constexpr std::uint32_t kBase = 65521;
    const std::uint32_t rem = static_cast<std::uint32_t>(lengthB % kBase);
    std::uint32_t s1 = a & 0xFFFF;
    std::uint32_t s2 = static_cast<std::uint32_t>((static_cast<std::uint64_t>(rem) * s1) % kBase);
    s1 = (s1 + (b & 0xFFFF) + kBase - 1) % kBase;
    s2 = (s2 + (a >> 16) + (b >> 16) + kBase - rem) % kBase;
    return (s2 << 16) | s1;
}

// ---------------------------------------------------------------------------------------------------------------------
// Deflate in independent blocks
// ---------------------------------------------------------------------------------------------------------------------

void DeflateBlocks::begin(const std::uint8_t* p, std::size_t n, int lvl)
{
    src = p;
    size = n;
    level = lvl;
    out.assign(count(), {});
    adler.assign(count(), 1);
    crc.assign(count(), 0);
}

bool DeflateBlocks::run(std::uint32_t i)
{
    const std::size_t from = i * kBlock, n = std::min(kBlock, size - from);
    const bool last = i + 1 == count();
    std::unique_ptr<void, void (*)(void*)> mem(std::malloc(sizeof(tdefl_compressor)), std::free);
    if (!mem)
        return false;
    auto* d = static_cast<tdefl_compressor*>(mem.get());
    std::vector<std::uint8_t>& to = out[i];
    to.reserve(n / 2 + 64);
    auto store = [](const void* buf, int len, void* user) -> mz_bool {
        auto& v = *static_cast<std::vector<std::uint8_t>*>(user);
        const auto* b = static_cast<const std::uint8_t*>(buf);
        v.insert(v.end(), b, b + len);
        return MZ_TRUE;
    };
    const mz_uint flags = tdefl_create_comp_flags_from_zip_params(level, -15, 0);
    tdefl_init(d, store, &to, static_cast<int>(flags));
    const tdefl_status s = tdefl_compress_buffer(d, src + from, n, last ? TDEFL_FINISH : TDEFL_SYNC_FLUSH);
    if (s != (last ? TDEFL_STATUS_DONE : TDEFL_STATUS_OKAY))
        return false;
    if (wantCrc)
        crc[i] = crc32(0, src + from, n);
    else
        adler[i] = adler32(1, src + from, n);
    return true;
}

std::size_t DeflateBlocks::total() const
{
    std::size_t n = 0;
    for (auto& b : out)
        n += b.size();
    return n;
}
std::uint32_t DeflateBlocks::adlerOfAll() const
{
    std::uint32_t a = adler[0];
    for (std::uint32_t i = 1; i < count(); i++)
        a = adler32Combine(a, adler[i], std::min(kBlock, size - i * kBlock));
    return a;
}
std::uint32_t DeflateBlocks::crcOfAll() const
{
    std::uint32_t c = crc[0];
    for (std::uint32_t i = 1; i < count(); i++)
        c = crc32Combine(c, crc[i], std::min(kBlock, size - i * kBlock));
    return c;
}

Inflater::~Inflater() { std::free(state_); }

bool Inflater::begin(const std::uint8_t* p, std::size_t n, bool zlib, std::size_t guess, std::size_t max)
{
    in_ = p;
    size_ = n;
    zlib_ = zlib;
    max_ = max;
    state_ = std::malloc(sizeof(tinfl_decompressor));
    if (!state_)
        return false;
    tinfl_init(static_cast<tinfl_decompressor*>(state_));
    out = Data::create(std::min(std::max<std::size_t>(guess, 4096), max), false);
    return out != nullptr;
}

Inflater::Result Inflater::step()
{
    if (done == out->size)
    {
        if (out->size >= max_)
        {
            // full: fine only when nothing more comes, which the next call says
            std::uint8_t spare;
            std::size_t ni = size_ - used, no = 0;
            const tinfl_status s = tinfl_decompress(static_cast<tinfl_decompressor*>(state_), in_ + used, &ni, out->p ? out->p : &spare,
                                                    out->p + done, &no, (zlib_ ? TINFL_FLAG_PARSE_ZLIB_HEADER | TINFL_FLAG_COMPUTE_ADLER32 : 0) | TINFL_FLAG_USING_NON_WRAPPING_OUTPUT_BUF);
            used += ni;
            return s == TINFL_STATUS_DONE ? Finished : s == TINFL_STATUS_HAS_MORE_OUTPUT ? TooBig : Broken;
        }
        if (!out->resize(std::min(max_, out->size * 2)))
            return NoMemory;
    }
    std::size_t ni = size_ - used, no = std::min<std::size_t>(out->size - done, 128 * 1024);
    const mz_uint32 flags = (zlib_ ? TINFL_FLAG_PARSE_ZLIB_HEADER | TINFL_FLAG_COMPUTE_ADLER32 : 0) | TINFL_FLAG_USING_NON_WRAPPING_OUTPUT_BUF;
    const tinfl_status s = tinfl_decompress(static_cast<tinfl_decompressor*>(state_), in_ + used, &ni, out->p, out->p + done, &no, flags);
    used += ni;
    done += no;
    if (s == TINFL_STATUS_DONE)
        return Finished;
    return s == TINFL_STATUS_HAS_MORE_OUTPUT ? Going : Broken;
}

namespace
{

// ---------------------------------------------------------------------------------------------------------------------
// Hashes
// ---------------------------------------------------------------------------------------------------------------------

inline std::uint32_t rotl(std::uint32_t v, int n) { return (v << n) | (v >> (32 - n)); }
inline std::uint32_t rotr(std::uint32_t v, int n) { return (v >> n) | (v << (32 - n)); }
inline std::uint64_t rotl64(std::uint64_t v, int n) { return (v << n) | (v >> (64 - n)); }
inline std::uint32_t bigEndian(const std::uint8_t* p)
{
    return static_cast<std::uint32_t>(p[0]) << 24 | static_cast<std::uint32_t>(p[1]) << 16 | static_cast<std::uint32_t>(p[2]) << 8 | p[3];
}

struct Hasher
{
    virtual ~Hasher() = default;
    virtual void block(const std::uint8_t* p) = 0; // 64 bytes
    virtual std::string end(const std::uint8_t* rest, std::size_t n, std::uint64_t total) = 0;

protected:
    // MD5 and the SHA family: 0x80, zeros, the length in bits
    void pad(const std::uint8_t* rest, std::size_t n, std::uint64_t total, bool big)
    {
        std::uint8_t last[128] = {};
        if (n)
            std::memcpy(last, rest, n);
        last[n] = 0x80;
        const std::size_t size = n + 9 <= 64 ? 64 : 128;
        for (int i = 0; i < 8; i++)
            last[size - 8 + static_cast<std::size_t>(i)] = static_cast<std::uint8_t>((total * 8) >> (big ? 56 - 8 * i : 8 * i));
        for (std::size_t i = 0; i < size; i += 64)
            block(last + i);
    }
    static std::string hex(const std::uint32_t* h, int words, bool big)
    {
        static const char* digits = "0123456789abcdef";
        std::string s;
        for (int w = 0; w < words; w++)
            for (int i = 0; i < 4; i++)
            {
                const std::uint32_t b = (h[w] >> (big ? 24 - 8 * i : 8 * i)) & 255;
                s += digits[b >> 4];
                s += digits[b & 15];
            }
        return s;
    }
};

struct Md5 : Hasher
{
    std::uint32_t h[4] = {0x67452301u, 0xefcdab89u, 0x98badcfeu, 0x10325476u};
    std::uint32_t k[64];
    Md5()
    {
        for (int i = 0; i < 64; i++)
            k[i] = static_cast<std::uint32_t>(std::floor(std::fabs(std::sin(i + 1.0)) * 4294967296.0));
    }
    void block(const std::uint8_t* p) override
    {
        static const int shift[4][4] = {{7, 12, 17, 22}, {5, 9, 14, 20}, {4, 11, 16, 23}, {6, 10, 15, 21}};
        std::uint32_t a = h[0], b = h[1], c = h[2], d = h[3];
        for (int i = 0; i < 64; i++)
        {
            std::uint32_t f;
            int g;
            switch (i >> 4)
            {
            case 0: f = (b & c) | (~b & d); g = i; break;
            case 1: f = (d & b) | (~d & c); g = (5 * i + 1) & 15; break;
            case 2: f = b ^ c ^ d; g = (3 * i + 5) & 15; break;
            default: f = c ^ (b | ~d); g = (7 * i) & 15; break;
            }
            const std::uint32_t t = d;
            d = c;
            c = b;
            b += rotl(a + f + k[i] + get<std::uint32_t>(p + g * 4), shift[i >> 4][i & 3]);
            a = t;
        }
        h[0] += a; h[1] += b; h[2] += c; h[3] += d;
    }
    std::string end(const std::uint8_t* rest, std::size_t n, std::uint64_t total) override
    {
        pad(rest, n, total, false);
        return hex(h, 4, false);
    }
};

struct Sha1 : Hasher
{
    std::uint32_t h[5] = {0x67452301u, 0xEFCDAB89u, 0x98BADCFEu, 0x10325476u, 0xC3D2E1F0u};
    void block(const std::uint8_t* p) override
    {
        std::uint32_t w[80];
        for (int i = 0; i < 16; i++)
            w[i] = bigEndian(p + i * 4);
        for (int i = 16; i < 80; i++)
            w[i] = rotl(w[i - 3] ^ w[i - 8] ^ w[i - 14] ^ w[i - 16], 1);
        std::uint32_t a = h[0], b = h[1], c = h[2], d = h[3], e = h[4];
        for (int i = 0; i < 80; i++)
        {
            const std::uint32_t f = i < 20 ? ((b & c) | (~b & d)) + 0x5A827999u : i < 40 ? (b ^ c ^ d) + 0x6ED9EBA1u : i < 60 ? ((b & c) | (b & d) | (c & d)) + 0x8F1BBCDCu : (b ^ c ^ d) + 0xCA62C1D6u;
            const std::uint32_t t = rotl(a, 5) + f + e + w[i];
            e = d;
            d = c;
            c = rotl(b, 30);
            b = a;
            a = t;
        }
        h[0] += a; h[1] += b; h[2] += c; h[3] += d; h[4] += e;
    }
    std::string end(const std::uint8_t* rest, std::size_t n, std::uint64_t total) override
    {
        pad(rest, n, total, true);
        return hex(h, 5, true);
    }
};

const std::uint32_t kSha256[64] = {
    0x428a2f98, 0x71374491, 0xb5c0fbcf, 0xe9b5dba5, 0x3956c25b, 0x59f111f1, 0x923f82a4, 0xab1c5ed5, 0xd807aa98, 0x12835b01, 0x243185be, 0x550c7dc3, 0x72be5d74,
    0x80deb1fe, 0x9bdc06a7, 0xc19bf174, 0xe49b69c1, 0xefbe4786, 0x0fc19dc6, 0x240ca1cc, 0x2de92c6f, 0x4a7484aa, 0x5cb0a9dc, 0x76f988da, 0x983e5152, 0xa831c66d,
    0xb00327c8, 0xbf597fc7, 0xc6e00bf3, 0xd5a79147, 0x06ca6351, 0x14292967, 0x27b70a85, 0x2e1b2138, 0x4d2c6dfc, 0x53380d13, 0x650a7354, 0x766a0abb, 0x81c2c92e,
    0x92722c85, 0xa2bfe8a1, 0xa81a664b, 0xc24b8b70, 0xc76c51a3, 0xd192e819, 0xd6990624, 0xf40e3585, 0x106aa070, 0x19a4c116, 0x1e376c08, 0x2748774c, 0x34b0bcb5,
    0x391c0cb3, 0x4ed8aa4a, 0x5b9cca4f, 0x682e6ff3, 0x748f82ee, 0x78a5636f, 0x84c87814, 0x8cc70208, 0x90befffa, 0xa4506ceb, 0xbef9a3f7, 0xc67178f2};

struct Sha256 : Hasher
{
    std::uint32_t h[8] = {0x6a09e667u, 0xbb67ae85u, 0x3c6ef372u, 0xa54ff53au, 0x510e527fu, 0x9b05688cu, 0x1f83d9abu, 0x5be0cd19u};
    void block(const std::uint8_t* p) override
    {
        std::uint32_t w[64];
        for (int i = 0; i < 16; i++)
            w[i] = bigEndian(p + i * 4);
        for (int i = 16; i < 64; i++)
        {
            const std::uint32_t s0 = rotr(w[i - 15], 7) ^ rotr(w[i - 15], 18) ^ (w[i - 15] >> 3), s1 = rotr(w[i - 2], 17) ^ rotr(w[i - 2], 19) ^ (w[i - 2] >> 10);
            w[i] = w[i - 16] + s0 + w[i - 7] + s1;
        }
        std::uint32_t v[8];
        std::memcpy(v, h, sizeof v);
        for (int i = 0; i < 64; i++)
        {
            const std::uint32_t s1 = rotr(v[4], 6) ^ rotr(v[4], 11) ^ rotr(v[4], 25), ch = (v[4] & v[5]) ^ (~v[4] & v[6]);
            const std::uint32_t t1 = v[7] + s1 + ch + kSha256[i] + w[i];
            const std::uint32_t s0 = rotr(v[0], 2) ^ rotr(v[0], 13) ^ rotr(v[0], 22), maj = (v[0] & v[1]) ^ (v[0] & v[2]) ^ (v[1] & v[2]);
            for (int k = 7; k > 0; k--)
                v[k] = v[k - 1];
            v[4] += t1;
            v[0] = t1 + s0 + maj;
        }
        for (int i = 0; i < 8; i++)
            h[i] += v[i];
    }
    std::string end(const std::uint8_t* rest, std::size_t n, std::uint64_t total) override
    {
        pad(rest, n, total, true);
        return hex(h, 8, true);
    }
};

struct Xxh64 : Hasher
{
    static constexpr std::uint64_t P1 = 0x9E3779B185EBCA87ull, P2 = 0xC2B2AE3D27D4EB4Full, P3 = 0x165667B19E3779F9ull, P4 = 0x85EBCA77C2B2AE63ull, P5 = 0x27D4EB2F165667C5ull;
    std::uint64_t v[4] = {P1 + P2, P2, 0, 0 - P1};
    bool any = false;
    static std::uint64_t round(std::uint64_t a, std::uint64_t in) { return rotl64(a + in * P2, 31) * P1; }
    void stripe(const std::uint8_t* p)
    {
        any = true;
        for (int i = 0; i < 4; i++)
            v[i] = round(v[i], get<std::uint64_t>(p + i * 8));
    }
    void block(const std::uint8_t* p) override
    {
        stripe(p);
        stripe(p + 32);
    }
    std::string end(const std::uint8_t* p, std::size_t n, std::uint64_t total) override
    {
        if (n >= 32)
        {
            stripe(p);
            p += 32;
            n -= 32;
        }
        std::uint64_t h = P5;
        if (any)
        {
            h = rotl64(v[0], 1) + rotl64(v[1], 7) + rotl64(v[2], 12) + rotl64(v[3], 18);
            for (std::uint64_t a : v)
                h = (h ^ round(0, a)) * P1 + P4;
        }
        h += total;
        for (; n >= 8; n -= 8, p += 8)
            h = rotl64(h ^ round(0, get<std::uint64_t>(p)), 27) * P1 + P4;
        if (n >= 4)
        {
            h = rotl64(h ^ (get<std::uint32_t>(p) * P1), 23) * P2 + P3;
            p += 4;
            n -= 4;
        }
        for (; n; n--)
            h = rotl64(h ^ (*p++ * P5), 11) * P1;
        h ^= h >> 33;
        h *= P2;
        h ^= h >> 29;
        h *= P3;
        h ^= h >> 32;
        const std::uint32_t w[2] = {static_cast<std::uint32_t>(h >> 32), static_cast<std::uint32_t>(h)};
        return hex(w, 2, true);
    }
};

struct Crc : Hasher
{
    std::uint32_t c = 0;
    void block(const std::uint8_t* p) override { c = crc32(c, p, 64); }
    std::string end(const std::uint8_t* p, std::size_t n, std::uint64_t) override
    {
        c = crc32(c, p, n);
        return hex(&c, 1, true);
    }
};

struct HashKernel : Kernel
{
    static constexpr std::size_t kStep = 128 * 1024;
    std::unique_ptr<Hasher> h;
    std::size_t at = 0;

    explicit HashKernel(const Spec& s)
    {
        switch (static_cast<int>(s.n[0]))
        {
        case 0: h = std::make_unique<Crc>(); break;
        case 1: h = std::make_unique<Md5>(); break;
        case 2: h = std::make_unique<Sha1>(); break;
        case 3: h = std::make_unique<Sha256>(); break;
        default: h = std::make_unique<Xxh64>(); break;
        }
    }
    Step step(Ctx& c) override
    {
        const Data& d = *c.input();
        const std::size_t end = std::min(at + kStep, d.size / 64 * 64);
        for (; at < end; at += 64)
            h->block(d.p + at);
        if (d.size - at >= 64)
        {
            c.progress(static_cast<double>(at) / static_cast<double>(d.size));
            return Step::More;
        }
        const std::string s = h->end(d.p + at, d.size - at, d.size);
        DataPtr out = Data::create(s.size());
        if (!out)
            return c.noMemory();
        std::memcpy(out->p, s.data(), s.size());
        c.text(s);
        c.result(out);
        return Step::Done;
    }
};

// ---------------------------------------------------------------------------------------------------------------------
// Compression. Formats: 0 zlib (what buffer_decompress reads), 1 gzip, 2 raw deflate, 3 automatic (decompress only)
// ---------------------------------------------------------------------------------------------------------------------

struct CompressKernel : Kernel
{
    int format;
    int level;
    int phase = 0;
    DeflateBlocks blocks;

    explicit CompressKernel(const Spec& s) : format(static_cast<int>(s.n[0])), level(static_cast<int>(s.n[1])) {}

    Step step(Ctx& c) override
    {
        const DataPtr in = c.input();
        if (phase == 0)
        {
            phase = 1;
            blocks.wantCrc = format == 1;
            blocks.begin(in->p, in->size, level);
            return c.parallel(blocks.count(), 0, 1);
        }
        const std::size_t head = format == 0 ? 2 : format == 1 ? 10 : 0, tail = format == 0 ? 4 : format == 1 ? 8 : 0;
        DataPtr out = Data::create(head + blocks.total() + tail, false);
        if (!out)
            return c.noMemory();
        std::uint8_t* p = out->p;
        if (format == 0)
        {
            static const std::uint8_t flags[4] = {0x01, 0x5E, 0x9C, 0xDA};
            *p++ = 0x78;
            *p++ = flags[level <= 1 ? 0 : level < 6 ? 1 : level == 6 ? 2 : 3];
        }
        else if (format == 1)
        {
            const std::uint8_t h[10] = {0x1F, 0x8B, 8, 0, 0, 0, 0, 0, static_cast<std::uint8_t>(level >= 9 ? 2 : level == 1 ? 4 : 0), 255};
            std::memcpy(p, h, 10);
            p += 10;
        }
        for (auto& b : blocks.out)
        {
            if (!b.empty())
                std::memcpy(p, b.data(), b.size());
            p += b.size();
        }
        if (format == 0)
        {
            const std::uint32_t a = blocks.adlerOfAll();
            for (int i = 0; i < 4; i++)
                *p++ = static_cast<std::uint8_t>(a >> (24 - 8 * i));
        }
        else if (format == 1)
        {
            put(p, blocks.crcOfAll());
            put(p + 4, static_cast<std::uint32_t>(in->size));
        }
        c.result(out);
        return Step::Done;
    }
    void run(Ctx& c, std::uint32_t i) override
    {
        if (!blocks.run(i))
            c.noMemory();
    }
};

struct DecompressKernel : Kernel
{
    int format;
    double max;
    bool started = false;
    Inflater inflate;
    std::uint32_t crc = 0;
    std::size_t crcAt = 0, start = 0;

    explicit DecompressKernel(const Spec& s) : format(static_cast<int>(s.n[0])), max(s.n[1]) {}

    static std::size_t gzipHeader(const std::uint8_t* p, std::size_t n)
    {
        if (n < 18 || p[0] != 0x1F || p[1] != 0x8B || p[2] != 8 || (p[3] & 0xE0))
            return 0;
        const int flags = p[3];
        std::size_t at = 10;
        if (flags & 4)
            at += 2u + p[10] + p[11] * 256u;
        for (int bit : {8, 16}) // a name, a comment
            if (flags & bit)
            {
                while (at < n && p[at])
                    at++;
                at++;
            }
        if (flags & 2)
            at += 2;
        return at + 8 <= n ? at : 0;
    }

    Step step(Ctx& c) override
    {
        const Data& in = *c.input();
        if (!started)
        {
            started = true;
            if (format == 3)
            {
                if (in.size >= 2 && in.p[0] == 0x1F && in.p[1] == 0x8B)
                    format = 1;
                else
                    format = in.size >= 2 && (in.p[0] & 15) == 8 && (in.p[0] >> 4) <= 7 && ((in.p[0] << 8) | in.p[1]) % 31 == 0 ? 0 : 2;
            }
            std::size_t guess = in.size * 4;
            if (format == 1)
            {
                start = gzipHeader(in.p, in.size);
                if (!start)
                    return c.fail(BadData, "not gzip data");
                const std::size_t said = get<std::uint32_t>(in.p + in.size - 4);
                guess = std::min<std::size_t>(said, in.size * 1032);
            }
            const std::size_t limit = max > 0 ? static_cast<std::size_t>(max) : 0x7FFFFFFFu;
            if (!inflate.begin(in.p + start, in.size - start, format == 0, guess, limit))
                return c.noMemory();
        }
        const Inflater::Result r = inflate.step();
        if (format == 1)
        {
            crc = crc32(crc, inflate.out->p + crcAt, inflate.done - crcAt);
            crcAt = inflate.done;
        }
        switch (r)
        {
        case Inflater::Going: c.progress(static_cast<double>(inflate.used) / static_cast<double>(in.size)); return Step::More;
        case Inflater::NoMemory: return c.noMemory();
        case Inflater::TooBig: return c.fail(BadData, "the data is larger than max_size (" + std::to_string(inflate.done) + " bytes so far)");
        case Inflater::Broken: return c.fail(BadData, "damaged or not compressed data");
        case Inflater::Finished: break;
        }
        if (format == 1)
        {
            const std::size_t end = start + inflate.used;
            if (end + 8 > in.size || get<std::uint32_t>(in.p + end) != crc || get<std::uint32_t>(in.p + end + 4) != static_cast<std::uint32_t>(inflate.done))
                return c.fail(BadData, "damaged gzip data (wrong checksum)");
        }
        inflate.out->resize(inflate.done);
        c.result(inflate.out);
        return Step::Done;
    }
};

// ---------------------------------------------------------------------------------------------------------------------
// Files. The game thread has already turned GameMaker's name into a full path
// ---------------------------------------------------------------------------------------------------------------------

#if !defined(__EMSCRIPTEN__)

#if defined(_WIN32)
std::wstring wide(const std::string& s)
{
    const int n = MultiByteToWideChar(CP_UTF8, 0, s.c_str(), -1, nullptr, 0);
    std::wstring w(static_cast<std::size_t>(n > 0 ? n - 1 : 0), L'\0');
    if (n > 1)
        MultiByteToWideChar(CP_UTF8, 0, s.c_str(), -1, &w[0], n);
    return w;
}
std::FILE* openFile(const std::string& path, const char* mode) { return _wfopen(wide(path).c_str(), wide(mode).c_str()); }
bool seekFile(std::FILE* f, std::int64_t at, int from) { return _fseeki64(f, at, from) == 0; }
std::int64_t tellFile(std::FILE* f) { return _ftelli64(f); }
bool replaceFile(const std::string& from, const std::string& to) { return MoveFileExW(wide(from).c_str(), wide(to).c_str(), MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH) != 0; }
void deleteFile(const std::string& path) { _wremove(wide(path).c_str()); }
void makeFolder(const std::string& path) { CreateDirectoryW(wide(path).c_str(), nullptr); }
#else
std::FILE* openFile(const std::string& path, const char* mode) { return std::fopen(path.c_str(), mode); }
// 32-bit Android has no 64-bit fseeko before API 24: 2 GB files are beyond a GameMaker buffer anyway
bool seekFile(std::FILE* f, std::int64_t at, int from) { return std::fseek(f, static_cast<long>(at), from) == 0; }
std::int64_t tellFile(std::FILE* f) { return std::ftell(f); }
bool replaceFile(const std::string& from, const std::string& to) { return std::rename(from.c_str(), to.c_str()) == 0; }
void deleteFile(const std::string& path) { std::remove(path.c_str()); }
void makeFolder(const std::string& path) { ::mkdir(path.c_str(), 0755); }
#endif

void makeFolders(const std::string& path)
{
    for (std::size_t i = 1; i < path.size(); i++)
        if (path[i] == '/' || path[i] == '\\')
            makeFolder(path.substr(0, i));
}

constexpr std::size_t kFileStep = 1024 * 1024;

struct ReadKernel : Kernel
{
    std::string path;
    double from, size;
    std::FILE* f = nullptr;
    DataPtr out;
    std::size_t at = 0;

    explicit ReadKernel(const Spec& s) : path(s.s1), from(s.n[0]), size(s.n[1]) {}
    ~ReadKernel() override { close(); }
    void close()
    {
        if (f)
            std::fclose(f);
        f = nullptr;
    }
    Step step(Ctx& c) override
    {
        if (!f)
        {
            f = openFile(path, "rb");
            if (!f)
                return c.fail(FileNotFound, "can't open " + path);
            if (!seekFile(f, 0, SEEK_END))
                return c.fail(FileFailed, "can't read " + path);
            const std::int64_t total = tellFile(f);
            const std::int64_t start = static_cast<std::int64_t>(from);
            if (total < 0 || start > total)
                return c.fail(InvalidArgument, "the offset is after the end of " + path);
            std::int64_t n = total - start;
            if (size >= 0)
                n = std::min(n, static_cast<std::int64_t>(size));
            if (n > 0x7FFFFFFF)
                return c.fail(InvalidArgument, path + " is larger than 2 GB: read it in parts");
            out = Data::create(static_cast<std::size_t>(n), false);
            if (!out)
                return c.noMemory();
            c.value(0, static_cast<double>(total));
            if (!seekFile(f, start, SEEK_SET))
                return c.fail(FileFailed, "can't read " + path);
        }
        const std::size_t n = std::min(kFileStep, out->size - at);
        if (n && std::fread(out->p + at, 1, n, f) != n)
            return c.fail(FileFailed, "reading " + path + " stopped early");
        at += n;
        if (at < out->size)
        {
            c.progress(static_cast<double>(at) / static_cast<double>(out->size));
            return Step::More;
        }
        close();
        c.result(out);
        return Step::Done;
    }
};

struct WriteKernel : Kernel
{
    std::string path, temp;
    bool append;
    std::FILE* f = nullptr;
    std::size_t at = 0;

    explicit WriteKernel(const Spec& s) : path(s.s1), append(s.n[0] != 0) {}
    ~WriteKernel() override { giveUp(); }
    void giveUp()
    {
        if (f)
        {
            std::fclose(f);
            if (!append)
                deleteFile(temp);
        }
        f = nullptr;
    }
    Step step(Ctx& c) override
    {
        const Data& in = *c.input();
        if (!f)
        {
            // a new file gets its name only when it is complete: a crash never leaves half a save
            temp = append ? path : path + "." + std::to_string(c.id()) + ".tmp";
            f = openFile(temp, append ? "ab" : "wb");
            if (!f)
            {
                makeFolders(path);
                f = openFile(temp, append ? "ab" : "wb");
            }
            if (!f)
                return c.fail(FileFailed, "can't write " + path);
        }
        const std::size_t n = std::min(kFileStep, in.size - at);
        if (n && std::fwrite(in.p + at, 1, n, f) != n)
        {
            giveUp();
            return c.fail(FileFailed, "writing " + path + " failed (is the disk full?)");
        }
        at += n;
        if (at < in.size)
        {
            c.progress(static_cast<double>(at) / static_cast<double>(in.size));
            return Step::More;
        }
        const bool flushed = std::fflush(f) == 0;
        const bool closed = std::fclose(f) == 0;
        f = nullptr;
        if (!flushed || !closed || (!append && !replaceFile(temp, path)))
        {
            if (!append)
                deleteFile(temp);
            return c.fail(FileFailed, "writing " + path + " failed");
        }
        c.value(0, static_cast<double>(in.size));
        return Step::Done;
    }
};

#else

struct NoFileKernel : Kernel
{
    Step step(Ctx& c) override { return c.fail(NotSupported, "not possible in a browser: use buffer_save_async"); }
};

#endif

// ---------------------------------------------------------------------------------------------------------------------
// A group: ends when every job in it has ended
// ---------------------------------------------------------------------------------------------------------------------

struct GroupKernel : Kernel
{
    bool wantsFailedSources() const override { return true; }
    Step step(Ctx& c) override
    {
        int failed = 0;
        const std::size_t n = c.job->sources.size();
        for (auto& s : c.job->sources)
            failed += s->status == Status::Done ? 0 : 1;
        c.value(0, static_cast<double>(n) - failed);
        c.value(1, failed);
        if (failed)
            return c.fail(SourceFailed, std::to_string(failed) + " of " + std::to_string(n) + " jobs did not finish");
        return Step::Done;
    }
};

} // namespace

std::unique_ptr<Kernel> makeBytes(const Spec& s)
{
    switch (s.op)
    {
    case OpHash: return std::make_unique<HashKernel>(s);
    case OpCompress: return std::make_unique<CompressKernel>(s);
    case OpDecompress: return std::make_unique<DecompressKernel>(s);
#if !defined(__EMSCRIPTEN__)
    case OpFileRead: return std::make_unique<ReadKernel>(s);
    case OpFileWrite: return std::make_unique<WriteKernel>(s);
#else
    case OpFileRead:
    case OpFileWrite: return std::make_unique<NoFileKernel>();
#endif
    case OpGroup: return std::make_unique<GroupKernel>();
    default: return nullptr;
    }
}

std::unique_ptr<Kernel> makeKernel(const Spec& s)
{
    for (auto make : {makeBytes, makeNumbers, makeImage, makeGrid, makeJson})
        if (auto k = make(s))
            return k;
    return nullptr;
}

const char* opName(int op)
{
    switch (op)
    {
    case OpFileWrite: return "file write";
    case OpFileRead: return "file read";
    case OpGroup: return "group";
    case OpSort: return "sort";
    case OpFilter: return "filter";
    case OpMath: return "math";
    case OpStats: return "statistics";
    case OpHash: return "hash";
    case OpCompress: return "compress";
    case OpDecompress: return "decompress";
    case OpJson: return "JSON parse";
    case OpResize: return "image resize";
    case OpBlur: return "image blur";
    case OpConvert: return "image convert";
    case OpColorMatrix: return "image color matrix";
    case OpEncodePng: return "PNG encode";
    case OpDecodePng: return "PNG decode";
    case OpGridDistance: return "grid distance";
    case OpGridFlow: return "grid flow";
    case OpGridPath: return "grid path";
    case OpGridSdf: return "grid distance field";
    default: return "";
    }
}

} // namespace gmjobs
