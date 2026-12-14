// GMJobs: jobs over images: RGBA, 8 bits each, rows from the top without gaps, as buffer_get_surface gives them.
#include "kernels.h"

#include <algorithm>

namespace gmjobs
{

namespace
{

// Rows per part so that a part is about 64 K pixels
std::uint32_t rowsPerPart(int width) { return static_cast<std::uint32_t>(std::max(1, 65536 / std::max(1, width))); }

// width and height 0 = what the job before said (a decoded PNG, a resized image)
Step sizeOf(Ctx& c, int& w, int& h, int bytes = 4)
{
    const DataPtr in = c.input();
    if (w == 0 && h == 0)
    {
        w = in->width;
        h = in->height;
        if (w == 0)
            return c.fail(InvalidArgument, "the source doesn't know its size: give width and height");
    }
    if (w < 1 || h < 1 || w > 32768 || h > 32768)
        return c.fail(InvalidArgument, "bad image size " + std::to_string(w) + " x " + std::to_string(h));
    const std::size_t need = static_cast<std::size_t>(w) * static_cast<std::size_t>(h) * static_cast<std::size_t>(bytes);
    if (in->size < need)
        return c.fail(InvalidArgument, "a " + std::to_string(w) + " x " + std::to_string(h) + " image needs " + std::to_string(need) + " bytes, the source has " + std::to_string(in->size));
    return Step::Done;
}

DataPtr createImage(int w, int h, int bytes)
{
    DataPtr d = Data::create(static_cast<std::size_t>(w) * static_cast<std::size_t>(h) * static_cast<std::size_t>(bytes), false);
    if (d)
    {
        d->width = w;
        d->height = h;
    }
    return d;
}

void sizeValues(Ctx& c, int w, int h)
{
    c.value(0, w);
    c.value(1, h);
}

inline std::uint8_t toByte(float v) { return v <= 0 ? 0 : v >= 255 ? 255 : static_cast<std::uint8_t>(v + 0.5f); }

// ---------------------------------------------------------------------------------------------------------------------
// Resize: 0 nearest, 1 linear, 2 Lanczos. The filters widen when shrinking, so nothing is skipped; colours are weighted by
// their alpha, so transparent pixels don't bleed
// ---------------------------------------------------------------------------------------------------------------------

struct ResizeKernel : Kernel
{
    struct Weights
    {
        std::vector<int> first;
        std::vector<float> w; // `taps` for each output pixel
        int taps = 0;
    };
    int w, h, nw, nh, filter;
    int phase = 0;
    std::uint32_t grain = 1;
    DataPtr in, mid, out;
    Weights wx, wy;

    explicit ResizeKernel(const Spec& s)
        : w(static_cast<int>(s.n[0])), h(static_cast<int>(s.n[1])), nw(static_cast<int>(s.n[2])), nh(static_cast<int>(s.n[3])), filter(static_cast<int>(s.n[4]))
    {
    }

    double kernelAt(double x) const
    {
        x = std::fabs(x);
        if (filter == 1)
            return x < 1 ? 1 - x : 0;
        if (x < 1e-9)
            return 1;
        if (x >= 3)
            return 0;
        const double p = 3.14159265358979323846 * x;
        return 3 * std::sin(p) * std::sin(p / 3) / (p * p);
    }

    void weigh(Weights& t, int from, int to) const
    {
        const double scale = static_cast<double>(from) / to, wide = std::max(1.0, scale), radius = (filter == 1 ? 1 : 3) * wide;
        t.taps = std::min(from, static_cast<int>(std::ceil(radius)) * 2 + 1);
        t.first.resize(static_cast<std::size_t>(to));
        t.w.assign(static_cast<std::size_t>(to) * static_cast<std::size_t>(t.taps), 0);
        for (int i = 0; i < to; i++)
        {
            const double centre = (i + 0.5) * scale - 0.5;
            const int lo = static_cast<int>(std::ceil(centre - radius));
            const int first = std::max(0, std::min(lo, from - t.taps));
            float* q = &t.w[static_cast<std::size_t>(i) * static_cast<std::size_t>(t.taps)];
            double sum = 0;
            for (int k = lo; k <= centre + radius; k++)
                sum += kernelAt((k - centre) / wide);
            for (int k = lo; k <= centre + radius; k++)
            {
                // pixels outside repeat the edge
                const int at = std::max(0, std::min(k, from - 1)) - first;
                if (at >= 0 && at < t.taps)
                    q[at] += static_cast<float>(kernelAt((k - centre) / wide) / sum);
            }
            t.first[static_cast<std::size_t>(i)] = first;
        }
    }

