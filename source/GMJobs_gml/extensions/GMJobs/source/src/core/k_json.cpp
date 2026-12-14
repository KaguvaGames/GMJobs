// GMJobs: jobs_json_parse. Reads RFC 8259 JSON in steps of 64 KB into one block (json.h), without making any GML struct.
#include "json.h"
#include "kernels.h"

#include <algorithm>

namespace gmjobs
{

std::uint32_t jsonHash(const char* p, std::size_t n)
{
    std::uint32_t h = 2166136261u;
    for (std::size_t i = 0; i < n; i++)
        h = (h ^ static_cast<std::uint8_t>(p[i])) * 16777619u;
    return h;
}

bool JsonView::valid(const std::uint8_t* p, std::size_t size)
{
    if (size < sizeof(JsonHead) + sizeof(JsonNode) || std::memcmp(p, "GMJ1", 4) != 0)
        return false;
    const auto* h = reinterpret_cast<const JsonHead*>(p);
    return h->nodes > 0 && h->strings == sizeof(JsonHead) + static_cast<std::uint64_t>(h->nodes) * sizeof(JsonNode) &&
           static_cast<std::uint64_t>(h->strings) + h->stringBytes <= size && h->stringBytes > 0 && p[h->strings + h->stringBytes - 1] == 0;
}

std::int64_t JsonView::child(std::int64_t i, std::int64_t index) const
{
    if (!holds(i) || index < 0 || index >= node(i).s.at)
        return -1;
    if (node(i).s.length == static_cast<std::uint64_t>(i) + 1 + node(i).s.at)
        return i + 1 + index; // nothing nested inside: no need to walk
    std::int64_t k = i + 1;
    while (index--)
        k = after(k);
    return k;
}

std::int64_t JsonView::member(std::int64_t i, const char* key, std::size_t n) const
{
    if (type(i) != JObject)
        return -1;
    const std::uint32_t h = jsonHash(key, n);
    std::int64_t found = -1;
    for (std::int64_t k = i + 1, end = node(i).s.length; k < end; k = after(k))
        if (node(k).hash == h && std::strncmp(name(k), key, n) == 0 && name(k)[n] == 0)
            found = k; // of two equal names the last one counts
    return found;
}

std::int64_t JsonView::find(std::int64_t i, const std::string& path) const
{
    for (std::size_t at = 0; at < path.size() && i >= 0;)
    {
        if (path[at] == '[')
        {
            const std::size_t end = path.find(']', at);
            if (end == std::string::npos || end == at + 1)
                return -1;
            std::int64_t index = 0;
            for (std::size_t k = at + 1; k < end; k++)
            {
                if (path[k] < '0' || path[k] > '9' || index > 0xFFFFFFFF)
                    return -1;
                index = index * 10 + (path[k] - '0');
            }
            i = child(i, index);
            at = end + 1;
            continue;
        }
        if (path[at] == '.' && at > 0)
            at++;
        const std::size_t end = std::min(path.find_first_of(".[", at), path.size());
        i = member(i, path.data() + at, end - at);
        at = end;
    }
    return i;
}

namespace
{

// Memory that grows without exceptions
template<class T>
struct Store
{
    T* p = nullptr;
    std::size_t n = 0, room = 0;
    Store() = default;
    Store(const Store&) = delete;
    Store& operator=(const Store&) = delete;
    ~Store() { std::free(p); }
    bool need(std::size_t more)
    {
        if (n + more <= room)
            return true;
        const std::size_t want = std::max(n + more, room + room / 2 + 1024);
        void* q = std::realloc(static_cast<void*>(p), want * sizeof(T));
        if (!q)
            return false;
        p = static_cast<T*>(q);
        room = want;
        return true;
    }
};

struct JsonKernel : Kernel
{
    static constexpr std::size_t kStep = 64 * 1024, kDepth = 512;
    enum Want { Value, FirstValue, FirstKey, Key, CommaOrEnd, End };
    const char *p = nullptr, *begin = nullptr, *end = nullptr;
    bool started = false;
    Want want = Value;
    Store<JsonNode> nodes;
    Store<char> strings;
    std::vector<std::uint32_t> open; // arrays and objects around the current place
    std::uint32_t keyAt = 0, keyHash = 0;
    std::vector<std::uint32_t> names = std::vector<std::uint32_t>(4096, 0); // recent names by hash, so equal ones are stored once

