#include "memoryPoolVisualizer.hpp"

void MemoryPoolVisualizer::AddBlock(int start, int size, BlockType type)
{
}

void MemoryPoolVisualizer::AddBaseContent()
{
}


void MemoryPoolVisualizer::PushUsageSample(float usedBytes)
{
    usageHistory[historyOffset] = usedBytes;
    historyOffset = (historyOffset + 1) % HISTORYSIZE; // wrap around
}

void MemoryPoolVisualizer::DrawUsageHistogram(float capacityBytes)
{
    // values_offset let ImGui know where"oldest value" is + draws oldest to newest, left to right
    ImGui::PlotHistogram("##usage", usageHistory, HISTORYSIZE, historyOffset, "Pool usage (last 10 frames)", 0.0f, capacityBytes, ImVec2(0, 80));
}