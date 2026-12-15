#include "Heap.h"

#include <iostream>

void Heap::init()
{
    void*  heapstart = data;
    Block* firstBlock =  new (heapstart) Block();
    freelistStart = firstBlock;
}

void Heap::foreachHeap(void(* funcptr)(Block* block))
{
    void*  heapstart = data;
    void*  heapend = ((uint8_t*) heapstart) + sizeof(data);
    Block* currentBlock = static_cast<Block*>(heapstart);
    while (currentBlock != nullptr &&  currentBlock < ( heapend))
    {
        funcptr(currentBlock);

        currentBlock = currentBlock->nextBlockAddress();
    }
    
}

void Heap::registerType(std::string_view name, Typedesc* type)
{
    types.insert({name, type});
}

void* Heap::alloc(std::string_view name)
{
    Typedesc* typedesc = types.at(name);
    getBlockResult res = getBlock(typedesc->size);
    
    // this should maintain the free list
    if (res.lastBlock == nullptr)
    {
        std::cout << "Error alloc did not work getBlcok returned nullptr";
        return nullptr;
    }
    res.lastBlock->next = res.targetBlock->next;
    res.targetBlock->assignObject(typedesc);
    
    
}

// note getBlock is only used in alloc
// first find
getBlockResult Heap::getBlock(size_t size)
{
    Block firstBlock = *freelistStart;
    
    Block* lastBlock = &firstBlock;
    Block* currentBlock = &firstBlock;
    while (currentBlock != nullptr)
    {
        // check if it is worth it to create a new Block 
        if (currentBlock->freeSpace() >= size + sizeof(Block) +1)
        {
            // remidner the split of block should be referenced in the next of the current pointer 
            Block*  secondBlock = currentBlock->splitBlock(size );
            return {lastBlock, currentBlock};
        }

        currentBlock = currentBlock->next;
    }
    
    return {nullptr, nullptr};
}