    explicit JsonKernel(const Spec&) {}

    Step wrong(Ctx& c, const char* what)
    {
        std::size_t line = 1, column = 1;
        for (const char* q = begin; q < p && q < end; q++)
        {
            column++;
            if (*q == '\n')
            {
                line++;
                column = 1;
            }
        }
        return c.fail(BadData, std::string("JSON: ") + what + " at line " + std::to_string(line) + ", column " + std::to_string(column));
    }

    Step step(Ctx& c) override
    {
        if (!started)
        {
            started = true;
            const DataPtr in = c.input();
            begin = p = reinterpret_cast<const char*>(in->p);
            end = p + in->size;
            if (in->size >= 3 && std::memcmp(p, "\xEF\xBB\xBF", 3) == 0)
                p += 3;
            while (end > p && end[-1] == 0)
                end--; // a buffer_string ends with a zero
            if (!nodes.need(in->size / 16 + 16) || !strings.need(in->size / 4 + 64))
                return c.noMemory();
            strings.p[strings.n++] = 0; // offset 0 = ""
        }
        const char* stop = p + std::min<std::size_t>(kStep, static_cast<std::size_t>(end - p));
        while (p < stop)
        {
            const char ch = *p;
            if (ch == ' ' || ch == '\n' || ch == '\r' || ch == '\t')
            {
                p++;
                continue;
            }
            const char* bad = nullptr;
            switch (want)
            {
            case Value:
            case FirstValue:
                if (ch == ']' && want == FirstValue)
                    close();
                else
                    bad = value(ch);
                break;
            case FirstKey:
            case Key:
                if (ch == '}' && want == FirstKey)
                    close();
                else if (ch != '"')
                    bad = "expected a name in quotes";
                else
                    bad = key();
                break;
            case CommaOrEnd:
            {
                const bool object = (nodes.p[open.back()].typeKey & 7) == JObject;
                if (ch == ',')
                {
                    p++;
                    want = object ? Key : Value;
                }
                else if (ch == (object ? '}' : ']'))
                    close();
                else
                    bad = object ? "expected ',' or '}'" : "expected ',' or ']'";
                break;
            }
            case End: bad = "something after the end"; break;
            }
            if (bad)
                return bad[0] == '!' ? c.noMemory() : wrong(c, bad);
        }
        if (p < end)
        {
            c.progress(static_cast<double>(p - begin) / static_cast<double>(end - begin));
            return Step::More;
        }
        if (want != End)
            return wrong(c, nodes.n ? "the text ends too early" : "there is no value");
        return write(c);
    }

    Step write(Ctx& c)
    {
        const std::size_t a = nodes.n * sizeof(JsonNode);
        if (sizeof(JsonHead) + static_cast<std::uint64_t>(a) + strings.n > 0x7FFFFFFF)
            return c.fail(BadData, "JSON: the document is too large");
        DataPtr out = Data::create(sizeof(JsonHead) + a + strings.n, false);
        if (!out)
            return c.noMemory();
        JsonHead h;
        std::memcpy(h.magic, "GMJ1", 4);
        h.nodes = static_cast<std::uint32_t>(nodes.n);
        h.strings = static_cast<std::uint32_t>(sizeof(JsonHead) + a);
        h.stringBytes = static_cast<std::uint32_t>(strings.n);
        std::memcpy(out->p, &h, sizeof h);
        std::memcpy(out->p + sizeof h, nodes.p, a);
        std::memcpy(out->p + h.strings, strings.p, strings.n);
        c.value(0, static_cast<double>(nodes.n));
        c.result(out);
        return Step::Done;
    }

    void close()
    {
        nodes.p[open.back()].s.length = static_cast<std::uint32_t>(nodes.n);
        open.pop_back();
        p++;
        want = open.empty() ? End : CommaOrEnd;
    }

    JsonNode* add(int type)
    {
        if (!nodes.need(1))
            return nullptr;
        JsonNode& n = nodes.p[nodes.n++];
        n.typeKey = static_cast<std::uint32_t>(type) | keyAt << 3;
        n.hash = keyHash;
        n.number = 0;
        keyAt = keyHash = 0;
        if (!open.empty())
            nodes.p[open.back()].s.at++;
        return &n;
    }

