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

// note returs the poitner to the start of data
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

void Heap::mark(std::vector<void*> roots)
{

    for (auto root : roots)
    {
        Block* block = reinterpret_cast<Block*>(reinterpret_cast<uint8_t*>(root) - sizeof(Block));
        markBlock(block);
    }
    
}

void Heap::markBlock(Block* block)
{
    if (block->marked) return;
    block->marked = true;
    std::vector<Block*> chidlren = block->getVecotrs();
    for (Block* child : chidlren)
    {
        markBlock(child);
    }
}

void Heap::sweep()
{

    // does after the walk as to avoid messing with the for each
    static std::vector<Block*> tobemerged =  std::vector<Block*>();
    
    foreachHeap([](Heap* heap,Block* b)
    {
        
        if (!b->marked)
        {
            tobemerged.push_back(b);
        }
        b->marked = false;
        
    });
    
    Block* lastBlock = nullptr;
    freelistStart = nullptr;
    for (auto block : tobemerged)
    {
        
        if (freelistStart == nullptr) freelistStart = block;
        
        if (lastBlock !=nullptr  && lastBlock->nextBlockAddress() == block)
        {
            lastBlock->next = nullptr;
            lastBlock->mergewithNextneighbourBlock(this);
        } else if ( lastBlock !=nullptr)
        {
            lastBlock->next = block;
            lastBlock = block;
        }
        else 
        {
            lastBlock = block;
        }
        
    }
    if (lastBlock != nullptr)lastBlock->next = nullptr;
    tobemerged.clear();
    
}


void Heap::gc(std::vector<void*> roots)
{
    mark(roots);
    sweep();
    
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
