#pragma once
#include <cstdint>
#include <cstdlib>
#include <string>


#include "Typedesc.h"


class Heap;

class Block
{
public:
    

    Block(size_t totalSpacee);
    size_t freeSpace();
    // this should be the allcoated block size
    size_t totalSpacee = 0;

    bool marked = false;
    size_t paylaodSize = 0;
    // pinter type should not matter i think note other idea about using the array idnex to popint to the next 
    Block* next = nullptr;
    Block* splitBlock( size_t sizeofwnatedObject);
    
    void assignObject(Typedesc* desc);
    Block* nextBlockAddress();
    
    bool isFreeBlock(Heap* heap);
    void mergewithNextneighbourBlock(Heap* heap);
    
    std::string toString();
private :
    
};
