// GMJobs: the compact form of a JSON document, and how to read it. docs/JSON_FORMAT.md describes the bytes.
#pragma once

#include <cstddef>
#include <cstdint>
#include <string>

namespace gmjobs
{

enum JsonType { JNull = 0, JFalse = 1, JTrue = 2, JNumber = 3, JString = 4, JArray = 5, JObject = 6 };

struct JsonHead // 16 bytes
{
    char magic[4]; // "GMJ1"
    std::uint32_t nodes;
    std::uint32_t strings; // offset of the first string from the start of the block
    std::uint32_t stringBytes;
};

// Nodes are in the order of the text: the first value inside an array or object is the next node
struct JsonNode // 16 bytes
{
    std::uint32_t typeKey; // JsonType in the low 3 bits, above them the offset of its name among the strings (0 = none)
    std::uint32_t hash;    // of its name
    struct Pair
    {
        std::uint32_t at, length; // string: offset among the strings, bytes. Array, object: how many values, the node after the last one
    };
    union
    {
        double number;
        Pair s;
    };
};
static_assert(sizeof(JsonHead) == 16 && sizeof(JsonNode) == 16, "the layout is documented");

std::uint32_t jsonHash(const char* p, std::size_t n);

struct JsonView
{
    const std::uint8_t* p = nullptr;
    std::size_t size = 0;

    static bool valid(const std::uint8_t* p, std::size_t size);
    const JsonHead& head() const { return *reinterpret_cast<const JsonHead*>(p); }
    std::int64_t count() const { return head().nodes; }
    bool has(std::int64_t node) const { return node >= 0 && node < count(); }
    const JsonNode& node(std::int64_t i) const { return reinterpret_cast<const JsonNode*>(p + sizeof(JsonHead))[i]; }
    int type(std::int64_t i) const { return static_cast<int>(node(i).typeKey & 7); }
    const char* text(std::uint32_t at) const { return reinterpret_cast<const char*>(p + head().strings + at); }
    const char* name(std::int64_t i) const { return text(node(i).typeKey >> 3); }
    bool holds(std::int64_t i) const { return type(i) >= JArray; }
    std::int64_t after(std::int64_t i) const { return holds(i) ? node(i).s.length : i + 1; }
    std::int64_t child(std::int64_t i, std::int64_t index) const;     // -1 = none
    std::int64_t member(std::int64_t i, const char* key, std::size_t n) const;
    std::int64_t find(std::int64_t from, const std::string& path) const; // "player.items[2].name"
};

} // namespace gmjobs
