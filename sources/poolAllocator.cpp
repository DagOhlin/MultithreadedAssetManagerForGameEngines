#include "poolAllocator.hpp"

#include <cassert>
#include <string>

void PoolAllocator::Initialize(unsigned int size)
{
    this->Clear();

#ifdef MULTITHREAD_SUPPORT
    this->poolAllocatorLock.lock();
#endif

    // Make sure the size variable is valid
    assert(size % PoolAllocator::defaultChunkSize == 0);

    // Use default chunk size
    const unsigned int chunkCount = size / PoolAllocator::defaultChunkSize;
    this->chunkSize = PoolAllocator::defaultChunkSize;
    this->chunkCount = chunkCount;

    this->memory = new char[this->chunkCount * this->chunkSize];

    this->SetupLinkedList();

#ifdef MULTITHREAD_SUPPORT
    this->poolAllocatorLock.unlock();
#endif
}

void PoolAllocator::Initialize(unsigned int chunkSize, unsigned int chunkCount)
{
    this->Clear();

#ifdef MULTITHREAD_SUPPORT
    this->poolAllocatorLock.lock();
#endif

    if (chunkSize < sizeof(FreeChunk))
    {
        std::cerr << "ERROR: chunkSize must be larger than " << std::to_string(sizeof(FreeChunk)) << " bytes" << std::endl;
#ifdef MULTITHREAD_SUPPORT
        this->poolAllocatorLock.unlock();
#endif
        return;
    }

    this->chunkSize = chunkSize;
    this->chunkCount = chunkCount;

    this->memory = new char[this->chunkCount * this->chunkSize];

    this->SetupLinkedList();

#ifdef MULTITHREAD_SUPPORT
    this->poolAllocatorLock.unlock();
#endif
}

void *PoolAllocator::Allocate(unsigned int size)
{
#ifdef MULTITHREAD_SUPPORT
    this->poolAllocatorLock.lock();
#endif

    if (size > this->chunkSize)
    {
        std::cerr << "ERROR: Attempting to allocate larger than pool size" << std::endl;
#ifdef MULTITHREAD_SUPPORT
        this->poolAllocatorLock.unlock();
#endif
        return nullptr;
    }

#ifdef MULTITHREAD_SUPPORT
    this->poolAllocatorLock.unlock();
#endif

    void *returnValue = this->Allocate();
    if (trackMemory)
    {
#ifdef MULTITHREAD_SUPPORT
        this->poolAllocatorLock.lock();
#endif
        this->memorySize[returnValue] = size;
#ifdef MULTITHREAD_SUPPORT
        this->poolAllocatorLock.unlock();
#endif
    }

    return returnValue;
}

void *PoolAllocator::Allocate()
{
#ifdef MULTITHREAD_SUPPORT
    this->poolAllocatorLock.lock();
#endif

    if (this->memory == nullptr)
    {
        std::cerr << "ERROR: Allocating in uninitialized pool" << std::endl;
#ifdef MULTITHREAD_SUPPORT
        this->poolAllocatorLock.unlock();
#endif
        return nullptr;
    }

    if (this->nextFreeChunk == nullptr)
    {
        std::cout << "Pool Allocator is full" << std::endl;
#ifdef MULTITHREAD_SUPPORT
        this->poolAllocatorLock.unlock();
#endif
        return nullptr;
    }

    FreeChunk *temp = this->nextFreeChunk;
    this->nextFreeChunk = this->nextFreeChunk->next;

#ifdef MULTITHREAD_SUPPORT
    this->poolAllocatorLock.unlock();
#endif

    // std::cout << "Chunk count: " << std::to_string(this->chunkCount) << std::endl;
    // std::cout << "Chunk address: " << std::to_string((size_t)temp) << std::endl;
    // std::cout << "Next chunk address: " << std::to_string((size_t)nextFreeChunk) << std::endl;

    return temp;
}

void PoolAllocator::Free(void *pointer)
{
#ifdef MULTITHREAD_SUPPORT
    this->poolAllocatorLock.lock();
#endif

    if (this->memory == nullptr)
    {
        std::cerr << "ERROR: Freeing in uninitialized pool" << std::endl;
#ifdef MULTITHREAD_SUPPORT
        this->poolAllocatorLock.unlock();
#endif
        return;
    }

    if (pointer == nullptr)
    {
        std::cerr << "ERROR: Trying to free nullptr" << std::endl;
#ifdef MULTITHREAD_SUPPORT
        this->poolAllocatorLock.unlock();
#endif
        return;
    }

    // This might change the order of allocations
    // but it doesn't matter as long as we only ever return one block
    if (trackMemory)
    {
        this->memorySize[pointer] = 0;
    }

    FreeChunk *freed = (FreeChunk *)pointer;
    freed->next = this->nextFreeChunk;
    this->nextFreeChunk = freed;

#ifdef MULTITHREAD_SUPPORT
    this->poolAllocatorLock.unlock();
#endif
}

void PoolAllocator::Clear()
{
#ifdef MULTITHREAD_SUPPORT
    this->poolAllocatorLock.lock();
#endif

    if (this->memory != nullptr)
    {
        delete[] this->memory;
    }

    this->memory = nullptr;
    this->nextFreeChunk = nullptr;

    this->chunkSize = 0;
    this->chunkCount = 0;
    this->usedspace = 0;

    if (trackMemory)
    {
        this->memorySize.clear();
    }

#ifdef MULTITHREAD_SUPPORT
    this->poolAllocatorLock.unlock();
#endif
}

//------ONLY-USED-FOR-POOL-VISUALIZATION------
uint64_t PoolAllocator::GetMemorySize()
{
    return (uint64_t)(this->chunkCount * this->chunkSize);
}

uint64_t PoolAllocator::GetMemoryStartAsInt()
{
    return (uint64_t)this->memory;
}
uint64_t PoolAllocator::GetAllocatedMemorySize()
{
    if (!trackMemory)
    {
        std::cerr << "ERROR: not tracking memory" << std::endl;
        return 0;
    }

    uint64_t total = 0;
    for (auto &kv : this->memorySize)
    {
        total += kv.second;
    }

    return total;
}
//---------------------------------------------

void PoolAllocator::SetupLinkedList()
{
    // Since using unsigned ints, having this->chunkCount = 0 means this->chunkCount - 1 will be very large
    assert(chunkCount > 0);

    // Put together the linked list
    for (unsigned int i = 0; i < this->chunkCount - 1; i++)
    {
        ((FreeChunk *)&this->memory[i * this->chunkSize])->next = (FreeChunk *)&this->memory[(i + 1) * this->chunkSize];
    }
    ((FreeChunk *)&this->memory[(this->chunkCount - 1) * this->chunkSize])->next = nullptr;
    this->nextFreeChunk = (FreeChunk *)this->memory;
}
