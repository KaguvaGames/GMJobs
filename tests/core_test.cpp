// Native test of the GMJobs core: every built-in job against a simple reference, with threads and in slices, and the pool
// under stress. tests/run.sh builds it normally, with ThreadSanitizer and with AddressSanitizer.
#include "json.h"
#include "kernels.h"
#include "table.h"

#define GMJOBS_NO_LOADER
#include "gmjobs.h"
extern "C" const gmjobs_table* gmjobs_get_table(std::uint32_t);

#include <algorithm>
#include <cstdio>
#include <random>

using namespace gmjobs;

static int gPass = 0, gFail = 0;
static void check(bool ok, const std::string& what)
{
    if (ok)
        gPass++;
    else
    {
        gFail++;
        std::printf("FAIL %s\n", what.c_str());
    }
}

static std::mt19937_64 rng(1234);
static double rnd(double a, double b) { return a + (b - a) * (static_cast<double>(rng() >> 11) / 9007199254740992.0); }

template<class T>
static DataPtr dataOf(const std::vector<T>& v)
{
    DataPtr d = Data::create(v.size() * sizeof(T));
    if (!v.empty())
        std::memcpy(d->p, v.data(), v.size() * sizeof(T));
    return d;
}
template<class T>
static std::vector<T> vecOf(const DataPtr& d)
{
    std::vector<T> v(d ? d->size / sizeof(T) : 0);
    if (!v.empty())
        std::memcpy(v.data(), d->p, v.size() * sizeof(T));
    return v;
}
static DataPtr bytes(const std::string& s) { return dataOf(std::vector<char>(s.begin(), s.end())); }

static JobPtr start(const Spec& s, const std::vector<Source>& in, int priority = -1)
{
    Submit x;
    x.name = opName(s.op);
    x.spec = s;
    x.kernel = makeKernel(s);
    x.sources = in;
    x.priority = priority;
    return pool().submit(std::move(x));
}
static Source from(DataPtr d)
{
    Source s;
    s.data = std::move(d);
    return s;
}
static Source from(JobPtr j)
{
    Source s;
    s.job = std::move(j);
    return s;
}
static Spec spec(int op, std::initializer_list<double> n = {})
{
    Spec s;
    s.op = op;
    int i = 0;
    for (double v : n)
        s.n[i++] = v;
    return s;
}
static Outcome run(const Spec& s, const std::vector<DataPtr>& in, Status* st = nullptr)
{
    std::vector<Source> src;
    for (auto& d : in)
        src.push_back(from(d));
    const JobPtr j = start(s, src);
    const Status end = pool().wait(j, -1);
    if (st)
        *st = end;
    Outcome o = pool().outcome(j);
    pool().destroy(j);
    return o;
}

// --- numbers ---------------------------------------------------------------------------------------------------------
template<class T>
static void testSort(int type, std::size_t n, bool wide)
{
    std::vector<T> v(n);
    for (auto& x : v)
        x = static_cast<T>(wide ? rnd(-1e9, 1e9) : rnd(0, 50));
    for (int desc = 0; desc < 2; desc++)
    {
        auto want = v;
        if (desc)
            std::stable_sort(want.begin(), want.end(), [](T a, T b) { return a > b; });
        else
            std::stable_sort(want.begin(), want.end());
        check(vecOf<T>(run(spec(OpSort, {double(type), 0, 0, double(desc)}), {dataOf(v)}).data) == want, "sort type " + std::to_string(type) + " n " + std::to_string(n) + " desc " + std::to_string(desc));
        std::vector<std::uint32_t> order(n);
        for (std::size_t i = 0; i < n; i++)
            order[i] = static_cast<std::uint32_t>(i);
        std::stable_sort(order.begin(), order.end(), [&](std::uint32_t a, std::uint32_t b) { return desc ? v[a] > v[b] : v[a] < v[b]; });
        check(vecOf<std::uint32_t>(run(spec(OpSort, {double(type), 0, 0, double(desc), 1}), {dataOf(v)}).data) == order, "sort indices type " + std::to_string(type) + " n " + std::to_string(n));
    }
}

#pragma pack(push, 1)
struct Rec
{
    std::uint8_t tag;
    float key;
    std::uint32_t id;
};
#pragma pack(pop)

