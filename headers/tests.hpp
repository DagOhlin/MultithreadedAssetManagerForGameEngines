#pragma once

#include "common.hpp"
#include <string>
#include "resourceManager.hpp"

class Tests
{
public:
    Tests() = default;
    ~Tests() = default;

    void UpdateTests();
    void TestResourceEviction();

private:
    int frame = 0;

    std::vector<GEGUID> meshes = {1508608331571731836, 13818003764664554658, 4706993707345041345, 6333907837073342634};
};
