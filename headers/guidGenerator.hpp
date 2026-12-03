#pragma once
typedef uint32_t GUID;

#include <filesystem>

class GUIDGenerator
{
public:
    GUIDGenerator() = default;
    ~GUIDGenerator() = default;

    // temporary, rewrite to what makes sense
    static GUID GetGUID(std::filesystem::path){};
};
