// GMJobs: jobs_math, a tiny language compiled to operations on blocks of 256 numbers.
#include "kernels.h"

#include <algorithm>
#include <cctype>
#include <map>
#include <type_traits>

namespace gmjobs
{

namespace
{

enum MathOp : std::uint8_t
{
    Mov, Add, Sub, Mul, Div, Mod, IntDiv, Neg, Not, And, Or, Eq, Ne, Lt, Le, Select, Min, Max, Clamp, Lerp, Abs, Floor, Ceil, Round, Frac, Sign, Sqrt, Sqr,
    Pow, Exp, Ln, Log2, Log10, Sin, Cos, Tan, Asin, Acos, Atan, Atan2, DSin, DCos, Dist, Dir, Random
};

struct Func
{
    const char* name;
    MathOp op;
    int args;
};
const Func kFuncs[] = {
    {"min", Min, 2}, {"max", Max, 2}, {"clamp", Clamp, 3}, {"lerp", Lerp, 3}, {"abs", Abs, 1}, {"floor", Floor, 1}, {"ceil", Ceil, 1}, {"round", Round, 1},
    {"frac", Frac, 1}, {"sign", Sign, 1}, {"sqrt", Sqrt, 1}, {"sqr", Sqr, 1}, {"power", Pow, 2}, {"exp", Exp, 1}, {"ln", Ln, 1}, {"log2", Log2, 1},
    {"log10", Log10, 1}, {"sin", Sin, 1}, {"cos", Cos, 1}, {"tan", Tan, 1}, {"arcsin", Asin, 1}, {"arccos", Acos, 1}, {"arctan", Atan, 1},
    {"arctan2", Atan2, 2}, {"dsin", DSin, 1}, {"dcos", DCos, 1}, {"point_distance", Dist, 4}, {"point_direction", Dir, 4}, {"random", Random, 2},
};

struct Field
{
    std::string name;
    int type = 0, offset = 0, reg = -1, source = 0;
};

struct Ins
{
    MathOp op;
    std::uint16_t d, a, b, c;
};

struct Program
{
    std::vector<Field> in, out;
    std::vector<int> strides; // of each source
    int outStride = 0;
    std::vector<Ins> code;
    std::vector<std::pair<int, double>> constants;
    int registers = 0, indexReg = -1, countReg = -1;
    bool sameLayout = false;
};

constexpr double kPi = 3.14159265358979323846;

struct Deeper
{
    int& depth;
    explicit Deeper(int& d) : depth(++d) {}
    ~Deeper() { depth--; }
};

struct Compiler
{
    Program& p;
    const std::vector<double>& params;
    std::string error;
    std::string text;
    std::size_t at = 0;
    std::map<std::string, int> vars; // register of each name
    std::vector<int> freeTemps;
    std::vector<bool> isTemp;
    int depth = 0;

    Compiler(Program& program, const std::vector<double>& list) : p(program), params(list) {}

    bool bad(const std::string& m)
    {
        if (error.empty())
            error = m + " (at character " + std::to_string(at + 1) + " of \"" + (text.size() > 60 ? text.substr(0, 60) + "..." : text) + "\")";
        return false;
    }

    static int typeOf(const std::string& s)
    {
        static const std::pair<const char*, int> names[] = {{"u8", U8}, {"s8", S8}, {"u16", U16}, {"s16", S16}, {"u32", U32}, {"s32", S32}, {"f32", F32}, {"f64", F64}};
        for (auto& n : names)
            if (s == n.first)
                return n.second;
        return 0;
    }

    static bool digit(char c) { return c >= '0' && c <= '9'; }
    static bool letter(char c) { return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || c == '_'; }
    static bool blank(char c) { return c == ' ' || c == '\t' || c == '\n' || c == '\r'; }

    std::string word()
    {
        std::string w;
        while (at < text.size() && (letter(text[at]) || digit(text[at])))
            w += text[at++];
        return w;
    }

