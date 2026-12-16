#pragma once


#include <cstdint>
#include <string_view>
typedef uint64_t GEGUID;
constexpr GEGUID INVALIDGUID = 0;


#include <filesystem>

class GUIDGenerator
{
public:
    GUIDGenerator() = default;
    ~GUIDGenerator() = default;

    public:
        static GEGUID GetGUID(const std::filesystem::path& fileName, const size_t size);
};