static void numbers()
{
    for (std::size_t n : {0, 1, 2, 1000, 32768, 32769, 300000})
    {
        testSort<float>(F32, n, true);
        testSort<std::uint8_t>(U8, n, false);
        testSort<std::int32_t>(S32, n, true);
    }
    testSort<std::int8_t>(S8, 70000, false);
    testSort<std::uint16_t>(U16, 70000, false);
    testSort<std::int16_t>(S16, 70000, false);
    testSort<std::uint32_t>(U32, 70000, false);
    testSort<double>(F64, 200000, true);

    std::vector<Rec> r(100000);
    for (std::size_t i = 0; i < r.size(); i++)
        r[i] = {static_cast<std::uint8_t>(i), static_cast<float>(std::floor(rnd(-100, 100))), static_cast<std::uint32_t>(i)};
    auto want = r;
    std::stable_sort(want.begin(), want.end(), [](const Rec& a, const Rec& b) { return a.key < b.key; });
    auto o = run(spec(OpSort, {F32, 9, 1}), {dataOf(r)});
    check(o.data && o.data->size == r.size() * 9 && std::memcmp(o.data->p, want.data(), o.data->size) == 0, "sort records, stable");

    std::vector<float> f(100001);
    for (auto& x : f)
        x = static_cast<float>(rnd(-10, 10));
    std::vector<float> kept;
    std::vector<std::uint32_t> at;
    for (std::size_t i = 0; i < f.size(); i++)
        if (f[i] >= -2 && f[i] <= 3)
        {
            kept.push_back(f[i]);
            at.push_back(static_cast<std::uint32_t>(i));
        }
    check(vecOf<float>(run(spec(OpFilter, {F32, 0, 0, 6, -2, 3}), {dataOf(f)}).data) == kept, "filter between");
    check(vecOf<std::uint32_t>(run(spec(OpFilter, {F32, 0, 0, 6, -2, 3, 1}), {dataOf(f)}).data) == at, "filter indices");

    double sum = 0, lo = 1e9, hi = -1e9;
    for (float x : f)
    {
        sum += static_cast<double>(x);
        lo = std::min(lo, static_cast<double>(x));
        hi = std::max(hi, static_cast<double>(x));
    }
    const double mean = sum / static_cast<double>(f.size());
    double var = 0;
    for (float x : f)
        var += (static_cast<double>(x) - mean) * (static_cast<double>(x) - mean);
    var /= static_cast<double>(f.size());
    o = run(spec(OpStats, {F32}), {dataOf(f)});
    check(o.values[0] == 100001 && std::fabs(o.values[1] - sum) < 1e-6 && std::fabs(o.values[2] - mean) < 1e-9 && o.values[3] == lo && o.values[4] == hi && std::fabs(o.values[5] - var) < 1e-9, "statistics");
    check(static_cast<double>(f[static_cast<std::size_t>(o.values[6])]) == lo && static_cast<double>(f[static_cast<std::size_t>(o.values[7])]) == hi, "statistics indices");
    o = run(spec(OpStats, {F32}), {dataOf(std::vector<float>())});
    check(o.code == 0 && o.values[0] == 0 && o.values[6] == -1, "statistics of nothing");

    Spec m = spec(OpMath);
    m.s1 = "x:f32 y:f32";
    m.s2 = "d = sqrt(x*x + y*y); x = d > p0 ? x / d * p0 : x; y = clamp(y, -1, 1) + i";
    m.list = {5};
    std::vector<float> xy(20002);
    for (auto& x : xy)
        x = static_cast<float>(rnd(-10, 10));
    auto got = vecOf<float>(run(m, {dataOf(xy)}).data);
    bool same = got.size() == xy.size();
    for (std::size_t i = 0; same && i < xy.size(); i += 2)
    {
        const double x = static_cast<double>(xy[i]), y = static_cast<double>(xy[i + 1]), d = std::sqrt(x * x + y * y);
        same = got[i] == static_cast<float>(d > 5 ? x / d * 5 : x) && got[i + 1] == static_cast<float>(std::min(1.0, std::max(-1.0, y)) + static_cast<double>(i / 2));
    }
    check(same, "math: vectors");
    m.s1 = "a:f32 | b:u8";
    m.s2 = "r = a * b; k = b mod 7";
    m.s3 = "r:f64 k:s16";
    m.list.clear();
    std::vector<float> a(5000, 1.5f);
    std::vector<std::uint8_t> b(6000);
    for (std::size_t i = 0; i < b.size(); i++)
        b[i] = static_cast<std::uint8_t>(i);
    o = run(m, {dataOf(a), dataOf(b)});
    check(o.data && o.data->size == 50000 && get<double>(o.data->p + 10 * 255) == 1.5 * 255 && get<std::int16_t>(o.data->p + 10 * 255 + 8) == 255 % 7, "math: two sources, another layout");
    Status st;
    for (const char* wrong : {"", "q = ", "r = zz", "r = sin(1, 2)", "r = (1", "r = 1 +* 2", "5 = r", "r = a $ 2"})
    {
        m.s2 = wrong;
        std::string e;
        check(!checkMath(m, 2, e) && !e.empty(), std::string("math refuses: ") + wrong);
    }
    o = run(m, {dataOf(a), dataOf(b)}, &st);
    check(st == Status::Failed && o.code == InvalidArgument, "math job with a bad program fails");
}

// --- bytes -----------------------------------------------------------------------------------------------------------
static std::vector<std::uint8_t> sample(std::size_t n)
{
    std::vector<std::uint8_t> v(n);
    std::uint8_t last = 0;
    for (auto& b : v)
        b = last = rng() % 4 ? last : static_cast<std::uint8_t>(rng() % 64);
    return v;
}

