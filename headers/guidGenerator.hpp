#pragma once

typedef uint32_t GEGUID;

#include <filesystem>

class GUIDGenerator
{
public:
    GUIDGenerator() = default;
    ~GUIDGenerator() = default;

    // temporary, rewrite to what makes sense
    static GEGUID GetGUID(std::filesystem::path){};
};