    Step step(Ctx& c) override
    {
        if (phase == 0)
        {
            if (sizeOf(c, w, h) == Step::Failed)
                return Step::Failed;
            if (nw < 1 || nh < 1 || nw > 32768 || nh > 32768)
                return c.fail(InvalidArgument, "bad new size");
            in = c.input();
            out = createImage(nw, nh, 4);
            if (!out)
                return c.noMemory();
            sizeValues(c, nw, nh);
            if (filter == 0)
            {
                phase = 2;
                grain = rowsPerPart(nw);
                return c.parallel(chunksOf(static_cast<std::size_t>(nh), grain), 0, 1);
            }
            weigh(wx, w, nw);
            weigh(wy, h, nh);
            mid = Data::create(static_cast<std::size_t>(nw) * static_cast<std::size_t>(h) * 16, false);
            if (!mid)
                return c.noMemory();
            phase = 1;
            grain = rowsPerPart(std::max(w, nw * wx.taps / 2));
            return c.parallel(chunksOf(static_cast<std::size_t>(h), grain), 0, 0.5f);
        }
        if (phase == 1)
        {
            phase = 2;
            grain = rowsPerPart(nw * std::max(1, wy.taps / 2));
            return c.parallel(chunksOf(static_cast<std::size_t>(nh), grain), 0.5f, 1);
        }
        c.result(out);
        return Step::Done;
    }

    void run(Ctx&, std::uint32_t index) override
    {
        const int y0 = static_cast<int>(index * grain), y1 = std::min(phase == 1 ? h : nh, y0 + static_cast<int>(grain));
        if (filter == 0)
            for (int y = y0; y < y1; y++)
            {
                const std::uint8_t* row = in->p + static_cast<std::size_t>(std::min(h - 1, static_cast<int>((y + 0.5) * h / nh))) * static_cast<std::size_t>(w) * 4;
                std::uint8_t* to = out->p + static_cast<std::size_t>(y) * static_cast<std::size_t>(nw) * 4;
                for (int x = 0; x < nw; x++)
                    std::memcpy(to + x * 4, row + std::min(w - 1, static_cast<int>((x + 0.5) * w / nw)) * 4, 4);
            }
        else if (phase == 1)
            across(y0, y1);
        else
            down(y0, y1);
    }

    void across(int y0, int y1)
    {
        std::vector<float> line(static_cast<std::size_t>(w) * 4);
        for (int y = y0; y < y1; y++)
        {
            const std::uint8_t* p = in->p + static_cast<std::size_t>(y) * static_cast<std::size_t>(w) * 4;
            for (std::size_t x = 0; x < static_cast<std::size_t>(w) * 4; x += 4)
            {
                const float a = p[x + 3] * (1.0f / 255);
                line[x] = p[x] * a;
                line[x + 1] = p[x + 1] * a;
                line[x + 2] = p[x + 2] * a;
                line[x + 3] = p[x + 3];
            }
            float* to = reinterpret_cast<float*>(mid->p) + static_cast<std::size_t>(y) * static_cast<std::size_t>(nw) * 4;
            for (int x = 0; x < nw; x++, to += 4)
            {
                const float* q = &wx.w[static_cast<std::size_t>(x) * static_cast<std::size_t>(wx.taps)];
                const float* f = &line[static_cast<std::size_t>(wx.first[static_cast<std::size_t>(x)]) * 4];
                float s[4] = {0, 0, 0, 0};
                for (int k = 0; k < wx.taps; k++, f += 4)
                    for (int ch = 0; ch < 4; ch++)
                        s[ch] += f[ch] * q[k];
                std::memcpy(to, s, 16);
            }
        }
    }

    void down(int y0, int y1)
    {
        const std::size_t n = static_cast<std::size_t>(nw) * 4;
        std::vector<float> sum(n);
        for (int y = y0; y < y1; y++)
        {
            std::fill(sum.begin(), sum.end(), 0.0f);
            const float* q = &wy.w[static_cast<std::size_t>(y) * static_cast<std::size_t>(wy.taps)];
            for (int k = 0; k < wy.taps; k++)
            {
                if (q[k] == 0)
                    continue;
                const float* f = reinterpret_cast<const float*>(mid->p) + static_cast<std::size_t>(wy.first[static_cast<std::size_t>(y)] + k) * n;
                for (std::size_t x = 0; x < n; x++)
                    sum[x] += f[x] * q[k];
            }
            std::uint8_t* to = out->p + static_cast<std::size_t>(y) * n;
            for (std::size_t x = 0; x < n; x += 4)
            {
                const float a = sum[x + 3], m = a > 0.5f ? 255.0f / a : 0;
                to[x] = toByte(sum[x] * m);
                to[x + 1] = toByte(sum[x + 1] * m);
                to[x + 2] = toByte(sum[x + 2] * m);
                to[x + 3] = toByte(a);
            }
        }
    }
};

// ---------------------------------------------------------------------------------------------------------------------
// Blur: three box blurs each way, which comes within about 3 % of a true Gaussian and takes the same time for every radius
// ---------------------------------------------------------------------------------------------------------------------

struct BlurKernel : Kernel
{
    static constexpr int kStrip = 16; // columns blurred together
    int w, h;
    double radius;
    int box[3] = {1, 1, 1};
    int phase = 0;
    std::uint32_t grain = 1;
    DataPtr in, mid, out;

