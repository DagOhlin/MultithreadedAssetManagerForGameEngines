#pragma once

#include "allocator.hpp"
#include "common.hpp"
#include <random>
#include <algorithm>
#include <cstdint>
#include <filesystem>

enum class AllocatorType
{
    Default,
    Stack,
    Pool,
    Buddy
};

class Game
{
public:
    Game() = default;
    ~Game() = default;

    void Run();

private:

   
};
