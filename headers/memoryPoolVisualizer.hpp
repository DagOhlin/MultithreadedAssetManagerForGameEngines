#pragma once

#include <vector>
#include "imgui.h"
#include "imgui_impl_sdl3.h"
#include "imgui_impl_dx11.h"

enum BlockType
{
    TEXTURE,
    MESH
};

struct MemRectangle
{
    ImVec2 position = {};
    ImVec2 size = {1, 1};
    ImVec2 color = {255, 0}; //only r and b
};

class MemoryPoolVisualizer
{
public:
    MemoryPoolVisualizer() = default;
    ~MemoryPoolVisualizer() = default;

    void AddBlock(int start, int size, BlockType type);
    void AddBaseContent();

    // Call once per frame with the pool's current usage
    void PushUsageSample(float usedBytes);
    void DrawUsageHistogram(float capacityBytes);

    std::vector<MemRectangle> memoryLayoutRectangles;

private:
    static constexpr int HISTORYSIZE = 10;

    MemRectangle layoutBaseBlock;
    float usageHistory[HISTORYSIZE] = {};
    int   historyOffset = 0; // index that the NEXT sample will be written to (= oldest sample)
};
