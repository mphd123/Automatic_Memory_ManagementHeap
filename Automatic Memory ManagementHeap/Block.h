#pragma once
#include <cstdint>
#include <cstdlib>
#include <string>


#include "Typedesc.h"


class Heap;

class Block
{
public:
    

    Block(size_t dataSpace);
    
    // this should be the allcoated block size
    size_t dataSpace = 0;
 
    size_t totalSpace();
    
    bool marked = false;
    // pinter type should not matter i think note other idea about using the array idnex to popint to the next 
    Block* next = nullptr;
    Block* splitBlock( size_t sizeofwnatedObject);
    
    void* assignObject(Typedesc* desc);
    Block* nextBlockAddress();
    
    bool isFreeBlock(Heap* heap);
    void mergewithNextneighbourBlock(Heap* heap);
    
    
    
    std::string toString();

    std::vector<Block*> getVecotrs();
private :
    
};
