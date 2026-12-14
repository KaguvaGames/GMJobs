// GMJobs: jobs over arrays and records of numbers: sort, filter, statistics. jobs_math is in k_math.cpp.
#include "kernels.h"

#include <algorithm>
#include <type_traits>

namespace gmjobs
{

std::unique_ptr<Kernel> makeMath(const Spec& s); // k_math.cpp

namespace
{

// ---------------------------------------------------------------------------------------------------------------------
// Sorting. Numbers become unsigned keys with the same order; blocks are radix sorted, then merged in parallel pieces
// ---------------------------------------------------------------------------------------------------------------------

constexpr std::size_t kSortBlock = 32768;

template<class U, class S>
U floatKey(S v, bool descending)
{
    constexpr U sign = U(1) << (sizeof(U) * 8 - 1);
    if (v != v)
        return static_cast<U>(~U(0)); // NaN is last, whatever the order
    U b = get<U>(&v);
    b = (b & sign) ? ~b : (b | sign);
    return descending ? ~b : b;
}
template<class U>
U floatBits(U k, bool descending)
{
    constexpr U sign = U(1) << (sizeof(U) * 8 - 1);
    if (descending)
        k = ~k;
    return (k & sign) ? (k & ~sign) : ~k;
}

std::uint64_t keyOf(int type, const std::uint8_t* p, bool descending)
{
    auto whole = [descending](std::uint32_t k, std::uint32_t mask) { return static_cast<std::uint64_t>(descending ? (~k & mask) : k); };
    switch (type)
    {
    case U8: return whole(*p, 0xFF);
    case S8: return whole(*p ^ 0x80u, 0xFF);
    case U16: return whole(get<std::uint16_t>(p), 0xFFFF);
    case S16: return whole(get<std::uint16_t>(p) ^ 0x8000u, 0xFFFF);
    case U32: return whole(get<std::uint32_t>(p), 0xFFFFFFFFu);
    case S32: return whole(get<std::uint32_t>(p) ^ 0x80000000u, 0xFFFFFFFFu);
    case F32: return floatKey<std::uint32_t>(get<float>(p), descending);
    default: return floatKey<std::uint64_t>(get<double>(p), descending);
    }
}

struct Pair
{
    std::uint64_t key;
    std::uint64_t index;
};
inline std::uint64_t key(const Pair& p) { return p.key; }
template<class U, class = std::enable_if_t<std::is_unsigned_v<U>>>
inline U key(U k)
{
    return k;
}

template<class E>
void radix(E* a, E* tmp, std::size_t n, int bytes)
{
    std::uint32_t hist[8][256];
    std::memset(hist, 0, sizeof(hist[0]) * static_cast<std::size_t>(bytes));
    for (std::size_t i = 0; i < n; i++)
    {
        std::uint64_t k = key(a[i]);
        for (int b = 0; b < bytes; b++, k >>= 8)
            hist[b][k & 255]++;
    }
    E *from = a, *to = tmp;
    for (int b = 0; b < bytes; b++)
    {
        const int shift = b * 8;
        std::uint32_t* h = hist[b];
        if (h[(static_cast<std::uint64_t>(key(from[0])) >> shift) & 255] == n)
            continue; // all the same here
        std::uint32_t sum = 0;
        for (int i = 0; i < 256; i++)
        {
            const std::uint32_t c = h[i];
            h[i] = sum;
            sum += c;
        }
        for (std::size_t i = 0; i < n; i++)
            to[h[(static_cast<std::uint64_t>(key(from[i])) >> shift) & 255]++] = from[i];
        std::swap(from, to);
    }
    if (from != a)
        std::memcpy(static_cast<void*>(a), from, n * sizeof(E));
}

// Writes the elements [o0, o1) of the merge of a and b; a comes first when equal
template<class E>
void mergePiece(const E* a, std::size_t na, const E* b, std::size_t nb, std::size_t o0, std::size_t o1, E* out)
{
    std::size_t lo = o0 > nb ? o0 - nb : 0, hi = std::min(o0, na);
    while (lo < hi)
    {
        const std::size_t mid = (lo + hi) / 2;
        if (key(b[o0 - 1 - mid]) < key(a[mid]))
            hi = mid;
        else
            lo = mid + 1;
    }
    std::size_t i = lo, j = o0 - lo;
    for (std::size_t o = o0; o < o1; o++)
        *out++ = (i < na && (j >= nb || !(key(b[j]) < key(a[i])))) ? a[i++] : b[j++];
}

struct SortKernel : Kernel
{
    int type, stride, offset;
    bool descending, indices, records;
    std::size_t n = 0, width = 0;
    int phase = 0, passes = 0, pass = 0;
    DataPtr src, a, b, out;