    explicit BlurKernel(const Spec& s) : w(static_cast<int>(s.n[0])), h(static_cast<int>(s.n[1])), radius(s.n[2]) {}

    Step step(Ctx& c) override
    {
        if (phase == 0)
        {
            if (sizeOf(c, w, h) == Step::Failed)
                return Step::Failed;
            in = c.input();
            // the three odd box widths whose variance is nearest to sigma^2 (sigma = radius / 2)
            const double sigma = radius / 2, v = 12 * sigma * sigma;
            int lo = static_cast<int>(std::floor(std::sqrt(v / 3 + 1)));
            if (lo % 2 == 0)
                lo--;
            lo = std::max(1, lo);
            const int m = static_cast<int>(std::floor((v - 3.0 * lo * lo - 12.0 * lo - 9) / (-4.0 * lo - 4) + 0.5));
            for (int i = 0; i < 3; i++)
                box[i] = i < m ? lo : lo + 2;
            out = createImage(w, h, 4);
            mid = Data::create(static_cast<std::size_t>(w) * static_cast<std::size_t>(h) * 16, false);
            if (!out || !mid)
                return c.noMemory();
            sizeValues(c, w, h);
            phase = 1;
            grain = rowsPerPart(w * 2);
            return c.parallel(chunksOf(static_cast<std::size_t>(h), grain), 0, 0.5f);
        }
        if (phase == 1)
        {
            phase = 2;
            grain = kStrip;
            return c.parallel(chunksOf(static_cast<std::size_t>(w), grain), 0.5f, 1);
        }
        c.result(out);
        return Step::Done;
    }

    // n pixels of `lanes` floats, from a to b; the edge repeats
    static void boxBlur(const float* a, float* b, int n, int lanes, int width)
    {
        const int r = width / 2;
        const double inv = 1.0 / width;
        std::vector<double> sum(static_cast<std::size_t>(lanes), 0);
        auto px = [&](int i) { return a + static_cast<std::ptrdiff_t>(std::max(0, std::min(i, n - 1))) * lanes; };
        for (int i = -r; i <= r; i++)
            for (int l = 0; l < lanes; l++)
                sum[static_cast<std::size_t>(l)] += static_cast<double>(px(i)[l]);
        for (int i = 0; i < n; i++, b += lanes)
        {
            const float *add = px(i + r + 1), *sub = px(i - r);
            for (int l = 0; l < lanes; l++)
            {
                double& s = sum[static_cast<std::size_t>(l)];
                b[l] = static_cast<float>(s * inv);
                s += static_cast<double>(add[l]) - static_cast<double>(sub[l]);
            }
        }
    }

    void three(std::vector<float>& a, std::vector<float>& b, int n, int lanes) const
    {
        for (int k : box)
            if (k > 1)
            {
                boxBlur(a.data(), b.data(), n, lanes, k);
                a.swap(b);
            }
    }

    void run(Ctx&, std::uint32_t index) override
    {
        const std::size_t row = static_cast<std::size_t>(w) * 4;
        float* m = reinterpret_cast<float*>(mid->p);
        if (phase == 1)
        {
            const int y0 = static_cast<int>(index * grain), y1 = std::min(h, y0 + static_cast<int>(grain));
            std::vector<float> a(row), b(row);
            for (int y = y0; y < y1; y++)
            {
                const std::uint8_t* p = in->p + static_cast<std::size_t>(y) * row;
                for (std::size_t x = 0; x < row; x += 4)
                {
                    const float al = p[x + 3] * (1.0f / 255);
                    a[x] = p[x] * al;
                    a[x + 1] = p[x + 1] * al;
                    a[x + 2] = p[x + 2] * al;
                    a[x + 3] = p[x + 3];
                }
                three(a, b, w, 4);
                std::memcpy(m + static_cast<std::size_t>(y) * row, a.data(), row * sizeof(float));
            }
            return;
        }
        const int x0 = static_cast<int>(index) * kStrip, cols = std::min(w - x0, kStrip), lanes = cols * 4;
        const std::size_t n = static_cast<std::size_t>(h) * static_cast<std::size_t>(lanes);
        std::vector<float> a(n), b(n);
        for (int y = 0; y < h; y++)
            std::memcpy(&a[static_cast<std::size_t>(y) * static_cast<std::size_t>(lanes)], m + static_cast<std::size_t>(y) * row + x0 * 4, static_cast<std::size_t>(lanes) * sizeof(float));
        three(a, b, h, lanes);
        for (int y = 0; y < h; y++)
        {
            const float* f = &a[static_cast<std::size_t>(y) * static_cast<std::size_t>(lanes)];
            std::uint8_t* to = out->p + static_cast<std::size_t>(y) * row + x0 * 4;
            for (int x = 0; x < lanes; x += 4)
            {
                const float al = f[x + 3], k = al > 0.5f ? 255.0f / al : 0;
                to[x] = toByte(f[x] * k);
                to[x + 1] = toByte(f[x + 1] * k);
                to[x + 2] = toByte(f[x + 2] * k);
                to[x + 3] = toByte(al);
            }
        }
    }
};

// ---------------------------------------------------------------------------------------------------------------------
// Simple conversions (JobsImageOp)
// ---------------------------------------------------------------------------------------------------------------------

enum Convert { SwapRedBlue, Grayscale, Invert, Premultiply, Unpremultiply, FlipX, FlipY, Rotate90, Rotate180, Rotate270, ToGray8, ToAlpha8, FromGray8 };

inline int luma(const std::uint8_t* p) { return (p[0] * 4899 + p[1] * 9617 + p[2] * 1868 + 8192) >> 14; } // Rec. 601

struct ConvertKernel : Kernel
{
    int w, h, op;
    int ow = 0, oh = 0;
    bool started = false;
    std::uint32_t grain = 1;
    DataPtr in, out;

