#pragma once

#include <iostream>
#include <vector>
#include "imgui.h"
#include "imgui_impl_sdl3.h"
#include "imgui_impl_dx11.h"

struct MemRectangle
{
    uint64_t rawMemoryPosition = 0;
    ImVec2 position = {};
    ImVec2 size = {1, 1};
    ImColor color = {255, 0, 0, 255};
};

class MemoryPoolVisualizer
{
public:
    MemoryPoolVisualizer() = default;
    ~MemoryPoolVisualizer() = default;

    void InitializeMemoryLayout(ImVec2 pixelPosition, ImVec2 pixelSize, uint64_t memoryStart, uint64_t memorySize, uint64_t memoryBlockSize);
    void AddBlock(uint64_t start, uint64_t size, int type);
    void RemoveBlock(uint64_t start);
    void BuildMemoryLayoutWidget();

    // Call once per frame with the pool's current usage
    void PushUsageSample(float usedBytes);
    void DrawUsageHistogram(float capacityBytes);

    std::vector<MemRectangle> memoryLayoutRectangles;

private:
    static constexpr int HISTORYSIZE = 10;

    MemRectangle layoutBaseBlock;
    float usageHistory[HISTORYSIZE] = {0,0,0,0,0,0,0,0,0,0};
    int   historyOffset = 0; // index that the NEXT sample will be written to (= oldest sample)
    uint64_t actualMemoryStart = 0;
    uint64_t actualMemorySize = 0;
    uint64_t memoryBlockSize = 0;
    MemRectangle layoutBaseBlock;

    float textureColourScaler = 1.0f;
    float meshColourScaler = 1.0f;
};