    explicit SortKernel(const Spec& s)
        : type(static_cast<int>(s.n[0])), stride(static_cast<int>(s.n[1])), offset(static_cast<int>(s.n[2])), descending(s.n[3] != 0),
          indices(s.n[4] != 0), records(false)
    {
        if (stride <= 0)
            stride = typeSize(type);
        records = indices || stride != typeSize(type);
    }

    float part(int p) const { return static_cast<float>(p) / static_cast<float>(passes); }
    std::size_t rowSize() const { return static_cast<std::size_t>(indices ? 4 : stride); }

    Step step(Ctx& c) override
    {
        if (phase == 0)
        {
            src = c.input();
            n = src->size / static_cast<std::size_t>(stride);
            if (n > 0xFFFFFFFEu)
                return c.fail(InvalidArgument, "too many elements");
            c.value(0, static_cast<double>(n));
            const std::size_t e = records ? sizeof(Pair) : static_cast<std::size_t>(typeSize(type));
            a = Data::create(n * e, false);
            b = Data::create(n * e, false);
            if (!a || !b)
                return c.noMemory();
            passes = 2;
            for (std::size_t w = kSortBlock; w < n; w *= 2)
                passes++;
            phase = 1;
            return c.parallel(chunksOf(n, kSortBlock), 0, part(1));
        }
        if (phase == 1)
        {
            phase = 2;
            width = kSortBlock;
            pass = 1;
        }
        else if (phase == 2)
        {
            std::swap(a, b);
            width *= 2;
            pass++;
        }
        if (phase == 2 && width < n)
            return c.parallel(chunksOf(n, kSortBlock), part(pass), part(pass + 1));
        if (phase == 2)
        {
            phase = 3;
            b = nullptr;
            out = records ? Data::create(n * rowSize(), false) : a;
            if (!out)
                return c.noMemory();
            return c.parallel(chunksOf(n, kSortBlock), part(passes - 1), 1);
        }
        c.result(out);
        return Step::Done;
    }

    void run(Ctx&, std::uint32_t i) override
    {
        if (records)
            return piece<Pair>(i);
        switch (typeSize(type))
        {
        case 1: return piece<std::uint8_t>(i);
        case 2: return piece<std::uint16_t>(i);
        case 4: return piece<std::uint32_t>(i);
        default: return piece<std::uint64_t>(i);
        }
    }

    template<class E>
    void load(E* to, std::size_t from, std::size_t count) const
    {
        const std::uint8_t* p = src->p + from * static_cast<std::size_t>(stride) + offset;
        for (std::size_t i = 0; i < count; i++, p += stride)
        {
            const std::uint64_t k = keyOf(type, p, descending);
            if constexpr (std::is_same_v<E, Pair>)
                to[i] = Pair{k, from + i};
            else
                to[i] = static_cast<E>(k);
        }
    }

