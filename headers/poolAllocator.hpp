#pragma once

#include "allocator.hpp"
#include <unordered_map>

class PoolAllocator : public Allocator
{
public:
    PoolAllocator() = default;
    ~PoolAllocator() = default;

    virtual void Initialize(unsigned int size) override;                      // Initializes allocator
    virtual void Initialize(unsigned int chunkSize, unsigned int chunkCount); // Initializes the pool allocator
    virtual void *Allocate(unsigned int size) override;                       // Allocates memory
    virtual void Free(void *pointer) override;                                // Frees memory
    virtual void Clear() override;                                            // Frees all associated data

    // These are only used for visualizing the memory layout
    uint64_t GetMemorySize();
    uint64_t GetMemoryStartAsInt();
    uint64_t GetAllocatedMemorySize();

private:
    void SetupLinkedList();

    virtual void *Allocate(); // Returns a chunk of memory

    struct FreeChunk
    {
        FreeChunk *next;
    };

    char *memory = nullptr;
    FreeChunk *nextFreeChunk = nullptr;

    unsigned int chunkSize = 0;
    unsigned int chunkCount = 0;

    const static unsigned int defaultChunkSize = 64;

    int usedspace = 0;

    bool trackMemory = true;
    std::unordered_map<void *, uint64_t> memorySize;

#ifdef MULTITHREAD_SUPPORT
    std::mutex poolAllocatorLock;
#endif
};