static void hashes()
{
    const char* abc[5] = {"352441c2", "900150983cd24fb0d6963f7d28e17f72", "a9993e364706816aba3e25717850c26c9cd0d89d", "ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad", "44bc2cf5ad770999"};
    const char* none[5] = {"00000000", "d41d8cd98f00b204e9800998ecf8427e", "da39a3ee5e6b4b0d3255bfef95601890afd80709", "e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855", "ef46db3751d8e999"};
    const std::string two = "abcdbcdecdefdefgefghfghighijhijkijkljklmklmnlmnomnopnopq";
    for (int k = 0; k < 5; k++)
    {
        check(run(spec(OpHash, {double(k)}), {bytes("abc")}).text == abc[k], std::string("hash ") + abc[k]);
        check(run(spec(OpHash, {double(k)}), {bytes("")}).text == none[k], std::string("hash of nothing ") + none[k]);
    }
    check(run(spec(OpHash, {3}), {bytes(two)}).text == "248d6a61d20638b8e5c026930c3e6039a33ce45964ff2167f6ecedd419db06c1", "sha256 two blocks");
    check(run(spec(OpHash, {2}), {bytes(std::string(1000000, 'a'))}).text == "34aa973cd4c4daa4f61eeb2bdbad27316534016f", "sha1 of a million a");
    check(run(spec(OpHash, {1}), {bytes(std::string(1000000, 'a'))}).text == "7707d6ae4e027c70eea2a935c2296f21", "md5 of a million a");
    const auto v = sample(300001);
    const std::size_t cut = 123457;
    check(crc32Combine(crc32(0, v.data(), cut), crc32(0, v.data() + cut, v.size() - cut), v.size() - cut) == crc32(0, v.data(), v.size()), "crc32 of two parts");
    check(adler32Combine(adler32(1, v.data(), cut), adler32(1, v.data() + cut, v.size() - cut), v.size() - cut) == adler32(1, v.data(), v.size()), "adler32 of two parts");
}

static void compression()
{
    for (std::size_t n : {std::size_t(0), std::size_t(1), std::size_t(1000), std::size_t(131072), std::size_t(131073), std::size_t(2000000)})
        for (int format = 0; format < 3; format++)
            for (int level : {1, 6, 9})
            {
                const auto v = sample(n);
                const auto o = run(spec(OpCompress, {double(format), double(level)}), {dataOf(v)});
                const std::string what = "compress n " + std::to_string(n) + " format " + std::to_string(format) + " level " + std::to_string(level);
                check(o.data != nullptr, what);
                if (!o.data)
                    continue;
                if (format < 2 || n > 0)
                    check(vecOf<std::uint8_t>(run(spec(OpDecompress, {3}), {o.data}).data) == v, what + ", back (automatic)");
                check(vecOf<std::uint8_t>(run(spec(OpDecompress, {double(format)}), {o.data}).data) == v, what + ", back");
                if (n == 1000)
                {
                    Status st;
                    auto broken = vecOf<std::uint8_t>(o.data);
                    broken.resize(broken.size() / 2);
                    run(spec(OpDecompress, {double(format)}), {dataOf(broken)}, &st);
                    check(st == Status::Failed, what + ", cut in half");
                    run(spec(OpDecompress, {double(format), 999}), {o.data}, &st);
                    check(st == Status::Failed, what + ", max_size too small");
                    run(spec(OpDecompress, {double(format), 1000}), {o.data}, &st);
                    check(st == Status::Done, what + ", max_size exact");
                }
                if (level == 6 && n == 2000000)
                {
                    std::FILE* f = std::fopen(("/tmp/gmjobs_c" + std::to_string(format)).c_str(), "wb");
                    std::fwrite(o.data->p, 1, o.data->size, f);
                    std::fclose(f);
                    f = std::fopen(("/tmp/gmjobs_p" + std::to_string(format)).c_str(), "wb");
                    std::fwrite(v.data(), 1, v.size(), f);
                    std::fclose(f);
                }
            }
    for (int i = 0; i < 300; i++) // rubbish must never crash
    {
        auto o = run(spec(OpCompress, {0, 6}), {dataOf(sample(5000))});
        auto bad = vecOf<std::uint8_t>(o.data);
        for (int k = 0; k < 5; k++)
            bad[rng() % bad.size()] = static_cast<std::uint8_t>(rng());
        run(spec(OpDecompress, {3}), {dataOf(bad)});
    }
    check(true, "damaged data");
}

