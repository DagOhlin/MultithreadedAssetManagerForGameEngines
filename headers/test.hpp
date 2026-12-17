#pragma once

#include <vector>

#include "common.hpp"
#include "resourceManager.hpp"

class Test
{
public:
    Test() = default;
    ~Test() = default;

    virtual void Initialize(ID3D11Device *borrowedDevice) {};
    virtual bool UpdateTest(unsigned int frame) { return true; };
    virtual void Shutdown() {};

protected:
    std::vector<GEGUID> meshes = {1508608331571731836, 13818003764664554658, 4706993707345041345, 6333907837073342634};

    std::vector<GEGUID> textures = {
        3102071697734736315, 8905652361465203635, 16737321093888234713, 18120164029973315892, 4666608170183272051,
        14294750221806821987, 15911658686308147507, 3491568270567715028, 2539752131781512585, 962124607959776247,
        11215322672202796301};

    ResourceManager testResourceManager;
};