    explicit ConvertKernel(const Spec& s) : w(static_cast<int>(s.n[0])), h(static_cast<int>(s.n[1])), op(static_cast<int>(s.n[2])) {}

    Step step(Ctx& c) override
    {
        if (started)
        {
            c.result(out);
            return Step::Done;
        }
        started = true;
        if (sizeOf(c, w, h, op == FromGray8 ? 1 : 4) == Step::Failed)
            return Step::Failed;
        in = c.input();
        const bool turned = op == Rotate90 || op == Rotate270;
        ow = turned ? h : w;
        oh = turned ? w : h;
        out = createImage(ow, oh, op == ToGray8 || op == ToAlpha8 ? 1 : 4);
        if (!out)
            return c.noMemory();
        sizeValues(c, ow, oh);
        grain = rowsPerPart(ow);
        return c.parallel(chunksOf(static_cast<std::size_t>(oh), grain), 0, 1);
    }

    void run(Ctx&, std::uint32_t index) override
    {
        const int y0 = static_cast<int>(index * grain), y1 = std::min(oh, y0 + static_cast<int>(grain));
        for (int y = y0; y < y1; y++)
            line(y);
    }

    const std::uint8_t* at(int x, int y) const { return in->p + (static_cast<std::size_t>(y) * static_cast<std::size_t>(w) + static_cast<std::size_t>(x)) * 4; }

    void line(int y)
    {
        const std::size_t n = static_cast<std::size_t>(ow);
        if (op == ToGray8 || op == ToAlpha8)
        {
            const std::uint8_t* p = at(0, y);
            std::uint8_t* q = out->p + static_cast<std::size_t>(y) * n;
            for (std::size_t x = 0; x < n; x++, p += 4)
                q[x] = op == ToAlpha8 ? p[3] : static_cast<std::uint8_t>(luma(p));
            return;
        }
        std::uint8_t* q = out->p + static_cast<std::size_t>(y) * n * 4;
        if (op == FromGray8)
        {
            const std::uint8_t* p = in->p + static_cast<std::size_t>(y) * n;
            for (std::size_t x = 0; x < n; x++, q += 4)
            {
                q[0] = q[1] = q[2] = p[x];
                q[3] = 255;
            }
            return;
        }
        if (op == FlipY)
        {
            std::memcpy(q, at(0, h - 1 - y), n * 4);
            return;
        }
        for (int x = 0; x < ow; x++, q += 4)
        {
            const std::uint8_t* p;
            switch (op)
            {
            case FlipX: p = at(w - 1 - x, y); break;
            case Rotate90: p = at(w - 1 - y, x); break; // counter-clockwise, like image_angle
            case Rotate180: p = at(w - 1 - x, h - 1 - y); break;
            case Rotate270: p = at(y, h - 1 - x); break;
            default: p = at(x, y); break;
            }
            switch (op)
            {
            case SwapRedBlue: q[0] = p[2]; q[1] = p[1]; q[2] = p[0]; q[3] = p[3]; break;
            case Grayscale: q[0] = q[1] = q[2] = static_cast<std::uint8_t>(luma(p)); q[3] = p[3]; break;
            case Invert:
                for (int k = 0; k < 3; k++)
                    q[k] = static_cast<std::uint8_t>(255 - p[k]);
                q[3] = p[3];
                break;
            case Premultiply:
                for (int k = 0; k < 3; k++)
                    q[k] = static_cast<std::uint8_t>((p[k] * p[3] + 127) / 255);
                q[3] = p[3];
                break;
            case Unpremultiply:
                for (int k = 0; k < 3; k++)
                    q[k] = p[3] ? static_cast<std::uint8_t>(std::min(255, (p[k] * 255 + p[3] / 2) / p[3])) : std::uint8_t(0);
                q[3] = p[3];
                break;
            default: std::memcpy(q, p, 4); break;
            }
        }
    }
};

// 4 rows of 5: new r, g, b, a from r, g, b, a and a constant, all 0 to 1
struct MatrixKernel : Kernel
{
    int w, h;
    float m[20] = {};
    bool started = false;
    std::uint32_t grain = 1;
    DataPtr in, out;