static void files()
{
    const std::string dir = "/tmp/gmjobs_test_dir/a/b", path = dir + "/file \xC3\xB1.bin";
    const auto v = sample(3000000);
    Spec w = spec(OpFileWrite);
    w.s1 = path;
    Status st;
    run(w, {dataOf(v)}, &st);
    check(st == Status::Done, "write into new folders");
    Spec r = spec(OpFileRead, {0, -1});
    r.s1 = path;
    auto o = run(r, {});
    check(vecOf<std::uint8_t>(o.data) == v && o.values[0] == 3000000, "read it back");
    r.n[0] = 1000;
    r.n[1] = 10;
    o = run(r, {});
    check(o.data && o.data->size == 10 && std::memcmp(o.data->p, v.data() + 1000, 10) == 0, "read a part");
    w.n[0] = 1;
    run(w, {bytes("end")}, &st);
    r.n[0] = 3000000;
    r.n[1] = -1;
    check(vecOf<char>(run(r, {}).data) == std::vector<char>({'e', 'n', 'd'}), "append");
    r.s1 = "/tmp/gmjobs_no_such_file";
    check(run(r, {}).code == FileNotFound, "a missing file");
    w.s1 = "/proc/nope/x";
    check(run(w, {bytes("x")}).code == FileFailed, "a place that can't be written");
    std::system("rm -rf /tmp/gmjobs_test_dir");
}

// --- images ----------------------------------------------------------------------------------------------------------
static std::vector<std::uint8_t> picture(int w, int h, bool opaque)
{
    std::vector<std::uint8_t> v(static_cast<std::size_t>(w * h) * 4);
    for (int y = 0; y < h; y++)
        for (int x = 0; x < w; x++)
        {
            std::uint8_t* p = &v[static_cast<std::size_t>(y * w + x) * 4];
            p[0] = static_cast<std::uint8_t>(x * 3);
            p[1] = static_cast<std::uint8_t>(y * 5);
            p[2] = static_cast<std::uint8_t>((x ^ y) * 7);
            p[3] = opaque ? 255 : static_cast<std::uint8_t>(x + y);
        }
    return v;
}

static void images()
{
    for (bool opaque : {true, false})
        for (int w : {1, 7, 333})
            for (int level : {1, 6})
            {
                const auto v = picture(w, 301, opaque);
                const auto o = run(spec(OpEncodePng, {double(w), 301, double(level)}), {dataOf(v)});
                const auto back = run(spec(OpDecodePng), {o.data});
                check(vecOf<std::uint8_t>(back.data) == v && back.values[0] == w && back.values[1] == 301, "png " + std::to_string(w) + (opaque ? " opaque" : " alpha"));
                if (w == 333 && level == 6)
                {
                    std::FILE* f = std::fopen(opaque ? "/tmp/gmjobs_o.png" : "/tmp/gmjobs_a.png", "wb");
                    std::fwrite(o.data->p, 1, o.data->size, f);
                    std::fclose(f);
                    f = std::fopen(opaque ? "/tmp/gmjobs_o.raw" : "/tmp/gmjobs_a.raw", "wb");
                    std::fwrite(v.data(), 1, v.size(), f);
                    std::fclose(f);
                    for (int i = 0; i < 300; i++)
                    {
                        auto bad = vecOf<std::uint8_t>(o.data);
                        for (int k = 0; k < 3; k++)
                            bad[rng() % (i % 2 ? 60 : bad.size())] = static_cast<std::uint8_t>(rng());
                        if (i % 3 == 0)
                            bad.resize(rng() % bad.size());
                        run(spec(OpDecodePng), {dataOf(bad)});
                    }
                }
            }
    const auto v = picture(200, 100, true);
    const auto d = dataOf(v);
    check(vecOf<std::uint8_t>(run(spec(OpResize, {200, 100, 200, 100, 1}), {d}).data) == v, "linear resize to the same size");
    check(vecOf<std::uint8_t>(run(spec(OpResize, {200, 100, 200, 100, 2}), {d}).data) == v, "Lanczos resize to the same size");
    std::vector<std::uint8_t> flat(400 * 300 * 4);
    for (std::size_t i = 0; i < flat.size(); i++)
        flat[i] = static_cast<std::uint8_t>(40 + 50 * (i & 3));
    for (int filter = 0; filter < 3; filter++)
        for (int nw : {1, 37, 400, 1111})
        {
            const auto o = vecOf<std::uint8_t>(run(spec(OpResize, {400, 300, double(nw), 55, double(filter)}), {dataOf(flat)}).data);
            bool ok = o.size() == static_cast<std::size_t>(nw) * 55 * 4;
            for (std::size_t i = 0; ok && i < o.size(); i++)
                ok = std::abs(o[i] - static_cast<int>(40 + 50 * (i & 3))) <= 1;
            check(ok, "a flat colour stays flat, filter " + std::to_string(filter) + " width " + std::to_string(nw));
        }
    for (double radius : {0.0, 1.0, 6.0, 40.0, 1000.0})
    {
        const auto o = vecOf<std::uint8_t>(run(spec(OpBlur, {400, 300, radius}), {dataOf(flat)}).data);
        bool ok = o.size() == flat.size();
        for (std::size_t i = 0; ok && i < o.size(); i++)
            ok = std::abs(o[i] - flat[i]) <= 1;
        check(ok, "blurring a flat colour, radius " + std::to_string(radius));
    }
    std::vector<std::uint8_t> dot(101 * 101 * 4, 0);
    for (std::size_t i = 3; i < dot.size(); i += 4)
        dot[i] = 255;
    for (int y = 40; y <= 60; y++)
        for (int x = 40; x <= 60; x++)
            dot[static_cast<std::size_t>(y * 101 + x) * 4] = 255;
    const auto blurred = vecOf<std::uint8_t>(run(spec(OpBlur, {101, 101, 16}), {dataOf(dot)}).data);
    bool symmetric = true;
    for (int y = 0; y < 101; y++)
        for (int x = 0; x < 101; x++)
            symmetric = symmetric && std::abs(blurred[static_cast<std::size_t>(y * 101 + x) * 4] - blurred[static_cast<std::size_t>(x * 101 + 100 - y) * 4]) <= 1;
    const int mid = blurred[(50 * 101 + 50) * 4]; // a true Gaussian, sigma 8: 255 * erf(10.5 / (8 * sqrt 2))^2 = 168
    check(symmetric && std::abs(mid - 168) <= 8, "blur of a square is even and near Gaussian (" + std::to_string(mid) + ")");

    auto conv = [&](int op, const DataPtr& s, double w, double h) { return run(spec(OpConvert, {w, h, double(op)}), {s}); };
    auto o = conv(7, d, 200, 100);
    check(o.values[0] == 100 && o.values[1] == 200 && std::memcmp(o.data->p, &v[199 * 4], 4) == 0, "rotate 90: the top right corner comes to the top left");
    check(vecOf<std::uint8_t>(conv(9, o.data, 0, 0).data) == v, "rotate 90 and 270, size from the source");
    check(vecOf<std::uint8_t>(conv(8, conv(8, d, 200, 100).data, 0, 0).data) == v, "rotate 180 twice");
    check(vecOf<std::uint8_t>(conv(5, conv(6, conv(8, d, 200, 100).data, 0, 0).data, 0, 0).data) == v, "rotate 180 = flip x and y");
    check(vecOf<std::uint8_t>(conv(0, conv(0, d, 200, 100).data, 0, 0).data) == v, "swap red and blue twice");
    check(vecOf<std::uint8_t>(conv(2, conv(2, d, 200, 100).data, 0, 0).data) == v, "invert twice");
    o = conv(10, d, 200, 100);
    check(o.data->size == 20000 && conv(12, o.data, 0, 0).data->size == 80000, "gray 8 bits and back");
    Spec m = spec(OpColorMatrix, {200, 100});
    m.list = {1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 1, 0};
    check(vecOf<std::uint8_t>(run(m, {d}).data) == v, "identity colour matrix");
    Status st;
    run(spec(OpBlur, {500, 500, 3}), {d}, &st);
    check(st == Status::Failed, "an image larger than the source");
}

