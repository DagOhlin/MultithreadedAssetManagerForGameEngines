#include "scenarioTest.hpp"
#include <random>

CullingTest::CullingTest()
{
    std::mt19937 rng(1234);
    std::uniform_int_distribution<size_t> pick(0, meshes.size() + textures.size() - 1);

    for (unsigned int i = 0; i < mapSize; i++)
    {
        size_t index = pick(rng);
        if (index < meshes.size())
            map.push_back({meshes[index], true});
        else
            map.push_back({textures[index - meshes.size()], false});
    }
}

bool CullingTest::UpdateTest(unsigned int frame)
{
    if (frame == 0)
    {
        std::cout << "================ Resource eviction test begin ================" << std::endl;
    }

    unsigned int windowSize = mapSize * windowPercent / 100;
    unsigned int start = (frame / framesPerStep) % mapSize;

    if (frame % framesPerStep == 0)
        std::cout << "Culling window at slot " << start << std::endl;

    for (unsigned int i = 0; i < windowSize; i++)
    {
        const MapSlot &slot = map[(start + i) % mapSize];

        if (slot.isMesh)
            resourceManager.LoadMesh(slot.guid);
        else
            resourceManager.LoadTexture(slot.guid);
    }

    if (frame >= mapSize * framesPerStep * laps)
    {
        std::cout << "================ Resource eviction test compleated ================" << std::endl;
    }

    return frame >= mapSize * framesPerStep * laps;
}