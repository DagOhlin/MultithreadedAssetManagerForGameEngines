#pragma once
typedef uint32_t GE_GUID;
typedef uint32_t GEGUID;

#include <filesystem>

class GUIDGenerator
{
public:
    GUIDGenerator() = default;
    ~GUIDGenerator() = default;

    // temporary, rewrite to what makes sense
    static GE_GUID GetGUID(std::filesystem::path){};
    static GEGUID GetGUID(std::filesystem::path){};
};
