#pragma once

#include <vector>
#include "test.hpp"

class ScenarioTest : public Test
{
public:
    ScenarioTest();
    ~ScenarioTest() = default;


    virtual void Initialize(ID3D11Device *borrowedDevice) override;
    virtual bool UpdateTest(unsigned int frame) override;
    virtual void Shutdown() override;

private:
    struct MapSlot
    {
        GEGUID guid;
        bool isMesh;
    };

    std::vector<MapSlot> map;

    const unsigned int mapSize = 60;       // slots 
    const unsigned int windowPercent = 30; // amount of map viasble 
    const unsigned int framesPerStep = 10; // frames before window moves
    const unsigned int laps = 2;           // map laps
};