#include "memoryPoolVisualizer.hpp"

void MemoryPoolVisualizer::InitializeMemoryLayout(ImVec2 pixelPosition, ImVec2 pixelSize, uint64_t memoryStart, uint64_t memorySize)
{
    this->layoutBaseBlock.position = pixelPosition;
    this->layoutBaseBlock.size = pixelSize;
    this->layoutBaseBlock.color = ImColor(20, 20, 20, 255); //grey ish

    this->actualMemoryStart = memoryStart;
    this->actualMemorySize = memorySize;
}

void MemoryPoolVisualizer::AddBlock(uint64_t start, uint64_t size, int type)
{
    float alphaPos = (start - this->actualMemoryStart) / this->actualMemorySize;
    float alphaSize = size / this->actualMemorySize;
    float xPixelPosition = this->layoutBaseBlock.position.x + (this->layoutBaseBlock.position.x + 
        this->layoutBaseBlock.size.x - this->layoutBaseBlock.position.x) * alphaPos;
    float xPixelSize = alphaSize * this->layoutBaseBlock.size.x;

    MemRectangle rectangle;
    rectangle.position.x = xPixelPosition;
    rectangle.position.y = this->layoutBaseBlock.position.y;
    rectangle.size.x = xPixelSize;
    rectangle.size.y = this->layoutBaseBlock.size.y;

    if(type == 0) //Texture
    {
        rectangle.color = ImColor(240, 10, 20, 255);
    }
    else if(type == 1) //Mesh
    {
        rectangle.color = ImColor(20, 240, 10, 255);
    }
    else
    {
        rectangle.color = ImColor(255, 255, 255, 255);
    }

    
    this->memoryLayoutRectangles.push_back(rectangle);
}

void MemoryPoolVisualizer::PushRectangles()
{
    //Add base rectangle for memory layout view
    ImVec2 maxPos;
    maxPos.x = this->layoutBaseBlock.position.x + this->layoutBaseBlock.size.x;
    maxPos.y = this->layoutBaseBlock.position.y + this->layoutBaseBlock.size.y;
    ImGui::GetWindowDrawList()->AddRectFilled(this->layoutBaseBlock.position, maxPos, this->layoutBaseBlock.color);

    //Add rectangles for memory blocks inside memory layout view
    for (int i = 0; i < this->memoryLayoutRectangles.size(); i++)
    {
        maxPos.x = this->memoryLayoutRectangles[i].position.x + this->memoryLayoutRectangles[i].size.x;
        maxPos.y = this->memoryLayoutRectangles[i].position.y + this->memoryLayoutRectangles[i].size.y;
        ImGui::GetWindowDrawList()->AddRectFilled(this->memoryLayoutRectangles[i].position, maxPos,
             this->memoryLayoutRectangles[i].color);
    }
    
}