// --- grids -----------------------------------------------------------------------------------------------------------
static void grids()
{
    for (int round = 0; round < 12; round++)
    {
        const int w = 20 + static_cast<int>(rng() % 60), h = 20 + static_cast<int>(rng() % 60);
        std::vector<std::uint8_t> g(static_cast<std::size_t>(w * h));
        for (auto& c : g)
            c = rng() % 4 == 0 ? 0 : static_cast<std::uint8_t>(round % 2 ? 1 : 1 + rng() % 9);
        const int x2 = static_cast<int>(rng() % static_cast<unsigned>(w)), y2 = static_cast<int>(rng() % static_cast<unsigned>(h));
        g[0] = g[static_cast<std::size_t>(y2 * w + x2)] = 1;
        const bool diagonal = round % 3 != 0;
        Spec s = spec(OpGridDistance, {double(w), double(h), double(diagonal), 0});
        s.list = {double(x2), double(y2)};
        const DataPtr cost = dataOf(g);
        const auto dist = run(s, {cost});
        const auto dv = vecOf<float>(dist.data);
        // Bellman-Ford as the reference
        std::vector<double> want(g.size(), 1e18);
        want[static_cast<std::size_t>(y2 * w + x2)] = 0;
        for (bool more = true; more;)
        {
            more = false;
            for (int y = 0; y < h; y++)
                for (int x = 0; x < w; x++)
                    for (int dy = -1; dy <= 1; dy++)
                        for (int dx = -1; dx <= 1; dx++)
                        {
                            const int nx = x + dx, ny = y + dy;
                            if ((!dx && !dy) || nx < 0 || ny < 0 || nx >= w || ny >= h || (dx && dy && !diagonal))
                                continue;
                            auto c = [&](int a, int b) { return g[static_cast<std::size_t>(b * w + a)]; };
                            if (!c(x, y) || !c(nx, ny) || (dx && dy && (!c(nx, y) || !c(x, ny))))
                                continue;
                            const double d = want[static_cast<std::size_t>(ny * w + nx)] + c(nx, ny) * (dx && dy ? std::sqrt(2.0) : 1.0);
                            if (d < want[static_cast<std::size_t>(y * w + x)] - 1e-9)
                            {
                                want[static_cast<std::size_t>(y * w + x)] = d;
                                more = true;
                            }
                        }
        }
        bool ok = dv.size() == want.size();
        for (std::size_t i = 0; ok && i < want.size(); i++)
            ok = want[i] > 1e17 ? dv[i] == -1 : std::fabs(static_cast<double>(dv[i]) - want[i]) < 1e-2;
        check(ok, "distance grid " + std::to_string(round));

        // the path from 0, 0 costs the same as the distance says
        const auto path = run(spec(OpGridPath, {double(w), double(h), 0, 0, double(x2), double(y2), double(diagonal)}), {cost});
        const auto pv = vecOf<std::int32_t>(path.data);
        if (want[0] > 1e17)
            check(path.values[0] == 0 && path.values[1] == -1, "no path");
        else
        {
            double total = 0;
            bool good = pv.size() >= 2 && pv[0] == 0 && pv[1] == 0 && pv[pv.size() - 2] == x2 && pv.back() == y2;
            for (std::size_t i = 2; good && i < pv.size(); i += 2)
            {
                const int dx = std::abs(pv[i] - pv[i - 2]), dy = std::abs(pv[i + 1] - pv[i - 1]);
                const int c = g[static_cast<std::size_t>(pv[i + 1] * w + pv[i])];
                good = std::max(dx, dy) == 1 && c > 0;
                total += c * (dx && dy ? std::sqrt(2.0) : 1.0);
            }
            check(good && std::fabs(total - want[0]) < 1e-2 && std::fabs(path.values[1] - want[0]) < 1e-2, "path " + std::to_string(round) + " costs " + std::to_string(total) + " best " + std::to_string(want[0]));
        }
        // following the flow arrives, if it's all the same cost
        const auto flow = vecOf<std::uint8_t>(run(spec(OpGridFlow), {dist.data}).data);
        if (want[0] < 1e17)
        {
            int x = 0, y = 0, steps = 0;
            static const int DX[8] = {1, 1, 0, -1, -1, -1, 0, 1}, DY[8] = {0, -1, -1, -1, 0, 1, 1, 1};
            for (; steps < w * h; steps++)
            {
                const int k = flow[static_cast<std::size_t>(y * w + x)];
                if (k > 7)
                    break;
                x += DX[k];
                y += DY[k];
            }
            check(x == x2 && y == y2, "the flow leads to the goal " + std::to_string(round));
        }
        // distance field against brute force
        const auto sdf = vecOf<float>(run(spec(OpGridSdf, {double(w), double(h), 1}), {cost}).data);
        ok = sdf.size() == g.size();
        for (int y = 0; ok && y < h; y++)
            for (int x = 0; ok && x < w; x++)
            {
                const bool inside = g[static_cast<std::size_t>(y * w + x)] >= 1;
                double best = 1e18;
                for (int b = 0; b < h; b++)
                    for (int a = 0; a < w; a++)
                        if ((g[static_cast<std::size_t>(b * w + a)] >= 1) != inside)
                            best = std::min(best, std::hypot(a - x, b - y));
                ok = std::fabs(static_cast<double>(sdf[static_cast<std::size_t>(y * w + x)]) - (inside ? -best : best)) < 1e-3;
            }
        check(ok, "distance field " + std::to_string(round));
    }
}