    explicit MatrixKernel(const Spec& s) : w(static_cast<int>(s.n[0])), h(static_cast<int>(s.n[1]))
    {
        for (std::size_t i = 0; i < 20 && i < s.list.size(); i++)
            m[i] = static_cast<float>(s.list[i] * (i % 5 == 4 ? 255 : 1));
    }
    Step step(Ctx& c) override
    {
        if (started)
        {
            c.result(out);
            return Step::Done;
        }
        started = true;
        if (sizeOf(c, w, h) == Step::Failed)
            return Step::Failed;
        in = c.input();
        out = createImage(w, h, 4);
        if (!out)
            return c.noMemory();
        sizeValues(c, w, h);
        grain = rowsPerPart(w);
        return c.parallel(chunksOf(static_cast<std::size_t>(h), grain), 0, 1);
    }
    void run(Ctx&, std::uint32_t index) override
    {
        const std::size_t row = static_cast<std::size_t>(w) * 4;
        const std::size_t from = index * static_cast<std::size_t>(grain) * row, to = std::min(row * static_cast<std::size_t>(h), from + static_cast<std::size_t>(grain) * row);
        for (std::size_t i = from; i < to; i += 4)
        {
            const std::uint8_t* p = in->p + i;
            const float r = p[0], g = p[1], b = p[2], a = p[3];
            for (std::size_t k = 0; k < 4; k++)
                out->p[i + k] = toByte(m[k * 5] * r + m[k * 5 + 1] * g + m[k * 5 + 2] * b + m[k * 5 + 3] * a + m[k * 5 + 4]);
        }
    }
};

// ---------------------------------------------------------------------------------------------------------------------
// PNG
// ---------------------------------------------------------------------------------------------------------------------

void putBig(std::uint8_t* p, std::uint32_t v)
{
    for (int i = 0; i < 4; i++)
        p[i] = static_cast<std::uint8_t>(v >> (24 - 8 * i));
}
std::uint32_t getBig(const std::uint8_t* p)
{
    return static_cast<std::uint32_t>(p[0]) << 24 | static_cast<std::uint32_t>(p[1]) << 16 | static_cast<std::uint32_t>(p[2]) << 8 | p[3];
}
int paeth(int a, int b, int c)
{
    const int p = a + b - c, pa = std::abs(p - a), pb = std::abs(p - b), pc = std::abs(p - c);
    return pa <= pb && pa <= pc ? a : pb <= pc ? b : c;
}

const std::uint8_t kPng[8] = {0x89, 'P', 'N', 'G', '\r', '\n', 0x1A, '\n'};

struct PngEncodeKernel : Kernel
{
    int w, h, level;
    int phase = 0, channels = 4;
    std::uint32_t grain = 1;
    std::atomic<bool> seeThrough{false};
    DataPtr in, rows;
    DeflateBlocks blocks;
    std::vector<std::uint32_t> crcs;

    explicit PngEncodeKernel(const Spec& s) : w(static_cast<int>(s.n[0])), h(static_cast<int>(s.n[1])), level(static_cast<int>(s.n[2])) {}

    std::size_t stride() const { return static_cast<std::size_t>(w) * static_cast<std::size_t>(channels) + 1; }

    Step step(Ctx& c) override
    {
        switch (phase++)
        {
        case 0:
            if (sizeOf(c, w, h) == Step::Failed)
                return Step::Failed;
            in = c.input();
            sizeValues(c, w, h);
            grain = rowsPerPart(w);
            return c.parallel(chunksOf(static_cast<std::size_t>(h), grain), 0, 0.05f); // opaque?
        case 1:
            channels = seeThrough ? 4 : 3;
            rows = Data::create(stride() * static_cast<std::size_t>(h), false);
            if (!rows)
                return c.noMemory();
            return c.parallel(chunksOf(static_cast<std::size_t>(h), grain), 0.05f, 0.3f); // filters
        case 2:
            blocks.begin(rows->p, rows->size, level);
            crcs.assign(blocks.count(), 0);
            return c.parallel(blocks.count(), 0.3f, 1);
        default: break;
        }
        // one IDAT chunk per block: their checksums are already there
        const std::uint32_t n = blocks.count();
        DataPtr out = Data::create(8 + 25 + blocks.total() + 12u * n + 2 + 16 + 12, false);
        if (!out)
            return c.noMemory();
        std::uint8_t* p = out->p;
        std::memcpy(p, kPng, 8);
        p += 8;
        std::uint8_t head[13] = {};
        putBig(head, static_cast<std::uint32_t>(w));
        putBig(head + 4, static_cast<std::uint32_t>(h));
        head[8] = 8;
        head[9] = channels == 4 ? 6 : 2;
        p = chunk(p, "IHDR", head, 13);
        for (std::uint32_t i = 0; i < n; i++)
        {
            const auto& b = blocks.out[i];
            const std::size_t extra = i == 0 ? 2 : 0;
            putBig(p, static_cast<std::uint32_t>(b.size() + extra));
            std::memcpy(p + 4, "IDAT", 4);
            if (extra)
            {
                p[8] = 0x78;
                p[9] = 0x9C;
            }
            if (!b.empty())
                std::memcpy(p + 8 + extra, b.data(), b.size());
            p += 8 + extra + b.size();
            putBig(p, crcs[i]);
            p += 4;
        }
        std::uint8_t adler[4];
        putBig(adler, blocks.adlerOfAll());
        p = chunk(p, "IDAT", adler, 4);
        p = chunk(p, "IEND", nullptr, 0);
        out->resize(static_cast<std::size_t>(p - out->p));
        c.result(out);
        return Step::Done;
    }