    // "x:f32 y:f32, hp:u8"
    bool layout(const std::string& s, int source, std::vector<Field>& fields, int& stride)
    {
        text = s;
        at = 0;
        stride = 0;
        for (;;)
        {
            while (at < s.size() && (blank(s[at]) || s[at] == ','))
                at++;
            if (at >= s.size())
                break;
            Field f;
            f.name = word();
            if (f.name.empty() || digit(f.name[0]))
                return bad("a layout is a list of name:type, e.g. \"x:f32 y:f32\"");
            if (at >= s.size() || s[at] != ':')
                return bad("expected ':' and a type after '" + f.name + "'");
            at++;
            const std::string t = word();
            f.type = typeOf(t);
            if (!f.type)
                return bad("unknown type '" + t + "' (u8 s8 u16 s16 u32 s32 f32 f64)");
            if (f.name == "_")
                f.name = "_" + std::to_string(source) + "_" + std::to_string(stride); // unnamed: copied, never used
            f.offset = stride;
            f.source = source;
            stride += typeSize(f.type);
            if (stride > 4096)
                return bad("a record can have at most 4096 bytes");
            for (auto& g : fields)
                if (g.name == f.name)
                    return bad("'" + f.name + "' is there twice");
            if (reserved(f.name))
                return bad("'" + f.name + "' is a reserved name");
            fields.push_back(f);
        }
        return stride > 0 || bad("the layout is empty");
    }

    static bool isParameter(const std::string& n) { return n.size() >= 2 && n.size() < 6 && n[0] == 'p' && std::all_of(n.begin() + 1, n.end(), digit); }

    static bool reserved(const std::string& n)
    {
        for (const char* w : {"i", "n", "pi", "mod", "div", "and", "or", "not", "true", "false"})
            if (n == w)
                return true;
        for (auto& f : kFuncs)
            if (n == f.name)
                return true;
        return isParameter(n);
    }

    int temp()
    {
        int r;
        if (!freeTemps.empty())
        {
            r = freeTemps.back();
            freeTemps.pop_back();
        }
        else
            r = p.registers++;
        if (static_cast<int>(isTemp.size()) <= r)
            isTemp.resize(static_cast<std::size_t>(r) + 1);
        isTemp[static_cast<std::size_t>(r)] = true;
        return r;
    }
    void release(int r)
    {
        if (r >= 0 && r < static_cast<int>(isTemp.size()) && isTemp[static_cast<std::size_t>(r)])
            freeTemps.push_back(r);
    }
    int constant(double v)
    {
        for (auto& c : p.constants)
            if (std::memcmp(&c.second, &v, 8) == 0)
                return c.first;
        p.constants.emplace_back(p.registers, v);
        return p.registers++;
    }
    // Every operation works element by element, so the result may take the register of an operand
    int emit(MathOp op, int args, int a, int b = 0, int c = 0)
    {
        release(a);
        if (args > 1 && b != a)
            release(b);
        if (args > 2 && c != a && c != b)
            release(c);
        const int d = temp();
        p.code.push_back({op, static_cast<std::uint16_t>(d), static_cast<std::uint16_t>(a), static_cast<std::uint16_t>(b), static_cast<std::uint16_t>(c)});
        return d;
    }

    char peek()
    {
        while (at < text.size())
        {
            if (blank(text[at]))
                at++;
            else if (text.compare(at, 2, "//") == 0)
                while (at < text.size() && text[at] != '\n')
                    at++;
            else
                return text[at];
        }
        return '\0';
    }
    bool take(const char* s)
    {
        peek();
        const std::size_t n = std::strlen(s);
        if (text.compare(at, n, s) != 0)
            return false;
        if (letter(s[0]) && at + n < text.size() && (letter(text[at + n]) || digit(text[at + n])))
            return false;
        at += n;
        return true;
    }

