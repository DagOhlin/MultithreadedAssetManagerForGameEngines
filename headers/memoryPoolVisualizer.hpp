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

    std::vector<MemRectangle> memoryLayoutRectangles;

private:
    MemRectangle layoutBaseBlock;
};
