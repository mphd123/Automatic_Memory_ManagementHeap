#pragma once
#include <cstdint>
#include <cstdlib>

#include "Typedesc.h"


class Block
{
public:
    

    size_t freeSpace();
    size_t totalSpacee();

    bool marked = false;
    size_t paylaodSize = 0;
    // pinter type should not matter i think note other idea about using the array idnex to popint to the next 
    Block* next = nullptr;
    Block* splitBlock( size_t size);
    
    void assignObject(Typedesc* desc);
    Block* nextBlockAddress();
private :
    
};