    int number()
    {
        const std::size_t start = at;
        if (text[at] == '$' || text.compare(at, 2, "0x") == 0)
        {
            at += text[at] == '$' ? 1 : 2;
            double v = 0;
            const std::size_t first = at;
            for (; at < text.size() && std::isxdigit(static_cast<unsigned char>(text[at])); at++)
            {
                const int ch = std::tolower(static_cast<unsigned char>(text[at]));
                v = v * 16 + (ch >= 'a' ? ch - 'a' + 10 : ch - '0');
            }
            if (at == first)
                bad("bad hexadecimal number");
            return constant(v);
        }
        while (at < text.size() && (digit(text[at]) || text[at] == '.'))
            at++;
        if (at < text.size() && (text[at] == 'e' || text[at] == 'E'))
        {
            std::size_t e = at + 1;
            if (e < text.size() && (text[e] == '+' || text[e] == '-'))
                e++;
            if (e < text.size() && digit(text[e]))
                for (at = e; at < text.size() && digit(text[at]);)
                    at++;
        }
        return constant(std::strtod(text.substr(start, at - start).c_str(), nullptr));
    }

    int call(const std::string& name)
    {
        for (auto& f : kFuncs)
        {
            if (name != f.name)
                continue;
            const std::string want = name + " takes " + std::to_string(f.args) + (f.args == 1 ? " value" : " values");
            int args[4] = {0, 0, 0, 0};
            for (int i = 0; i < f.args; i++)
            {
                if (i && !take(","))
                {
                    bad(want);
                    return 0;
                }
                args[i] = expression();
            }
            if (!take(")"))
            {
                bad(want);
                return 0;
            }
            if (f.args == 4) // x1, y1, x2, y2: the differences first
            {
                const int dx = emit(Sub, 2, args[2], args[0]);
                const int dy = emit(Sub, 2, args[3], args[1]);
                return emit(f.op, 2, dx, dy);
            }
            return emit(f.op, f.args, args[0], args[1], args[2]);
        }
        bad("no function '" + name + "'");
        return 0;
    }

    int primary()
    {
        Deeper d(depth);
        const char c = peek();
        if (depth > 200)
        {
            bad("too many nested parts");
            return 0;
        }
        if (!error.empty())
            return 0;
        if (c == '(')
        {
            at++;
            const int r = expression();
            if (!take(")"))
                bad("expected ')'");
            return r;
        }
        if (c == '-' || c == '+')
        {
            at++;
            const int r = primary();
            return c == '+' ? r : emit(Neg, 1, r);
        }
        if (take("!") || take("not"))
            return emit(Not, 1, primary());
        if (digit(c) || c == '.' || c == '$')
            return number();
        if (!letter(c))
        {
            bad(c ? std::string("unexpected '") + c + "'" : "the expression ends too early");
            return 0;
        }
        const std::size_t start = at;
        const std::string name = word();
        if (peek() == '(')
        {
            at++;
            return call(name);
        }
        if (name == "pi")
            return constant(kPi);
        if (name == "true" || name == "false")
            return constant(name == "true" ? 1 : 0);
        if (name == "i" || name == "n")
        {
            int& r = name == "i" ? p.indexReg : p.countReg;
            if (r < 0)
                r = p.registers++;
            return r;
        }
        const auto v = vars.find(name);
        if (v != vars.end())
            return v->second;
        if (isParameter(name))
        {
            const std::size_t k = static_cast<std::size_t>(std::atoi(name.c_str() + 1));
            if (k < params.size())
                return constant(params[k]);
            at = start;
            bad("'" + name + "' needs " + std::to_string(k + 1) + " parameters, there are " + std::to_string(params.size()));
            return 0;
        }
        at = start;
        bad("unknown name '" + name + "'");
        return 0;
    }

