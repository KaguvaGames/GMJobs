// GMJobs: jobs over grids of cells. A cost grid has one byte per cell, rows from the top: 0 = wall, 1 to 255 = what it costs to
// enter the cell.
#include "kernels.h"

#include <algorithm>

namespace gmjobs
{

namespace
{

constexpr float kFar = std::numeric_limits<float>::infinity();
constexpr float kDiagonal = 1.41421356f;
// 0 = right, then counter-clockwise: direction * 45 is a GameMaker direction
const int kDx[8] = {1, 1, 0, -1, -1, -1, 0, 1};
const int kDy[8] = {0, -1, -1, -1, 0, 1, 1, 1};

Step gridSize(Ctx& c, int& w, int& h, std::size_t bytes)
{
    const DataPtr in = c.input();
    if (w == 0 && h == 0)
    {
        w = in->width;
        h = in->height;
    }
    if (w < 1 || h < 1 || w > 32768 || h > 32768)
        return c.fail(InvalidArgument, "bad grid size " + std::to_string(w) + " x " + std::to_string(h));
    if (in->size < static_cast<std::size_t>(w) * static_cast<std::size_t>(h) * bytes)
        return c.fail(InvalidArgument, "the source is too small for a grid of " + std::to_string(w) + " x " + std::to_string(h));
    return Step::Done;
}

struct Node
{
    float f;
    std::uint32_t cell;
};
// A binary heap; equal costs leave in the order of their cells, so every platform finds the same path
struct Heap
{
    std::vector<Node> v;
    static bool later(const Node& a, const Node& b) { return a.f != b.f ? a.f > b.f : a.cell > b.cell; }
    void push(float f, std::uint32_t cell)
    {
        v.push_back({f, cell});
        std::push_heap(v.begin(), v.end(), later);
    }
    Node pop()
    {
        std::pop_heap(v.begin(), v.end(), later);
        const Node n = v.back();
        v.pop_back();
        return n;
    }
};

// What both searches share: the cells around one, without cutting the corners of walls
struct Grid
{
    const std::uint8_t* cost = nullptr;
    int w = 0, h = 0;
    bool diagonal = true;

    template<class F>
    void around(std::uint32_t cell, F f) const
    {
        const int x = static_cast<int>(cell) % w, y = static_cast<int>(cell) / w;
        for (int d = 0; d < 8; d += diagonal ? 1 : 2)
        {
            const int nx = x + kDx[d], ny = y + kDy[d];
            if (nx < 0 || ny < 0 || nx >= w || ny >= h)
                continue;
            const std::uint32_t to = static_cast<std::uint32_t>(ny * w + nx);
            if (!cost[to] || ((d & 1) && (!cost[y * w + nx] || !cost[ny * w + x])))
                continue;
            f(to, (d & 1) ? kDiagonal : 1.0f);
        }
    }
};

// f32 per cell: what it costs to walk from the cell to the nearest goal; -1 = no way (or a wall, or farther than the limit)
struct DistanceKernel : Kernel
{
    Grid g;
    float limit;
    std::vector<double> goals;
    bool started = false;
    DataPtr in, out;
    Heap heap;
    std::size_t popped = 0;

    explicit DistanceKernel(const Spec& s) : limit(s.n[3] > 0 ? static_cast<float>(s.n[3]) : kFar), goals(s.list)
    {
        g.w = static_cast<int>(s.n[0]);
        g.h = static_cast<int>(s.n[1]);
        g.diagonal = s.n[2] != 0;
    }

