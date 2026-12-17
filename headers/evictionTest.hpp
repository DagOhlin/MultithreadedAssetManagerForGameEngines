#pragma once

#include "test.hpp"

class EvictionTest : public Test
{
public:
    EvictionTest() = default;
    ~EvictionTest() = default;

    virtual void Initialize(ID3D11Device *borrowedDevice) override;
    virtual bool UpdateTest(unsigned int frame) override;
    virtual void Shutdown() override;

    bool Test1(unsigned int frame);
    bool Test2(unsigned int frame);

    int meshIterator = 0;
    int texIterator = 0;

    int testIterator = 0;

    std::vector<GEGUID> loadedMeshes;
    std::vector<GEGUID> loadedTextures;
};