    static std::uint8_t* chunk(std::uint8_t* p, const char* type, const std::uint8_t* d, std::size_t n)
    {
        putBig(p, static_cast<std::uint32_t>(n));
        std::memcpy(p + 4, type, 4);
        if (n)
            std::memcpy(p + 8, d, n);
        putBig(p + 8 + n, crc32(0, p + 4, n + 4));
        return p + 12 + n;
    }

    void run(Ctx& c, std::uint32_t index) override
    {
        if (phase == 3)
        {
            if (!blocks.run(index))
            {
                c.noMemory();
                return;
            }
            const std::uint8_t head[6] = {'I', 'D', 'A', 'T', 0x78, 0x9C};
            std::uint32_t crc = crc32(0, head, index == 0 ? 6 : 4);
            crcs[index] = crc32(crc, blocks.out[index].data(), blocks.out[index].size());
            return;
        }
        const int y0 = static_cast<int>(index * grain), y1 = std::min(h, y0 + static_cast<int>(grain));
        const std::size_t row = static_cast<std::size_t>(w) * 4;
        if (phase == 1)
        {
            if (seeThrough)
                return;
            for (const std::uint8_t *p = in->p + static_cast<std::size_t>(y0) * row + 3, *e = in->p + static_cast<std::size_t>(y1) * row; p < e; p += 4)
                if (*p != 255)
                {
                    seeThrough = true;
                    return;
                }
            return;
        }
        std::vector<std::uint8_t> prev(stride() + 8, 0), cur(stride() + 8, 0), tries[5];
        for (auto& t : tries)
            t.resize(stride());
        if (y0 > 0)
            pack(y0 - 1, prev);
        for (int y = y0; y < y1; y++)
        {
            pack(y, cur);
            filter(cur, prev, tries, rows->p + static_cast<std::size_t>(y) * stride());
            prev.swap(cur);
        }
    }

    // the bytes of a row, with `channels` zeros before them
    void pack(int y, std::vector<std::uint8_t>& to) const
    {
        const std::uint8_t* p = in->p + static_cast<std::size_t>(y) * static_cast<std::size_t>(w) * 4;
        std::uint8_t* q = to.data() + channels;
        for (int x = 0; x < w; x++, p += 4, q += channels)
            std::memcpy(q, p, static_cast<std::size_t>(channels));
    }

    // the filter whose bytes have the smallest sum, as every PNG library guesses
    void filter(const std::vector<std::uint8_t>& cur, const std::vector<std::uint8_t>& prev, std::vector<std::uint8_t>* tries, std::uint8_t* to) const
    {
        const std::size_t n = stride() - 1, ch = static_cast<std::size_t>(channels);
        const std::uint8_t *x = cur.data() + ch, *a = cur.data(), *b = prev.data() + ch, *c = prev.data();
        if (level <= 1)
        {
            to[0] = 1;
            for (std::size_t i = 0; i < n; i++)
                to[1 + i] = static_cast<std::uint8_t>(x[i] - a[i]);
            return;
        }
        long best = -1;
        int which = 0;
        for (int f = 0; f < 5; f++)
        {
            std::uint8_t* t = tries[f].data();
            long sum = 0;
            switch (f)
            {
            case 0: std::memcpy(t, x, n); break;
            case 1: for (std::size_t i = 0; i < n; i++) t[i] = static_cast<std::uint8_t>(x[i] - a[i]); break;
            case 2: for (std::size_t i = 0; i < n; i++) t[i] = static_cast<std::uint8_t>(x[i] - b[i]); break;
            case 3: for (std::size_t i = 0; i < n; i++) t[i] = static_cast<std::uint8_t>(x[i] - ((a[i] + b[i]) >> 1)); break;
            default: for (std::size_t i = 0; i < n; i++) t[i] = static_cast<std::uint8_t>(x[i] - paeth(a[i], b[i], c[i])); break;
            }
            for (std::size_t i = 0; i < n; i++)
                sum += std::abs(static_cast<int>(static_cast<std::int8_t>(t[i])));
            if (best < 0 || sum < best)
            {
                best = sum;
                which = f;
            }
        }
        to[0] = static_cast<std::uint8_t>(which);
        std::memcpy(to + 1, tries[which].data(), n);
    }
};

struct PngDecodeKernel : Kernel
{
    int phase = 0;
    int w = 0, h = 0, depth = 8, kind = 6, interlace = 0, pass = 0, y = 0;
    std::vector<std::uint8_t> idat, palette, alpha;
    Inflater inflate;
    DataPtr out;
    std::size_t at = 0;
    std::vector<std::uint8_t> prev;

