#pragma once
#include <cstdint>
#include <string_view>
#include <filesystem>

typedef uint64_t GuID;
constexpr AssetGuid INVALID_GUID = 0;

class GUIDGenerator
{
public:
    GUIDGenerator() = default;
    ~GUIDGenerator() = default;

    public:
        static GuID GetGUID(const std::filesystem::path& fileName);
};