    int product()
    {
        int a = primary();
        while (error.empty())
        {
            MathOp op;
            if (take("*"))
                op = Mul;
            else if (take("/"))
                op = Div;
            else if (take("%") || take("mod"))
                op = Mod;
            else if (take("div"))
                op = IntDiv;
            else
                break;
            const int b = primary();
            a = emit(op, 2, a, b);
        }
        return a;
    }
    int sum()
    {
        int a = product();
        while (error.empty())
        {
            MathOp op;
            if (take("+"))
                op = Add;
            else if (take("-"))
                op = Sub;
            else
                break;
            const int b = product();
            a = emit(op, 2, a, b);
        }
        return a;
    }
    int compare()
    {
        int a = sum();
        while (error.empty())
        {
            MathOp op;
            bool swap = false;
            if (take("<="))
                op = Le;
            else if (take(">="))
                op = Le, swap = true;
            else if (take("<"))
                op = Lt;
            else if (take(">"))
                op = Lt, swap = true;
            else if (take("=="))
                op = Eq;
            else if (take("!="))
                op = Ne;
            else
                break;
            const int b = sum();
            a = swap ? emit(op, 2, b, a) : emit(op, 2, a, b);
        }
        return a;
    }
    int both()
    {
        int a = compare();
        while (error.empty() && (take("&&") || take("and")))
        {
            const int b = compare();
            a = emit(And, 2, a, b);
        }
        return a;
    }
    int either()
    {
        int a = both();
        while (error.empty() && (take("||") || take("or")))
        {
            const int b = both();
            a = emit(Or, 2, a, b);
        }
        return a;
    }
    int expression()
    {
        Deeper d(depth);
        const int a = either();
        if (peek() == '^')
            bad("'^' is not a power here: write power(a, b)");
        if (!error.empty() || !take("?"))
            return a;
        const int b = expression();
        if (!take(":"))
        {
            bad("expected ':' after '?'");
            return a;
        }
        const int c = expression();
        return emit(Select, 3, a, b, c);
    }

    // name = expression, name += expression, or only an expression for the first output
    bool statement()
    {
        const std::size_t start = at;
        std::string name = word();
        peek();
        MathOp with = Mov;
        bool assign = false;
        if (!name.empty() && at < text.size())
        {
            const char a = text[at], b = at + 1 < text.size() ? text[at + 1] : '\0';
            if (a == '=' && b != '=')
            {
                assign = true;
                at++;
            }
            else if (b == '=' && (a == '+' || a == '-' || a == '*' || a == '/'))
            {
                with = a == '+' ? Add : a == '-' ? Sub : a == '*' ? Mul : Div;
                assign = true;
                at += 2;
            }
        }
        if (!assign)
        {
            at = start;
            name = p.out[0].name;
        }
        else if (digit(name[0]) || reserved(name))
        {
            at = start;
            return bad("'" + name + "' can't be assigned");
        }
        int r = expression();
        if (!error.empty())
            return false;
        auto v = vars.find(name);
        if (with != Mov)
        {
            if (v == vars.end())
                return bad("'" + name + "' has no value yet");
            r = emit(with, 2, v->second, r);
        }
        if (v == vars.end())
            v = vars.emplace(name, p.registers++).first;
        p.code.push_back({Mov, static_cast<std::uint16_t>(v->second), static_cast<std::uint16_t>(r), 0, 0});
        release(r);
        if (peek() != ';' && peek() != '\0')
            return bad(std::string("expected ';' before '") + peek() + "'");
        return true;
    }