    explicit PngDecodeKernel(const Spec&) {}

    int channels() const { return kind == 0 || kind == 3 ? 1 : kind == 2 ? 3 : kind == 4 ? 2 : 4; }
    std::size_t lineSize(int width) const { return (static_cast<std::size_t>(width) * static_cast<std::size_t>(channels() * depth) + 7) / 8; }
    // Adam7: the 7 small images
    void passSize(int k, int& pw, int& ph, int& x0, int& y0, int& dx, int& dy) const
    {
        static const int X0[7] = {0, 4, 0, 2, 0, 1, 0}, Y0[7] = {0, 0, 4, 0, 2, 0, 1}, DX[7] = {8, 8, 4, 4, 2, 2, 1}, DY[7] = {8, 8, 8, 4, 4, 2, 2};
        x0 = interlace ? X0[k] : 0;
        y0 = interlace ? Y0[k] : 0;
        dx = interlace ? DX[k] : 1;
        dy = interlace ? DY[k] : 1;
        pw = (w - x0 + dx - 1) / dx;
        ph = (h - y0 + dy - 1) / dy;
    }

    Step chunks(Ctx& c)
    {
        const Data& in = *c.input();
        if (in.size < 33 || std::memcmp(in.p, kPng, 8) != 0)
            return c.fail(BadData, "not a PNG");
        bool head = false, end = false;
        for (std::size_t p = 8; !end;)
        {
            if (p + 12 > in.size)
                return c.fail(BadData, "the PNG ends too early");
            const std::size_t n = getBig(in.p + p);
            const std::uint8_t *type = in.p + p + 4, *d = in.p + p + 8;
            if (n > in.size - p - 12)
                return c.fail(BadData, "the PNG ends too early");
            auto is = [type](const char* s) { return std::memcmp(type, s, 4) == 0; };
            if (is("IHDR") && n == 13)
            {
                head = true;
                const std::uint32_t uw = getBig(d), uh = getBig(d + 4);
                depth = d[8];
                kind = d[9];
                interlace = d[12];
                const bool known = (kind == 0 && (depth == 1 || depth == 2 || depth == 4 || depth == 8 || depth == 16)) || (kind == 3 && (depth == 1 || depth == 2 || depth == 4 || depth == 8)) ||
                                   ((kind == 2 || kind == 4 || kind == 6) && (depth == 8 || depth == 16));
                if (uw < 1 || uh < 1 || uw > 32768 || uh > 32768 || !known || interlace > 1 || d[10] || d[11])
                    return c.fail(BadData, "a PNG of a kind that doesn't exist, or larger than 32768");
                w = static_cast<int>(uw);
                h = static_cast<int>(uh);
            }
            else if (!head)
                return c.fail(BadData, "a PNG without a header");
            else if (is("PLTE"))
                palette.assign(d, d + n);
            else if (is("tRNS"))
                alpha.assign(d, d + n);
            else if (is("IDAT"))
                idat.insert(idat.end(), d, d + n);
            else if (is("IEND"))
                end = true;
            p += 12 + n;
        }
        if (kind == 3 && palette.empty())
            return c.fail(BadData, "a PNG without its palette");
        std::size_t total = 0;
        for (int k = 0; k < (interlace ? 7 : 1); k++)
        {
            int pw, ph, x0, y0, dx, dy;
            passSize(k, pw, ph, x0, y0, dx, dy);
            if (pw > 0 && ph > 0)
                total += (lineSize(pw) + 1) * static_cast<std::size_t>(ph);
        }
        out = createImage(w, h, 4);
        if (!out || !inflate.begin(idat.data(), idat.size(), true, total, std::max<std::size_t>(total, 4096)))
            return c.noMemory();
        at = total;
        sizeValues(c, w, h);
        return Step::More;
    }