// --- JSON ------------------------------------------------------------------------------------------------------------
static void json()
{
    const std::string text = "\xEF\xBB\xBF{\"name\":\"Ana \\u00e1\\ud83d\\ude00\\n\", \"hp\": 12.5, \"items\":[{\"id\":1},{\"id\":2,\"tags\":[\"a\",\"b\"]},{\"id\":3e2}], \"ok\":true,\"no\":false,\"nil\":null,\"deep\":{\"items\":[[1,2],[3,4]]},\"hp\":13}";
    const auto o = run(spec(OpJson), {bytes(text)});
    check(o.data && JsonView::valid(o.data->p, o.data->size), "json is valid: " + o.message);
    JsonView v{o.data->p, o.data->size};
    check(v.type(0) == JObject && v.node(0).s.at == 8, "json root");
    check(std::string(v.text(v.node(v.find(0, "name")).s.at)) == "Ana \xC3\xA1\xF0\x9F\x98\x80\n", "json string");
    check(v.node(v.find(0, "hp")).number == 13, "json: the last of two equal names");
    check(v.node(v.find(0, "items[2].id")).number == 300 && v.node(v.find(0, "deep.items[1][0]")).number == 3, "json paths");
    check(v.find(0, "items[3]") == -1 && v.find(0, "nope.x") == -1 && v.find(0, "items[x]") == -1, "json: not there");
    check(std::string(v.text(v.node(v.find(0, "items[1].tags[1]")).s.at)) == "b", "json nested string");
    for (const char* bad : {"", "  ", "{", "[1,]", "{\"a\":1,}", "[1 2]", "tru", "\"abc", "\"\\x\"", "01", "1.", "-", "1e", "[1]]", "{a:1}", "{\"a\" 1}", "\"\x01\"", "[\"\\u12g4\"]", "nulll"})
    {
        Status st;
        const auto e = run(spec(OpJson), {bytes(bad)}, &st);
        check(st == Status::Failed && e.code == BadData && e.message.find("line 1") != std::string::npos, std::string("json refuses ") + bad + " " + e.message);
    }
    Status st;
    run(spec(OpJson), {bytes(std::string(600, '[') + std::string(600, ']'))}, &st);
    check(st == Status::Failed, "json too deep");
    run(spec(OpJson), {bytes(std::string(512, '[') + std::string(512, ']'))}, &st);
    check(st == Status::Done, "json deep enough");
    std::string big = "[";
    std::vector<double> want;
    for (int i = 0; i < 100000; i++)
    {
        char b[64];
        const double x = rnd(-1, 1) * std::pow(10, static_cast<double>(rng() % 40) - 20);
        std::snprintf(b, sizeof b, "%s{\"v\":%.17g}", i ? ",\n " : "", x);
        big += b;
        want.push_back(x);
    }
    big += "]";
    const auto b = run(spec(OpJson), {bytes(big)});
    JsonView bv{b.data->p, b.data->size};
    bool ok = bv.count() == 200001;
    for (std::size_t i = 0; ok && i < want.size(); i++)
        ok = bv.node(static_cast<std::int64_t>(2 + i * 2)).number == want[i];
    check(ok, "json: 100000 numbers are exact");
    for (int i = 0; i < 2000; i++)
    {
        std::string s = text;
        for (int k = 0; k < 3; k++)
            s[rng() % s.size()] = static_cast<char>(rng());
        s.resize(rng() % 4 ? s.size() : rng() % s.size());
        const auto r = run(spec(OpJson), {bytes(s)});
        if (r.data)
        {
            JsonView q{r.data->p, r.data->size};
            q.find(0, "items[1].tags[1]");
        }
    }
    check(true, "damaged json");
}