    template<class E>
    void piece(std::uint32_t index)
    {
        const std::size_t o0 = index * kSortBlock, o1 = std::min(n, o0 + kSortBlock);
        E* x = reinterpret_cast<E*>(a->p);
        if (phase == 1)
        {
            load(x + o0, o0, o1 - o0);
            radix(x + o0, reinterpret_cast<E*>(b->p) + o0, o1 - o0, typeSize(type));
            return;
        }
        if (phase == 2)
        {
            const std::size_t s = o0 / (2 * width) * (2 * width), m = std::min(n, s + width), e = std::min(n, s + 2 * width);
            mergePiece(x + s, m - s, x + m, e - m, o0 - s, o1 - s, reinterpret_cast<E*>(b->p) + o0);
            return;
        }
        if constexpr (std::is_same_v<E, Pair>)
        {
            const std::size_t st = static_cast<std::size_t>(stride);
            if (indices)
                for (std::size_t i = o0; i < o1; i++)
                    put(out->p + i * 4, static_cast<std::uint32_t>(x[i].index));
            else
                for (std::size_t i = o0; i < o1; i++)
                    std::memcpy(out->p + i * st, src->p + x[i].index * st, st);
        }
        else
            decode(x, o0, o1);
    }

    template<class E>
    void decode(E* x, std::size_t o0, std::size_t o1) const
    {
        if constexpr (sizeof(E) >= 4)
            if (type == F32 || type == F64)
            {
                for (std::size_t i = o0; i < o1; i++)
                    x[i] = floatBits<E>(x[i], descending);
                return;
            }
        E flip = descending ? static_cast<E>(~E(0)) : E(0);
        if (type == S8 || type == S16 || type == S32)
            flip = static_cast<E>(flip ^ static_cast<E>(E(1) << (sizeof(E) * 8 - 1)));
        for (std::size_t i = o0; i < o1; i++)
            x[i] = static_cast<E>(x[i] ^ flip);
    }
};

// ---------------------------------------------------------------------------------------------------------------------
// Filter: keeps the records whose key passes
// ---------------------------------------------------------------------------------------------------------------------

struct FilterKernel : Kernel
{
    static constexpr std::size_t kGrain = 16384;
    int type, stride, offset, op;
    double x, y;
    bool indices;
    std::size_t n = 0;
    int phase = 0;
    DataPtr src, out;
    std::vector<std::size_t> counts;

    explicit FilterKernel(const Spec& s)
        : type(static_cast<int>(s.n[0])), stride(static_cast<int>(s.n[1])), offset(static_cast<int>(s.n[2])), op(static_cast<int>(s.n[3])), x(s.n[4]),
          y(s.n[5]), indices(s.n[6] != 0)
    {
        if (stride <= 0)
            stride = typeSize(type);
    }

    bool keep(double v) const
    {
        switch (op)
        {
        case 0: return v == x;
        case 1: return v != x;
        case 2: return v < x;
        case 3: return v <= x;
        case 4: return v > x;
        case 5: return v >= x;
        case 6: return v >= x && v <= y;
        default: return v < x || v > y;
        }
    }

    Step step(Ctx& c) override
    {
        const std::size_t size = static_cast<std::size_t>(indices ? 4 : stride);
        if (phase == 0)
        {
            src = c.input();
            n = src->size / static_cast<std::size_t>(stride);
            counts.assign(chunksOf(n, kGrain) + 1, 0);
            phase = 1;
            return c.parallel(chunksOf(n, kGrain), 0, 0.5f);
        }
        if (phase == 1)
        {
            std::size_t sum = 0;
            for (auto& k : counts)
            {
                const std::size_t m = k;
                k = sum;
                sum += m;
            }
            out = Data::create(sum * size, false);
            if (!out)
                return c.noMemory();
            c.value(0, static_cast<double>(sum));
            phase = 2;
            return c.parallel(chunksOf(n, kGrain), 0.5f, 1);
        }
        c.result(out);
        return Step::Done;
    }