    Step step(Ctx& c) override
    {
        float* dist;
        if (!started)
        {
            started = true;
            if (gridSize(c, g.w, g.h, 1) == Step::Failed)
                return Step::Failed;
            in = c.input();
            g.cost = in->p;
            const std::size_t cells = static_cast<std::size_t>(g.w) * static_cast<std::size_t>(g.h);
            out = Data::create(cells * 4, false);
            if (!out)
                return c.noMemory();
            out->width = g.w;
            out->height = g.h;
            dist = reinterpret_cast<float*>(out->p);
            std::fill_n(dist, cells, kFar);
            for (std::size_t i = 0; i + 1 < goals.size(); i += 2)
            {
                const double x = std::floor(goals[i]), y = std::floor(goals[i + 1]);
                if (x < 0 || y < 0 || x >= g.w || y >= g.h)
                    return c.fail(InvalidArgument, "a goal is outside the grid");
                const std::uint32_t cell = static_cast<std::uint32_t>(y * g.w + x);
                if (!g.cost[cell] || dist[cell] == 0)
                    continue;
                dist[cell] = 0;
                heap.push(0, cell);
            }
        }
        dist = reinterpret_cast<float*>(out->p);
        for (int k = 0; k < 4096 && !heap.v.empty(); k++)
        {
            const Node n = heap.pop();
            if (n.f > dist[n.cell])
                continue;
            popped++;
            // walking from a neighbour into this cell costs this cell's price
            const float price = g.cost[n.cell];
            g.around(n.cell, [&](std::uint32_t to, float length) {
                const float d = n.f + price * length;
                if (d < dist[to] && d <= limit)
                {
                    dist[to] = d;
                    heap.push(d, to);
                }
            });
        }
        const std::size_t cells = static_cast<std::size_t>(g.w) * static_cast<std::size_t>(g.h);
        if (!heap.v.empty())
        {
            c.progress(static_cast<double>(popped) / static_cast<double>(cells));
            return Step::More;
        }
        float most = 0;
        for (std::size_t i = 0; i < cells; i++)
            if (dist[i] == kFar)
                dist[i] = -1;
            else
                most = std::max(most, dist[i]);
        c.value(0, static_cast<double>(popped)); // cells that can reach a goal
        c.value(1, static_cast<double>(most));
        c.result(out);
        return Step::Done;
    }
};

// u8 per cell from a distance grid: the direction (0 to 7, times 45 degrees) to walk, 255 = stay
struct FlowKernel : Kernel
{
    int w, h;
    bool started = false;
    std::uint32_t grain = 1;
    DataPtr in, out;

    explicit FlowKernel(const Spec& s) : w(static_cast<int>(s.n[0])), h(static_cast<int>(s.n[1])) {}

    Step step(Ctx& c) override
    {
        if (started)
        {
            c.result(out);
            return Step::Done;
        }
        started = true;
        if (gridSize(c, w, h, 4) == Step::Failed)
            return Step::Failed;
        in = c.input();
        out = Data::create(static_cast<std::size_t>(w) * static_cast<std::size_t>(h), false);
        if (!out)
            return c.noMemory();
        out->width = w;
        out->height = h;
        grain = static_cast<std::uint32_t>(std::max(1, 16384 / w));
        return c.parallel(chunksOf(static_cast<std::size_t>(h), grain), 0, 1);
    }
    void run(Ctx&, std::uint32_t index) override
    {
        const float* d = reinterpret_cast<const float*>(in->p);
        const int y0 = static_cast<int>(index * grain), y1 = std::min(h, y0 + static_cast<int>(grain));
        auto at = [&](int x, int y) { return x < 0 || y < 0 || x >= w || y >= h ? -1.0f : d[static_cast<std::size_t>(y) * static_cast<std::size_t>(w) + static_cast<std::size_t>(x)]; };
        for (int y = y0; y < y1; y++)
            for (int x = 0; x < w; x++)
            {
                const float here = at(x, y);
                float best = here;
                int dir = 255;
                for (int k = 0; k < 8 && here >= 0; k++)
                {
                    const float v = at(x + kDx[k], y + kDy[k]);
                    if (v < 0 || v >= here || ((k & 1) && (at(x + kDx[k], y) < 0 || at(x, y + kDy[k]) < 0)))
                        continue;
                    // the steepest way down; straight before diagonal when equal
                    const float score = here - (here - v) / ((k & 1) ? kDiagonal : 1.0f);
                    if (score < best)
                    {
                        best = score;
                        dir = k;
                    }
                }
                out->p[static_cast<std::size_t>(y) * static_cast<std::size_t>(w) + static_cast<std::size_t>(x)] = static_cast<std::uint8_t>(dir);
            }
    }
};

// A*: s32 x, y of every cell from the start to the goal. No way = 0 points, and the job is still Done
struct PathKernel : Kernel
{
    Grid g;
    int x1, y1, x2, y2;
    bool started = false;
    std::uint32_t start = 0, goal = 0;
    DataPtr in, score; // f32 cost and u32 parent per cell
    Heap heap;
    float cheapest = 1;