    // s1: the layouts of the sources ("x:f32 | y:f32"), s2: the program, s3: the layout of the result ("" = of the first source)
    bool compile(const Spec& s, std::size_t sources)
    {
        std::vector<std::string> parts;
        for (std::size_t from = 0;;)
        {
            const std::size_t bar = s.s1.find('|', from);
            parts.push_back(s.s1.substr(from, bar == std::string::npos ? bar : bar - from));
            if (bar == std::string::npos)
                break;
            from = bar + 1;
        }
        text = s.s1;
        if (parts.size() != sources)
            return bad("there are " + std::to_string(sources) + " sources but " + std::to_string(parts.size()) + " layouts (put '|' between them)");
        for (std::size_t i = 0; i < parts.size(); i++)
        {
            int stride = 0;
            if (!layout(parts[i], static_cast<int>(i), p.in, stride))
                return false;
            p.strides.push_back(stride);
        }
        for (auto& f : p.in)
            vars[f.name] = f.reg = p.registers++;
        if (s.s3.empty())
        {
            p.sameLayout = true;
            p.outStride = p.strides[0];
            for (auto& f : p.in)
                if (f.source == 0)
                    p.out.push_back(f);
        }
        else if (!layout(s.s3, 0, p.out, p.outStride))
            return false;

        text = s.s2;
        at = 0;
        int statements = 0;
        for (;; statements++)
        {
            while (peek() == ';')
                at++;
            if (peek() == '\0')
                break;
            if (!statement())
                return false;
        }
        if (!statements && p.sameLayout)
            return bad("the program is empty");
        for (auto& f : p.out)
        {
            const auto v = vars.find(f.name);
            if (v == vars.end())
                return bad("the output '" + f.name + "' never gets a value");
            f.reg = v->second;
        }
        return p.registers <= 4000 || bad("the program is too long");
    }
};

double gmRound(double v)
{
    // like GML's round: halves go to the even number
    const double f = std::floor(v), d = v - f;
    return d < 0.5 ? f : d > 0.5 ? f + 1 : std::fmod(f, 2) == 0 ? f : f + 1;
}

// GameMaker degrees: counter-clockwise with y down, 0 to 360
double direction(double dx, double dy)
{
    const double g = std::atan2(-dy, dx) * (180 / kPi);
    return g < 0 ? g + 360 : g == 0 ? 0 : g; // never -0
}

// 0 to 1 from the element's index and a seed: the same on every platform
double hashed(std::uint64_t index, double seed)
{
    std::uint64_t z = (index + 1) * 0x9E3779B97F4A7C15ull + static_cast<std::uint64_t>(static_cast<std::int64_t>(toWhole<std::int32_t>(seed))) * 0xD1B54A32D192ED03ull;
    z = (z ^ (z >> 30)) * 0xBF58476D1CE4E5B9ull;
    z = (z ^ (z >> 27)) * 0x94D049BB133111EBull;
    z ^= z >> 31;
    return static_cast<double>(z >> 11) * (1.0 / 9007199254740992.0);
}

constexpr std::size_t kLane = 256;

template<class T>
void loadLane(double* to, const std::uint8_t* p, std::size_t stride, std::size_t m)
{
    for (std::size_t k = 0; k < m; k++, p += stride)
        to[k] = static_cast<double>(get<T>(p));
}
template<class T>
void storeLane(const double* from, std::uint8_t* p, std::size_t stride, std::size_t m)
{
    for (std::size_t k = 0; k < m; k++, p += stride)
        if constexpr (std::is_floating_point_v<T>)
            put(p, static_cast<T>(from[k]));
        else
            put(p, toWhole<T>(from[k]));
}

void loadLane(int type, double* to, const std::uint8_t* p, std::size_t stride, std::size_t m)
{
    switch (type)
    {
    case U8: return loadLane<std::uint8_t>(to, p, stride, m);
    case S8: return loadLane<std::int8_t>(to, p, stride, m);
    case U16: return loadLane<std::uint16_t>(to, p, stride, m);
    case S16: return loadLane<std::int16_t>(to, p, stride, m);
    case U32: return loadLane<std::uint32_t>(to, p, stride, m);
    case S32: return loadLane<std::int32_t>(to, p, stride, m);
    case F32: return loadLane<float>(to, p, stride, m);
    default: return loadLane<double>(to, p, stride, m);
    }
}
void storeLane(int type, const double* from, std::uint8_t* p, std::size_t stride, std::size_t m)
{
    switch (type)
    {
    case U8: return storeLane<std::uint8_t>(from, p, stride, m);
    case S8: return storeLane<std::int8_t>(from, p, stride, m);
    case U16: return storeLane<std::uint16_t>(from, p, stride, m);
    case S16: return storeLane<std::int16_t>(from, p, stride, m);
    case U32: return storeLane<std::uint32_t>(from, p, stride, m);
    case S32: return storeLane<std::int32_t>(from, p, stride, m);
    case F32: return storeLane<float>(from, p, stride, m);
    default: return storeLane<double>(from, p, stride, m);
    }
}

void execute(const Ins& q, double* r, std::size_t first, std::size_t m)
{
    double* d = r + q.d * kLane;
    const double *a = r + q.a * kLane, *b = r + q.b * kLane, *c = r + q.c * kLane;
    auto each = [&](auto f) {
        for (std::size_t k = 0; k < m; k++)
            d[k] = f(k);
    };
    switch (q.op)
    {
    case Mov: return each([=](std::size_t k) { return a[k]; });
    case Add: return each([=](std::size_t k) { return a[k] + b[k]; });
    case Sub: return each([=](std::size_t k) { return a[k] - b[k]; });
    case Mul: return each([=](std::size_t k) { return a[k] * b[k]; });
    case Div: return each([=](std::size_t k) { return a[k] / b[k]; });
    case Mod: return each([=](std::size_t k) { return b[k] == 0 ? 0 : std::fmod(a[k], b[k]); });
    case IntDiv: return each([=](std::size_t k) { return b[k] == 0 ? 0 : std::trunc(a[k] / b[k]); });
    case Neg: return each([=](std::size_t k) { return -a[k]; });
    case Not: return each([=](std::size_t k) { return a[k] > 0.5 ? 0.0 : 1.0; });
    case And: return each([=](std::size_t k) { return a[k] > 0.5 && b[k] > 0.5 ? 1.0 : 0.0; });
    case Or: return each([=](std::size_t k) { return a[k] > 0.5 || b[k] > 0.5 ? 1.0 : 0.0; });
    case Eq: return each([=](std::size_t k) { return a[k] == b[k] ? 1.0 : 0.0; });
    case Ne: return each([=](std::size_t k) { return a[k] != b[k] ? 1.0 : 0.0; });
    case Lt: return each([=](std::size_t k) { return a[k] < b[k] ? 1.0 : 0.0; });
    case Le: return each([=](std::size_t k) { return a[k] <= b[k] ? 1.0 : 0.0; });
    case Select: return each([=](std::size_t k) { return a[k] > 0.5 ? b[k] : c[k]; });
    case Min: return each([=](std::size_t k) { return b[k] < a[k] ? b[k] : a[k]; });
    case Max: return each([=](std::size_t k) { return b[k] > a[k] ? b[k] : a[k]; });
    case Clamp: return each([=](std::size_t k) { return a[k] < b[k] ? b[k] : a[k] > c[k] ? c[k] : a[k]; });
    case Lerp: return each([=](std::size_t k) { return a[k] + (b[k] - a[k]) * c[k]; });
    case Abs: return each([=](std::size_t k) { return std::fabs(a[k]); });
    case Floor: return each([=](std::size_t k) { return std::floor(a[k]); });
    case Ceil: return each([=](std::size_t k) { return std::ceil(a[k]); });
    case Round: return each([=](std::size_t k) { return gmRound(a[k]); });
    case Frac: return each([=](std::size_t k) { return a[k] - std::trunc(a[k]); });
    case Sign: return each([=](std::size_t k) { return a[k] > 0 ? 1.0 : a[k] < 0 ? -1.0 : 0.0; });
    case Sqrt: return each([=](std::size_t k) { return std::sqrt(a[k]); });
    case Sqr: return each([=](std::size_t k) { return a[k] * a[k]; });
    case Pow: return each([=](std::size_t k) { return std::pow(a[k], b[k]); });
    case Exp: return each([=](std::size_t k) { return std::exp(a[k]); });
    case Ln: return each([=](std::size_t k) { return std::log(a[k]); });
    case Log2: return each([=](std::size_t k) { return std::log2(a[k]); });
    case Log10: return each([=](std::size_t k) { return std::log10(a[k]); });
    case Sin: return each([=](std::size_t k) { return std::sin(a[k]); });
    case Cos: return each([=](std::size_t k) { return std::cos(a[k]); });
    case Tan: return each([=](std::size_t k) { return std::tan(a[k]); });
    case Asin: return each([=](std::size_t k) { return std::asin(a[k]); });
    case Acos: return each([=](std::size_t k) { return std::acos(a[k]); });
    case Atan: return each([=](std::size_t k) { return std::atan(a[k]); });
    case Atan2: return each([=](std::size_t k) { return std::atan2(a[k], b[k]); });
    case DSin: return each([=](std::size_t k) { return std::sin(a[k] * (kPi / 180)); });
    case DCos: return each([=](std::size_t k) { return std::cos(a[k] * (kPi / 180)); });
    case Dist: return each([=](std::size_t k) { return std::sqrt(a[k] * a[k] + b[k] * b[k]); });
    case Dir: return each([=](std::size_t k) { return direction(a[k], b[k]); });
    case Random: return each([=](std::size_t k) { return a[k] * hashed(first + k, b[k]); });
    }
}

struct MathKernel : Kernel
{
    static constexpr std::size_t kGrain = 4096;
    Spec spec;
    Program program;
    std::size_t n = 0;
    bool started = false;
    std::vector<DataPtr> src;
    DataPtr out;

