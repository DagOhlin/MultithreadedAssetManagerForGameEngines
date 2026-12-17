#pragma once

#include <vector>

#include "common.hpp"
#include "resourceManager.hpp"

class Test
{
public:
    Test() = default;
    ~Test() = default;

    virtual bool UpdateTest(unsigned int frame) { return true; };

private:
    std::vector<GEGUID> meshes = {1508608331571731836, 13818003764664554658, 4706993707345041345, 6333907837073342634};
};