// --- the pool --------------------------------------------------------------------------------------------------------
struct Counter
{
    std::atomic<int> steps{0}, parts{0}, finished{0}, inside{0}, worst{0}, game{0};
    int want = 1;
    std::uint32_t count = 0;
    bool fail = false;
};
static gmjobs_step GMJOBS_CALL countStep(gmjobs_ctx* ctx, void* user)
{
    Counter& c = *static_cast<Counter*>(user);
    const int in = ++c.inside;
    int w = c.worst;
    while (in > w && !c.worst.compare_exchange_weak(w, in)) {}
    const int k = ++c.steps;
    c.inside--;
    if (c.fail)
    {
        gmjobs_get_table(1)->set_error(ctx, "as asked");
        return GMJOBS_FAILED;
    }
    if (k >= c.want)
        return GMJOBS_DONE;
    if (c.count)
    {
        gmjobs_get_table(1)->parallel(ctx, c.count, [](gmjobs_ctx*, std::uint32_t, void* u) {
            Counter& x = *static_cast<Counter*>(u);
            x.parts++;
            if (x.inside != 0)
                x.worst = 99;
        });
        return GMJOBS_PARALLEL;
    }
    return GMJOBS_MORE;
}
static void GMJOBS_CALL countFinish(gmjobs_id, int status, void* user) { static_cast<Counter*>(user)->finished += status >= 4 ? 1 : 100; }
static void GMJOBS_CALL countGame(gmjobs_id, int, void* user) { static_cast<Counter*>(user)->game++; }