    void run(Ctx&, std::uint32_t index) override
    {
        const std::size_t i0 = index * kGrain, i1 = std::min(n, i0 + kGrain), st = static_cast<std::size_t>(stride), row = indices ? 4 : st;
        const std::uint8_t* p = src->p + i0 * st;
        if (phase == 1)
        {
            std::size_t m = 0;
            for (std::size_t i = i0; i < i1; i++, p += st)
                m += keep(loadNumber(type, p + offset)) ? 1 : 0;
            counts[index] = m;
            return;
        }
        std::uint8_t* q = out->p + counts[index] * row;
        for (std::size_t i = i0; i < i1; i++, p += st)
            if (keep(loadNumber(type, p + offset)))
            {
                if (indices)
                    put(q, static_cast<std::uint32_t>(i));
                else
                    std::memcpy(q, p, st);
                q += row;
            }
    }
};

// ---------------------------------------------------------------------------------------------------------------------
// Statistics
// ---------------------------------------------------------------------------------------------------------------------

struct StatsKernel : Kernel
{
    static constexpr std::size_t kGrain = 32768;
    struct Part
    {
        double n = 0, sum = 0, mean = 0, m2 = 0, lo = 0, hi = 0;
        std::size_t iLo = 0, iHi = 0;
    };
    int type, stride, offset;
    std::size_t n = 0;
    bool started = false;
    DataPtr src;
    std::vector<Part> parts;

    explicit StatsKernel(const Spec& s) : type(static_cast<int>(s.n[0])), stride(static_cast<int>(s.n[1])), offset(static_cast<int>(s.n[2]))
    {
        if (stride <= 0)
            stride = typeSize(type);
    }

    Step step(Ctx& c) override
    {
        if (!started)
        {
            started = true;
            src = c.input();
            n = src->size / static_cast<std::size_t>(stride);
            parts.resize(chunksOf(n, kGrain));
            return c.parallel(static_cast<std::uint32_t>(parts.size()), 0, 1);
        }
        Part t;
        for (const Part& p : parts) // always in the same order: the same result on any number of threads
        {
            if (p.n == 0)
                continue;
            if (t.n == 0)
            {
                t = p;
                continue;
            }
            const double d = p.mean - t.mean, m = t.n + p.n;
            t.m2 += p.m2 + d * d * t.n * p.n / m;
            t.mean += d * p.n / m;
            t.sum += p.sum;
            t.n = m;
            if (p.lo < t.lo)
            {
                t.lo = p.lo;
                t.iLo = p.iLo;
            }
            if (p.hi > t.hi)
            {
                t.hi = p.hi;
                t.iHi = p.iHi;
            }
        }
        const double v[kValues] = {t.n, t.sum, t.mean, t.lo, t.hi, t.n > 0 ? t.m2 / t.n : 0, t.n > 0 ? static_cast<double>(t.iLo) : -1,
                                   t.n > 0 ? static_cast<double>(t.iHi) : -1};
        for (int i = 0; i < kValues; i++)
            c.value(i, v[i]);
        DataPtr out = Data::create(sizeof v);
        if (!out)
            return c.noMemory();
        std::memcpy(out->p, v, sizeof v);
        c.result(out);
        return Step::Done;
    }

    void run(Ctx&, std::uint32_t index) override
    {
        const std::size_t i0 = index * kGrain, i1 = std::min(n, i0 + kGrain);
        const std::uint8_t* p = src->p + i0 * static_cast<std::size_t>(stride) + offset;
        Part t;
        for (std::size_t i = i0; i < i1; i++, p += stride)
        {
            const double v = loadNumber(type, p);
            if (v != v)
                continue; // NaN doesn't count
            if (t.n == 0)
            {
                t.lo = t.hi = v;
                t.iLo = t.iHi = i;
            }
            else if (v < t.lo)
            {
                t.lo = v;
                t.iLo = i;
            }
            else if (v > t.hi)
            {
                t.hi = v;
                t.iHi = i;
            }
            t.n += 1;
            t.sum += v;
            const double d = v - t.mean;
            t.mean += d / t.n;
            t.m2 += d * (v - t.mean);
        }
        parts[index] = t;
    }
};

} // namespace

std::unique_ptr<Kernel> makeNumbers(const Spec& s)
{
    switch (s.op)
    {
    case OpSort: return std::make_unique<SortKernel>(s);
    case OpFilter: return std::make_unique<FilterKernel>(s);
    case OpStats: return std::make_unique<StatsKernel>(s);
    case OpMath: return makeMath(s);
    default: return nullptr;
    }
}

} // namespace gmjobs