    explicit PathKernel(const Spec& s) : x1(static_cast<int>(s.n[2])), y1(static_cast<int>(s.n[3])), x2(static_cast<int>(s.n[4])), y2(static_cast<int>(s.n[5]))
    {
        g.w = static_cast<int>(s.n[0]);
        g.h = static_cast<int>(s.n[1]);
        g.diagonal = s.n[6] != 0;
    }
    float guess(std::uint32_t cell) const
    {
        const int dx = std::abs(static_cast<int>(cell) % g.w - x2), dy = std::abs(static_cast<int>(cell) / g.w - y2);
        const int lo = std::min(dx, dy), hi = std::max(dx, dy);
        // a hair less than exact, so rounding can never make it too much
        return cheapest * 0.99999f * (g.diagonal ? static_cast<float>(hi - lo) + static_cast<float>(lo) * kDiagonal : static_cast<float>(lo + hi));
    }

    Step step(Ctx& c) override
    {
        if (!started)
        {
            started = true;
            if (gridSize(c, g.w, g.h, 1) == Step::Failed)
                return Step::Failed;
            if (x1 < 0 || y1 < 0 || x2 < 0 || y2 < 0 || x1 >= g.w || x2 >= g.w || y1 >= g.h || y2 >= g.h)
                return c.fail(InvalidArgument, "the start or the goal is outside the grid");
            in = c.input();
            g.cost = in->p;
            const std::size_t cells = static_cast<std::size_t>(g.w) * static_cast<std::size_t>(g.h);
            int low = 255;
            for (std::size_t i = 0; i < cells; i++)
                if (g.cost[i] && g.cost[i] < low)
                    low = g.cost[i];
            cheapest = static_cast<float>(low);
            start = static_cast<std::uint32_t>(y1 * g.w + x1);
            goal = static_cast<std::uint32_t>(y2 * g.w + x2);
            if (!g.cost[start] || !g.cost[goal])
                return finish(c, false);
            score = Data::create(cells * 8, false);
            if (!score)
                return c.noMemory();
            std::fill_n(reinterpret_cast<float*>(score->p), cells, kFar);
            reinterpret_cast<float*>(score->p)[start] = 0;
            parents()[start] = start;
            heap.push(guess(start), start);
        }
        float* cost = reinterpret_cast<float*>(score->p);
        for (int k = 0; k < 4096; k++)
        {
            if (heap.v.empty())
                return finish(c, false);
            const Node n = heap.pop();
            if (n.cell == goal)
                return finish(c, true);
            const float here = cost[n.cell];
            if (n.f > here + guess(n.cell) + here * 1e-6f)
                continue; // a better way was found after it was queued
            g.around(n.cell, [&](std::uint32_t to, float length) {
                const float d = here + g.cost[to] * length;
                if (d < cost[to])
                {
                    cost[to] = d;
                    parents()[to] = n.cell;
                    heap.push(d + guess(to), to);
                }
            });
        }
        return Step::More;
    }

    std::uint32_t* parents() const { return reinterpret_cast<std::uint32_t*>(score->p) + static_cast<std::size_t>(g.w) * static_cast<std::size_t>(g.h); }

    Step finish(Ctx& c, bool found)
    {
        std::vector<std::uint32_t> cells;
        if (found)
        {
            for (std::uint32_t k = goal; k != start; k = parents()[k])
                cells.push_back(k);
            cells.push_back(start);
        }
        DataPtr out = Data::create(cells.size() * 8, false);
        if (!out)
            return c.noMemory();
        for (std::size_t i = 0; i < cells.size(); i++)
        {
            const std::uint32_t k = cells[cells.size() - 1 - i];
            put(out->p + i * 8, static_cast<std::int32_t>(k) % g.w);
            put(out->p + i * 8 + 4, static_cast<std::int32_t>(k) / g.w);
        }
        c.value(0, static_cast<double>(cells.size()));
        c.value(1, found ? static_cast<double>(reinterpret_cast<float*>(score->p)[goal]) : -1);
        c.result(out);
        return Step::Done;
    }
};

// The exact distance of every cell to the nearest edge between inside (value >= threshold) and outside: f32, above 0
// outside, below 0 inside, measured between the centres of cells. Felzenszwalb and Huttenlocher's parabolas
struct SdfKernel : Kernel
{
    static constexpr int kStrip = 32;
    int w, h;
    double threshold;
    int phase = 0;
    DataPtr in, out, field; // field: distance squared to the nearest cell outside, then inside
    static constexpr float kBig = 1e12f;

    explicit SdfKernel(const Spec& s) : w(static_cast<int>(s.n[0])), h(static_cast<int>(s.n[1])), threshold(s.n[2]) {}