    Step step(Ctx& c) override
    {
        if (phase == 0)
        {
            phase = 1;
            return chunks(c);
        }
        if (phase == 1)
        {
            const Inflater::Result r = inflate.step();
            if (r == Inflater::NoMemory)
                return c.noMemory();
            if (r == Inflater::Broken && inflate.done < at)
                return c.fail(BadData, "the PNG's pixels are damaged");
            if (r == Inflater::Going)
            {
                c.progress(0.7 * static_cast<double>(inflate.done) / static_cast<double>(at));
                return Step::More;
            }
            if (inflate.done < at)
                return c.fail(BadData, "the PNG has too few pixels");
            at = 0;
            phase = 2;
            return Step::More;
        }
        // unfilter about 64 K pixels
        for (int pixels = 0; pixels < 65536;)
        {
            int pw, ph, x0, y0, dx, dy;
            passSize(pass, pw, ph, x0, y0, dx, dy);
            if (pw < 1 || ph < 1 || y >= ph)
            {
                y = 0;
                prev.clear();
                if (++pass < (interlace ? 7 : 1))
                    continue;
                c.result(out);
                return Step::Done;
            }
            const std::size_t n = lineSize(pw), bpp = static_cast<std::size_t>(std::max(1, channels() * depth / 8));
            std::uint8_t* line = inflate.out->p + at;
            if (prev.empty())
                prev.assign(n, 0);
            if (line[0] > 4)
                return c.fail(BadData, "the PNG's pixels are damaged");
            unfilter(line[0], line + 1, prev.data(), n, bpp);
            for (int x = 0; x < pw; x++)
                pixel(line + 1, x, out->p + (static_cast<std::size_t>(y0 + y * dy) * static_cast<std::size_t>(w) + static_cast<std::size_t>(x0 + x * dx)) * 4);
            std::memcpy(prev.data(), line + 1, n);
            at += n + 1;
            y++;
            pixels += pw;
        }
        c.progress(0.7 + 0.3 * static_cast<double>(at) / static_cast<double>(inflate.done));
        return Step::More;
    }

    static void unfilter(int f, std::uint8_t* x, const std::uint8_t* b, std::size_t n, std::size_t bpp)
    {
        for (std::size_t i = 0; i < n && f; i++)
        {
            const int a = i >= bpp ? x[i - bpp] : 0, up = b[i], c = i >= bpp ? b[i - bpp] : 0;
            x[i] = static_cast<std::uint8_t>(x[i] + (f == 1 ? a : f == 2 ? up : f == 3 ? (a + up) >> 1 : paeth(a, up, c)));
        }
    }

    void pixel(const std::uint8_t* line, int x, std::uint8_t* q) const
    {
        const std::size_t i = static_cast<std::size_t>(x);
        if (kind == 0 || kind == 3)
        {
            int v;
            if (depth == 16)
                v = line[i * 2];
            else if (depth == 8)
                v = line[i];
            else
            {
                const std::size_t bit = i * static_cast<std::size_t>(depth);
                v = (line[bit / 8] >> (8 - depth - static_cast<int>(bit % 8))) & ((1 << depth) - 1);
            }
            if (kind == 3)
            {
                const std::size_t k = static_cast<std::size_t>(v);
                for (std::size_t n = 0; n < 3; n++)
                    q[n] = k * 3 + n < palette.size() ? palette[k * 3 + n] : std::uint8_t(0);
                q[3] = k < alpha.size() ? alpha[k] : std::uint8_t(255);
                return;
            }
            const int full = depth == 16 ? (line[i * 2] << 8 | line[i * 2 + 1]) : v;
            q[3] = alpha.size() >= 2 && full == (alpha[0] << 8 | alpha[1]) ? std::uint8_t(0) : std::uint8_t(255);
            q[0] = q[1] = q[2] = static_cast<std::uint8_t>(depth < 8 ? v * 255 / ((1 << depth) - 1) : v);
            return;
        }
        const std::size_t s = depth == 16 ? 2 : 1, ch = static_cast<std::size_t>(channels());
        const std::uint8_t* p = line + i * ch * s;
        if (kind == 4)
        {
            q[0] = q[1] = q[2] = p[0];
            q[3] = p[s];
            return;
        }
        for (std::size_t n = 0; n < 3; n++)
            q[n] = p[n * s];
        q[3] = kind == 6 ? p[3 * s] : std::uint8_t(255);
        if (kind == 2 && alpha.size() >= 6)
        {
            bool same = true;
            for (std::size_t n = 0; n < 3; n++)
                same = same && (s == 2 ? (p[n * 2] << 8 | p[n * 2 + 1]) : p[n]) == (alpha[n * 2] << 8 | alpha[n * 2 + 1]);
            if (same)
                q[3] = 0;
        }
    }
};

} // namespace

std::unique_ptr<Kernel> makeImage(const Spec& s)
{
    switch (s.op)
    {
    case OpResize: return std::make_unique<ResizeKernel>(s);
    case OpBlur: return std::make_unique<BlurKernel>(s);
    case OpConvert: return std::make_unique<ConvertKernel>(s);
    case OpColorMatrix: return std::make_unique<MatrixKernel>(s);
    case OpEncodePng: return std::make_unique<PngEncodeKernel>(s);
    case OpDecodePng: return std::make_unique<PngDecodeKernel>(s);
    default: return nullptr;
    }
}

} // namespace gmjobs
