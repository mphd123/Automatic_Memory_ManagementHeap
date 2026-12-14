#include "Heap.h"

#include <iostream>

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
