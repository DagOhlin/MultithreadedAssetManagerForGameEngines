#include "memoryPoolVisualizer.hpp"

void MemoryPoolVisualizer::InitializeMemoryLayout(ImVec2 pixelPosition, ImVec2 pixelSize, uint64_t memoryStart, uint64_t memorySize, uint64_t memoryBlockSize)
{
    this->layoutBaseBlock.position = pixelPosition;
    this->layoutBaseBlock.size = pixelSize;
    this->layoutBaseBlock.color = ImColor(80, 80, 100, 255); //grey ish
    this->memoryBlockSize = memoryBlockSize;

    this->actualMemoryStart = memoryStart;
    this->actualMemorySize = memorySize;
}

void MemoryPoolVisualizer::AddBlock(uint64_t start, uint64_t size, int type)
{
    float alphaPos = (double)(start - this->actualMemoryStart) / (double)this->actualMemorySize;
    float alphaSize = (double)size / (double)this->actualMemorySize;

    // std::cout << "Actual memory start: " << this->actualMemoryStart << std::endl;
    // std::cout << "allocation start: " << start << std::endl;
    // std::cout << "---------------------------------------------------------------------" << std::endl;


    //Sizes and positions are percentages of the whole rectangle
    MemRectangle rectangle;
    rectangle.rawMemoryPosition = start;
    rectangle.position.x = alphaPos;
    rectangle.position.y = 1;
    rectangle.size.x = alphaSize;
    rectangle.size.y = 1;

    if(type == 0) //Texture
    {
        rectangle.color = ImColor(255, 0, 0, 255);

        this->textureColourScaler -= 0.2f;
        if(this->textureColourScaler < 0.4f) this->meshColourScaler = 1.0f;
    }
    else if(type == 1) //Vertices
    {
        rectangle.color = ImColor(0, 255, 0, 255);

        this->meshColourScaler -= 0.2f;
        if(this->meshColourScaler < 0.4f) this->meshColourScaler = 1.0f;
    }
    else if(type == 2) //Indices
    {
        rectangle.color = ImColor(0, 0, 255, 255);

        this->meshColourScaler -= 0.2f;
        if(this->meshColourScaler < 0.4f) this->meshColourScaler = 1.0f;
    }
    else
    {
        rectangle.color = ImColor(255, 255, 255, 255);
    }

    MemRectangle internalFragBlock;
    internalFragBlock.color = ImColor(10, 10, 10, 255);
    internalFragBlock.position = ImVec2(alphaPos + alphaSize, 1);
    internalFragBlock.rawMemoryPosition = start;

    float alphaFragSize = ((double)this->memoryBlockSize - (double)size) / (double)this->actualMemorySize;
    internalFragBlock.size = ImVec2(alphaFragSize, 1);
    
    this->memoryLayoutRectangles.push_back(rectangle);
    this->memoryLayoutRectangles.push_back(internalFragBlock);
}

void MemoryPoolVisualizer::RemoveBlock(uint64_t start)
{
    for (int i = 0; i < this->memoryLayoutRectangles.size(); i++)
    {
        if(start == this->memoryLayoutRectangles[i].rawMemoryPosition)
        {
            this->memoryLayoutRectangles.erase(this->memoryLayoutRectangles.begin() + i);
        }
    }
    
}

void MemoryPoolVisualizer::BuildMemoryLayoutWidget()
{
    ImVec2 origin = ImGui::GetCursorScreenPos();
    ImVec2 avail  = ImGui::GetContentRegionAvail();

    //Add base rectangle for memory layout view
    ImVec2 minPos;
    minPos.x = this->layoutBaseBlock.position.x + origin.x;
    minPos.y = this->layoutBaseBlock.position.y + origin.y;

    ImVec2 maxPos;
    maxPos.x = minPos.x + this->layoutBaseBlock.size.x;
    maxPos.y = minPos.y + this->layoutBaseBlock.size.y;

    ImGui::GetWindowDrawList()->AddRectFilled(minPos, maxPos, this->layoutBaseBlock.color);

    //Add rectangles for memory blocks inside memory layout view
    for (int i = 0; i < this->memoryLayoutRectangles.size(); i++)
    {
        minPos.x = origin.x + this->layoutBaseBlock.position.x
         + this->memoryLayoutRectangles[i].position.x * this->layoutBaseBlock.size.x;

        minPos.y = origin.y + this->layoutBaseBlock.position.y;

        maxPos.x = minPos.x + this->memoryLayoutRectangles[i].size.x * this->layoutBaseBlock.size.x;
        maxPos.y = minPos.y + this->memoryLayoutRectangles[i].position.y * this->layoutBaseBlock.size.y;

        ImGui::GetWindowDrawList()->AddRectFilled(minPos, maxPos, this->memoryLayoutRectangles[i].color);
    }
    
    float deltaTime = 1 / ImGui::GetIO().Framerate;
}


void MemoryPoolVisualizer::PushUsageSample(float usedBytes)
{
    usageHistory[historyOffset] = usedBytes;
    historyOffset = (historyOffset + 1) % HISTORYSIZE; // wrap around
}

void MemoryPoolVisualizer::DrawUsageHistogram(float capacityBytes)
{
    // values_offset let ImGui know where"oldest value" is + draws oldest to newest, left to right
    ImGui::PlotHistogram("##usage", usageHistory, HISTORYSIZE, historyOffset, "Pool usage (last 10 seconds)", 0.0f, capacityBytes, ImVec2(0, 80));
}