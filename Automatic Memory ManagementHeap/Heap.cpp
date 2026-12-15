#include "Heap.h"

#include <iostream>




void Heap::foreachHeap(void(* funcptr)( Heap* heap,Block* block))
{
    void*  heapstart = data;
    void*  heapend = ((uint8_t*) heapstart) + sizeof(data);
    Block* currentBlock = static_cast<Block*>(heapstart);
    while (currentBlock != nullptr &&  currentBlock < ( heapend))
    {
        funcptr(this,currentBlock);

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
    if (res.targetBlock == nullptr)
    {
        std::cout << "Error alloc did not work getBlcok returned nullptr";
        return nullptr;
    }
    try
    {
        if (res.lastBlock != nullptr) res.lastBlock->next = res.targetBlock->next;
        if (res.targetBlock == freelistStart) freelistStart = res.targetBlock->next;
        return res.targetBlock->assignObject(typedesc);
    }catch (std::runtime_error& e)
    {
        std::cout << "Error alloc " << e.what() << std::endl;
    }
    return nullptr;
    
    
}

// note getBlock is only used in alloc
// best fit 
getBlockResult Heap::getBlock(size_t size)
{
    //Block firstBlock = *freelistStart; // this seemed to cause issues 
    Block* firstBlock = freelistStart;
    
    Block* prevofBestBlock = nullptr;
    Block* currentBlock = firstBlock;
    Block* lastBlock = nullptr;
    Block* bestfitBlock = nullptr;
    while (currentBlock != nullptr)
    {
        
        if ( (currentBlock->dataSpace >= size &&  ( bestfitBlock == nullptr || currentBlock->dataSpace < bestfitBlock->dataSpace) ) )
        {
            prevofBestBlock = lastBlock;
            bestfitBlock = currentBlock;
        }
        
        lastBlock = currentBlock;
        currentBlock = currentBlock->next;
    }
    if (bestfitBlock == nullptr) return {nullptr, nullptr};
    // check if it is worth it to create a new Block 
    if (bestfitBlock->dataSpace >= size + sizeof(Block) + 1)
        bestfitBlock->splitBlock(size);

    return {prevofBestBlock, bestfitBlock};
}

void Heap::printBlocks()
{
    int static counter = 0;
    foreachHeap([](Heap* heap,Block* b)
    {
        std::cout << counter << ": isFree= " <<b->isFreeBlock(heap) << b->toString() << std::endl ;
        counter++;
    });
}
