#include "Heap.h"

#include <iomanip>
#include <iostream>
#include <sstream>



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

void Heap::mark()
{
}

void Heap::sweep()
{
}


void Heap::gc(std::vector<size_t>)
{
}

void Heap::dump()
{
    static std::vector<Block*> liveBlocks;
    static std::vector<Block*> freeBlocks;
    std::stringstream ss("");
    foreachHeap([](Heap* heap,Block* b)
    {
        if (b->isFreeBlock(heap))
        {
            freeBlocks.push_back(b);
        }
        else
        {
            liveBlocks.push_back(b);
        }
    });
    ss << "LiveBlocks= " << liveBlocks.size() << std::endl;
    for (auto live_block : liveBlocks)
    {
      
        void* payloadStart = ((uint8_t*) live_block) + sizeof(Block);
        const uint8_t* bytes = reinterpret_cast<const uint8_t*>(payloadStart);
        ss << "address = "  << live_block << " ObjectType = "  <<  reinterpret_cast<Typedesc*>(live_block->next)->name<< " first 8 bytes = ";
        ss << std::hex << std::setw(2) << std::setfill('0');
        for (int i = 0; i < 8; ++i)
        {
                ss<< static_cast<int>(bytes[i]) << ' '; 
        }
        ss << std::dec << std::setfill(' ');
        ss << " livepointers = { ";
        for (Block* b : live_block->getVecotrs())
        {
            ss << std::hex << std::setfill('0');
            ss  << b << std::endl;
        }  
        ss << std::dec << std::setfill(' ');
        ss<< " }" << std::endl;
    }
    std::cout<<ss.str()<<std::endl;
    ss.str("");
}