    Step step(Ctx& c) override
    {
        const std::size_t cells = static_cast<std::size_t>(w) * static_cast<std::size_t>(h);
        switch (phase++)
        {
        case 0:
        {
            if (gridSize(c, w, h, 1) == Step::Failed)
                return Step::Failed;
            in = c.input();
            const std::size_t n = static_cast<std::size_t>(w) * static_cast<std::size_t>(h);
            out = Data::create(n * 4, false);
            field = Data::create(n * 8, false);
            if (!out || !field)
                return c.noMemory();
            out->width = w;
            out->height = h;
            return c.parallel(chunksOf(static_cast<std::size_t>(w), kStrip), 0, 0.5f);
        }
        case 1: return c.parallel(chunksOf(static_cast<std::size_t>(h), kStrip), 0.5f, 1);
        default: break;
        }
        (void)cells;
        c.result(out);
        return Step::Done;
    }

    struct Scratch
    {
        std::vector<float> f, d, z;
        std::vector<int> v;
        explicit Scratch(int n) : f(static_cast<std::size_t>(n)), d(static_cast<std::size_t>(n)), z(static_cast<std::size_t>(n) + 1), v(static_cast<std::size_t>(n)) {}
    };

    // the lower envelope of the parabolas (x - i)^2 + f[i]
    static void transform(Scratch& s, int n)
    {
        int k = 0;
        s.v[0] = 0;
        s.z[0] = -kFar;
        s.z[1] = kFar;
        for (int q = 1; q < n; q++)
        {
            const std::size_t uq = static_cast<std::size_t>(q);
            float x;
            for (;;)
            {
                const int p = s.v[static_cast<std::size_t>(k)];
                x = static_cast<float>(((static_cast<double>(s.f[uq]) + static_cast<double>(q) * q) - (static_cast<double>(s.f[static_cast<std::size_t>(p)]) + static_cast<double>(p) * p)) / (2.0 * q - 2.0 * p));
                if (k > 0 && x <= s.z[static_cast<std::size_t>(k)])
                    k--;
                else
                    break;
            }
            k++;
            s.v[static_cast<std::size_t>(k)] = q;
            s.z[static_cast<std::size_t>(k)] = x;
            s.z[static_cast<std::size_t>(k) + 1] = kFar;
        }
        k = 0;
        for (int q = 0; q < n; q++)
        {
            while (s.z[static_cast<std::size_t>(k) + 1] < static_cast<float>(q))
                k++;
            const int p = s.v[static_cast<std::size_t>(k)];
            s.d[static_cast<std::size_t>(q)] = static_cast<float>(q - p) * static_cast<float>(q - p) + s.f[static_cast<std::size_t>(p)];
        }
    }

    void run(Ctx&, std::uint32_t index) override
    {
        const std::size_t W = static_cast<std::size_t>(w), cells = W * static_cast<std::size_t>(h);
        float* f = reinterpret_cast<float*>(field->p);
        const int from = static_cast<int>(index) * kStrip;
        if (phase == 1)
        {
            Scratch s(h);
            for (int x = from; x < std::min(w, from + kStrip); x++)
                for (std::size_t side = 0; side < 2; side++)
                {
                    for (std::size_t y = 0; y < static_cast<std::size_t>(h); y++)
                        s.f[y] = (in->p[y * W + static_cast<std::size_t>(x)] >= threshold) == (side == 1) ? 0.0f : kBig;
                    transform(s, h);
                    for (std::size_t y = 0; y < static_cast<std::size_t>(h); y++)
                        f[side * cells + y * W + static_cast<std::size_t>(x)] = s.d[y];
                }
            return;
        }
        Scratch s(w);
        float* to = reinterpret_cast<float*>(out->p);
        for (int y = from; y < std::min(h, from + kStrip); y++)
        {
            const std::size_t row = static_cast<std::size_t>(y) * W;
            for (std::size_t side = 0; side < 2; side++)
            {
                std::memcpy(s.f.data(), f + side * cells + row, W * 4);
                transform(s, w);
                for (std::size_t x = 0; x < W; x++)
                {
                    const float d = s.d[x] >= kBig * 0.5f ? 1e6f : std::sqrt(s.d[x]); // 1e6: there is no other side
                    to[row + x] = side ? to[row + x] + d : -d;
                }
            }
        }
    }
};

} // namespace

std::unique_ptr<Kernel> makeGrid(const Spec& s)
{
    switch (s.op)
    {
    case OpGridDistance: return std::make_unique<DistanceKernel>(s);
    case OpGridFlow: return std::make_unique<FlowKernel>(s);
    case OpGridPath: return std::make_unique<PathKernel>(s);
    case OpGridSdf: return std::make_unique<SdfKernel>(s);
    default: return nullptr;
    }
}

} // namespace gmjobs