    explicit MathKernel(const Spec& s) : spec(s) {}

    Step step(Ctx& c) override
    {
        if (started)
        {
            c.result(out);
            return Step::Done;
        }
        started = true;
        Compiler k(program, spec.list);
        if (!k.compile(spec, c.in().size()))
            return c.fail(InvalidArgument, "math: " + k.error);
        src = c.in();
        n = std::numeric_limits<std::size_t>::max();
        for (std::size_t i = 0; i < src.size(); i++)
            n = std::min(n, src[i]->size / static_cast<std::size_t>(program.strides[i]));
        out = Data::create(n * static_cast<std::size_t>(program.outStride), false);
        if (!out)
            return c.noMemory();
        if (program.outStride == program.strides[0])
        {
            out->width = src[0]->width;
            out->height = src[0]->height;
        }
        c.value(0, static_cast<double>(n));
        return c.parallel(chunksOf(n, kGrain), 0, 1);
    }

    void run(Ctx& c, std::uint32_t index) override
    {
        const std::size_t i0 = index * kGrain, i1 = std::min(n, i0 + kGrain);
        const std::unique_ptr<void, void (*)(void*)> mem(std::malloc(static_cast<std::size_t>(program.registers) * kLane * sizeof(double)), std::free);
        if (!mem)
        {
            c.noMemory();
            return;
        }
        double* r = static_cast<double*>(mem.get());
        for (auto& k : program.constants)
            std::fill_n(r + static_cast<std::size_t>(k.first) * kLane, kLane, k.second);
        if (program.countReg >= 0)
            std::fill_n(r + static_cast<std::size_t>(program.countReg) * kLane, kLane, static_cast<double>(n));
        for (std::size_t i = i0; i < i1; i += kLane)
            block(r, i, std::min(kLane, i1 - i));
    }