    bool word(const char* w, std::size_t n)
    {
        if (static_cast<std::size_t>(end - p) < n || std::memcmp(p, w, n) != 0)
            return false;
        p += n;
        return true;
    }

    const char* value(char ch)
    {
        static const char* kMemory = "!";
        JsonNode* n = nullptr;
        want = open.empty() ? End : CommaOrEnd;
        if (ch == '{' || ch == '[')
        {
            if (open.size() >= kDepth)
                return "nested deeper than 512";
            n = add(ch == '{' ? JObject : JArray);
            if (!n)
                return kMemory;
            n->s.at = n->s.length = 0;
            open.push_back(static_cast<std::uint32_t>(nodes.n - 1));
            p++;
            want = ch == '{' ? FirstKey : FirstValue;
            return nullptr;
        }
        if (ch == '"')
        {
            std::uint32_t at, length;
            if (const char* bad = string(at, length))
                return bad;
            n = add(JString);
            if (!n)
                return kMemory;
            n->s.at = at;
            n->s.length = length;
            return nullptr;
        }
        if (ch == '-' || (ch >= '0' && ch <= '9'))
        {
            double v;
            if (const char* bad = number(v))
                return bad;
            n = add(JNumber);
            if (n)
                n->number = v;
            return n ? nullptr : kMemory;
        }
        if (word("true", 4))
            return add(JTrue) ? nullptr : kMemory;
        if (word("false", 5))
            return add(JFalse) ? nullptr : kMemory;
        if (word("null", 4))
            return add(JNull) ? nullptr : kMemory;
        return "expected a value";
    }

    const char* number(double& v)
    {
        const char* q = p;
        const bool minus = *q == '-';
        if (minus)
            q++;
        auto digit = [&] { return q < end && *q >= '0' && *q <= '9'; };
        if (!digit())
            return "bad number";
        std::uint64_t m = 0;
        int digits = 0, exponent = 0;
        bool exact = true;
        if (*q == '0')
        {
            q++;
            if (digit())
                return "a number can't start with 0";
        }
        auto eat = [&](bool fraction) {
            for (; digit(); q++)
            {
                if (m || *q != '0')
                    digits++;
                if (digits <= 18)
                {
                    m = m * 10 + static_cast<std::uint64_t>(*q - '0');
                    exponent -= fraction ? 1 : 0;
                }
                else
                    exact = false;
            }
        };
        eat(false);
        if (q < end && *q == '.')
        {
            q++;
            if (!digit())
                return "a digit has to follow the decimal point";
            eat(true);
        }
        if (q < end && (*q == 'e' || *q == 'E'))
        {
            q++;
            const bool neg = q < end && *q == '-';
            if (q < end && (*q == '-' || *q == '+'))
                q++;
            if (!digit())
                return "a digit has to follow the exponent";
            int e = 0;
            for (; digit(); q++)
                if (e < 100000)
                    e = e * 10 + (*q - '0');
            exponent += neg ? -e : e;
        }
        static const double ten[] = {1e0, 1e1, 1e2, 1e3, 1e4, 1e5, 1e6, 1e7, 1e8, 1e9, 1e10, 1e11, 1e12, 1e13, 1e14, 1e15, 1e16, 1e17, 1e18, 1e19, 1e20, 1e21, 1e22};
        if (exact && m <= (std::uint64_t(1) << 53) && exponent >= -22 && exponent <= 22)
        {
            v = static_cast<double>(m); // both are exact, so one operation rounds correctly
            v = exponent < 0 ? v / ten[-exponent] : v * ten[exponent];
            v = minus ? -v : v;
        }
        else
        {
            char small[64];
            const std::size_t n = static_cast<std::size_t>(q - p);
            if (n < sizeof small)
            {
                std::memcpy(small, p, n);
                small[n] = 0;
                v = std::strtod(small, nullptr);
            }
            else
                v = std::strtod(std::string(p, n).c_str(), nullptr);
        }
        p = q;
        return nullptr;
    }

    static int hex4(const char* q)
    {
        int v = 0;
        for (int i = 0; i < 4; i++)
        {
            const char c = q[i];
            const int d = c >= '0' && c <= '9' ? c - '0' : c >= 'a' && c <= 'f' ? c - 'a' + 10 : c >= 'A' && c <= 'F' ? c - 'A' + 10 : -1;
            if (d < 0)
                return -1;
            v = v * 16 + d;
        }
        return v;
    }

