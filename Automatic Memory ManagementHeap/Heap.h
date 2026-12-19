#pragma once
#include <cstdint>
#include <string_view>
#include <unordered_map>

#include "Block.h"
#include "Typedesc.h"
// 64kb  unint is one byte so divide by 8
const size_t MaxSize = 64000;

struct getBlockResult
{
    Block* lastBlock;
    Block* targetBlock ;
};

class Heap
{
public:
    
    Block* freelistStart = nullptr;
    std::unordered_map<std::string_view, Typedesc*> types;
    void* alloc(std::string_view name);
    
    void registerType(std::string_view name, Typedesc* type);
    getBlockResult getBlock(size_t size);
    
    uint8_t data[MaxSize/8]{};
    
    Heap(){
        void*  heapstart = data;
        Block* firstBlock =  new (heapstart) Block(sizeof(data));
        freelistStart = firstBlock;
 
    }
    
    void mark(std::vector<void*> roots);
    void markBlock(Block* block);
    void sweep();
    void dump();
    void gc(std::vector<void*>);
    
    void printBlocks();
private:
    

 
    
    void foreachHeap(void(* funcptr)( Heap* heap,Block* block));
    
    
    
};
