#include "guidGenerator.hpp"
#include <atomic>
#include <chrono>
#include <random>

namespace {

// 64-bit
uint64_t HashString(std::string_view s)
{
    uint64_t h = 14695981039346656037ull;
    for (char c : s) {
        h ^= static_cast<uint8_t>(c);
        h *= 1099511628211ull;
    }
    return h;
}

// Mixing & randomizing 
uint64_t Mix(uint64_t x)
{
    x += 0x9E3779B97F4A7C15ull;
    x = (x ^ (x >> 30)) * 0xBF58476D1CE4E5B9ull;
    x = (x ^ (x >> 27)) * 0x94D049BB133111EBull;
    return x ^ (x >> 31);
}

std::atomic<uint64_t> g_counter{0};
}

GEGUID GUIDGenerator::GetGUID(const std::filesystem::path& fileName, const size_t size)
{
    const uint64_t pathHash = HashString(fileName.lexically_normal().generic_string());

    const GEGUID guid = Mix(pathHash ^ Mix(static_cast<uint64_t>(size)));
    return guid == INVALIDGUID ? 1 : guid;
}