    void utf8(std::uint32_t u)
    {
        char* s = strings.p;
        std::size_t& n = strings.n;
        if (u < 0x80)
            s[n++] = static_cast<char>(u);
        else if (u < 0x800)
        {
            s[n++] = static_cast<char>(0xC0 | u >> 6);
            s[n++] = static_cast<char>(0x80 | (u & 63));
        }
        else if (u < 0x10000)
        {
            s[n++] = static_cast<char>(0xE0 | u >> 12);
            s[n++] = static_cast<char>(0x80 | (u >> 6 & 63));
            s[n++] = static_cast<char>(0x80 | (u & 63));
        }
        else
        {
            s[n++] = static_cast<char>(0xF0 | u >> 18);
            s[n++] = static_cast<char>(0x80 | (u >> 12 & 63));
            s[n++] = static_cast<char>(0x80 | (u >> 6 & 63));
            s[n++] = static_cast<char>(0x80 | (u & 63));
        }
    }

    const char* string(std::uint32_t& at, std::uint32_t& length)
    {
        p++;
        const char* q = p;
        while (q < end && *q != '"' && *q != '\\' && static_cast<std::uint8_t>(*q) >= 0x20)
            q++;
        at = static_cast<std::uint32_t>(strings.n);
        for (;;)
        {
            const std::size_t n = static_cast<std::size_t>(q - p);
            if (strings.n > 0x1FFFFFFF - n)
                return "more than 512 MB of text";
            if (!strings.need(n + 8))
                return "!";
            std::memcpy(strings.p + strings.n, p, n);
            strings.n += n;
            p = q;
            if (p >= end)
                return "a string has no end";
            if (*p == '"')
                break;
            if (*p != '\\')
                return "a control character inside a string";
            if (end - p < 2)
                return "a string has no end";
            const char e = p[1];
            static const char from[] = "\"\\/bfnrt", to[] = "\"\\/\b\f\n\r\t";
            if (e == 'u')
            {
                int u = end - p >= 6 ? hex4(p + 2) : -1;
                if (u < 0)
                    return "bad \\u in a string";
                p += 6;
                std::uint32_t code = static_cast<std::uint32_t>(u);
                if (u >= 0xD800 && u < 0xDC00 && end - p >= 6 && p[0] == '\\' && p[1] == 'u')
                {
                    const int low = hex4(p + 2);
                    if (low >= 0xDC00 && low < 0xE000)
                    {
                        code = 0x10000u + ((static_cast<std::uint32_t>(u) - 0xD800u) << 10) + (static_cast<std::uint32_t>(low) - 0xDC00u);
                        p += 6;
                    }
                }
                // half a pair, or a zero that would end a GML string: the replacement character
                utf8(code == 0 || (code >= 0xD800 && code < 0xE000) ? 0xFFFDu : code);
            }
            else if (const char* f = e ? std::strchr(from, e) : nullptr)
            {
                strings.p[strings.n++] = to[f - from];
                p += 2;
            }
            else
                return "bad escape in a string";
            q = p;
            while (q < end && *q != '"' && *q != '\\' && static_cast<std::uint8_t>(*q) >= 0x20)
                q++;
        }
        p++;
        length = static_cast<std::uint32_t>(strings.n) - at;
        strings.p[strings.n++] = 0;
        return nullptr;
    }

    const char* key()
    {
        std::uint32_t at, length;
        if (const char* bad = string(at, length))
            return bad;
        keyHash = jsonHash(strings.p + at, length);
        std::uint32_t& seen = names[keyHash & 4095];
        if (seen && std::strcmp(strings.p + seen, strings.p + at) == 0)
        {
            strings.n = at;
            at = seen;
        }
        else
            seen = at;
        keyAt = at;
        while (p < end && (*p == ' ' || *p == '\n' || *p == '\r' || *p == '\t'))
            p++;
        if (p >= end || *p != ':')
            return "expected ':'";
        p++;
        want = Value;
        return nullptr;
    }
};

} // namespace

std::unique_ptr<Kernel> makeJson(const Spec& s) { return s.op == OpJson ? std::make_unique<JsonKernel>(s) : nullptr; }

} // namespace gmjobs
