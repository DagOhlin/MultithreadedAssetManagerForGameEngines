#pragma once


#include <cstdint>
#include <string_view>
typedef uint64_t GEGUID;

#include <filesystem>

class GUIDGenerator
{
public:
    GUIDGenerator() = default;
    ~GUIDGenerator() = default;

    public:
        static GEGUID GetGUID(const std::filesystem::path& fileName);
};