static void poolTest()
{
    const gmjobs_table* t = gmjobs_get_table(1);
    check(t && !gmjobs_get_table(99), "the table and its versions");
    auto submit = [&](Counter& c, std::vector<gmjobs_id> after = {}, int priority = 1) {
        gmjobs_desc d = GMJOBS_DESC_INIT;
        d.name = "count";
        d.step = countStep;
        d.finish = countFinish;
        d.game_finish = countGame;
        d.user = &c;
        d.after = after.data();
        d.after_count = static_cast<std::uint32_t>(after.size());
        d.priority = priority;
        return t->submit(&d);
    };
    {
        std::vector<Counter> all(2000);
        std::vector<gmjobs_id> ids;
        for (std::size_t i = 0; i < all.size(); i++)
        {
            all[i].want = 1 + static_cast<int>(i % 5);
            all[i].count = i % 3 ? 0 : static_cast<std::uint32_t>(i % 50);
            std::vector<gmjobs_id> after;
            if (i % 7 == 0 && i)
                after = {ids[i - 1], ids[i / 2]};
            ids.push_back(submit(all[i], after, static_cast<int>(i % 3)));
            if (i % 97 == 0)
                t->set_priority(ids[i / 2], 2);
        }
        check(pool().waitAll(60000), "2000 jobs end");
        bool ok = true;
        for (auto& c : all)
            ok = ok && c.steps == c.want && c.finished == 1 && c.worst == 1 && c.parts == static_cast<int>(c.count) * (c.want - 1);
        check(ok, "every step and part ran exactly once, never two steps at once");
        for (int i = 0; i < 3; i++)
            pool().frame(1);
        ok = true;
        for (auto& c : all)
            ok = ok && c.game == 1;
        check(ok, "game_finish came once");
        for (int i = 0; i < 10; i++)
            pool().frame(1);
        check(t->status(ids[5]) == 0 && pool().info().jobs == 0, "they are forgotten");
    }
    {
        std::vector<Counter> all(500);
        for (int i = 0; i < 500; i++)
        {
            all[static_cast<std::size_t>(i)].want = 1000000000;
            all[static_cast<std::size_t>(i)].count = i % 2 ? 100 : 0;
            const auto id = submit(all[static_cast<std::size_t>(i)]);
            if (i % 3 == 0)
                t->cancel(id);
            else if (i % 3 == 1)
                t->destroy(id);
        }
        pool().cancelAll();
        check(pool().waitAll(20000), "cancelled jobs end");
        for (int i = 0; i < 2000 && std::any_of(all.begin(), all.end(), [](Counter& c) { return c.finished != 1; }); i++)
            std::this_thread::sleep_for(std::chrono::milliseconds(1)); // destroyed ones end on their thread
        bool ok = true;
        for (auto& c : all)
            ok = ok && c.finished == 1;
        check(ok, "each told once");
        for (int i = 0; i < 10; i++)
            pool().frame(1);
    }
    {
        // a long chain that fails at the start: no recursion
        Counter first;
        first.fail = true;
        pool().hold(true);
        std::vector<Counter> all(20000);
        gmjobs_id last = submit(first);
        for (auto& c : all)
            last = submit(c, {last});
        const JobPtr end = pool().find(last);
        pool().hold(false);
        check(pool().wait(end, 60000) == Status::Failed, "a chain of 20000 fails");
        check(pool().outcome(end).message.find("as asked") != std::string::npos, "and says why: " + pool().outcome(end).message);
        bool ok = true;
        for (auto& c : all)
            ok = ok && c.steps == 0 && c.finished == 1;
        check(ok, "none of them ran");
        for (int i = 0; i < 10; i++)
            pool().frame(1);
    }
    {
        // chain of built-ins: compress -> decompress -> hash; cancel in the middle; group
        const auto v = sample(1000000);
        pool().hold(true);
        const JobPtr a = start(spec(OpCompress, {0, 6}), {from(dataOf(v))});
        const JobPtr b = start(spec(OpDecompress, {3}), {from(a)});
        const JobPtr c = start(spec(OpHash, {3}), {from(b)});
        check(pool().addDependency(a, c) == InvalidArgument, "a circle is refused");
        pool().hold(false);
        check(pool().wait(c, -1) == Status::Done && pool().outcome(c).text == run(spec(OpHash, {3}), {dataOf(v)}).text, "a chain of three");
        const JobPtr d = start(spec(OpHash, {3}), {from(bytes("x"))});
        const JobPtr e = start(spec(OpDecompress, {0}), {from(bytes("rubbish"))});
        const JobPtr g = start(spec(OpGroup), {from(d), from(e)});
        pool().wait(g, -1);
        check(pool().outcome(g).values[0] == 1 && pool().outcome(g).values[1] == 1, "a group counts");
        for (int i = 0; i < 10; i++)
            pool().frame(1);
        pool().cancelAll();
        for (const JobPtr& j : {c, g})
            pool().destroy(j);
    }
    check(pool().info().jobs == 0, "nothing is left");
}

int main()
{
    for (int workers : {-1, 0, 1, 7})
    {
        pool().setWorkers(workers);
        std::printf("--- %d workers\n", pool().workers());
        std::fflush(stdout);
        numbers();
        hashes();
        compression();
        files();
        images();
        grids();
        json();
        poolTest();
        check(Data::totalBlocks == 0 && Data::totalBytes == 0, "no memory left: " + std::to_string(Data::totalBlocks) + " blocks");
    }
    // the end of the game: the write still happens, the rest is cancelled
    pool().setWorkers(2);
    Spec w = spec(OpFileWrite);
    w.s1 = "/tmp/gmjobs_last.bin";
    start(w, {from(start(spec(OpCompress, {1, 9}), {from(dataOf(sample(3000000)))}))});
    start(spec(OpBlur, {1000, 700, 50}), {from(Data::create(2800000))});
    pool().shutdown(10000);
    std::FILE* f = std::fopen("/tmp/gmjobs_last.bin", "rb");
    check(f != nullptr, "a save survives the end of the game");
    if (f)
        std::fclose(f);
    std::remove("/tmp/gmjobs_last.bin");
    Counter c;
    gmjobs_desc d = GMJOBS_DESC_INIT;
    d.step = countStep;
    d.user = &c;
    const auto id = gmjobs_get_table(1)->submit(&d);
    check(gmjobs_get_table(1)->wait(id, 5000) == GMJOBS_STATUS_DONE, "and it starts again after shutdown");
    pool().shutdown(0);
    std::printf("%d passed, %d failed\n", gPass, gFail);
    return gFail ? 1 : 0;
}
