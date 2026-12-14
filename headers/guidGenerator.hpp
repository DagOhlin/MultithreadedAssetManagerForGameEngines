#pragma once


#include <cstdint>
#include <string_view>
typedef uint64_t GEGUID;

#include <filesystem>
constexpr AssetGuid INVALID_GUID = 0;

class GUIDGenerator
{
public:
    GUIDGenerator() = default;
    ~GUIDGenerator() = default;

    public:
        static GEGUID GetGUID(const std::filesystem::path& fileName);
};