    void block(double* r, std::size_t i, std::size_t m) const
    {
        for (auto& f : program.in)
        {
            const std::size_t s = static_cast<std::size_t>(f.source), st = static_cast<std::size_t>(program.strides[s]);
            loadLane(f.type, r + static_cast<std::size_t>(f.reg) * kLane, src[s]->p + i * st + f.offset, st, m);
        }
        if (program.indexReg >= 0)
            for (std::size_t k = 0; k < m; k++)
                r[static_cast<std::size_t>(program.indexReg) * kLane + k] = static_cast<double>(i + k);
        for (const Ins& q : program.code)
            execute(q, r, i, m);
        const std::size_t st = static_cast<std::size_t>(program.outStride);
        for (auto& f : program.out)
            storeLane(f.type, r + static_cast<std::size_t>(f.reg) * kLane, out->p + i * st + f.offset, st, m);
    }
};

} // namespace

bool checkMath(const Spec& s, std::size_t sources, std::string& error)
{
    Program p;
    Compiler c(p, s.list);
    if (c.compile(s, sources))
        return true;
    error = c.error;
    return false;
}

std::unique_ptr<Kernel> makeMath(const Spec& s);
std::unique_ptr<Kernel> makeMath(const Spec& s) { return std::make_unique<MathKernel>(s); }

} // namespace gmjobs
