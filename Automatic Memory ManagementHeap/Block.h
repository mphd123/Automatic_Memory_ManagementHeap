#pragma once
#include <cstdint>
#include <cstdlib>



class Block
{
public:
    size_t freeSpace();
private :
    
    
    bool marked = false;
    int size = 0;
    // pinter type should not matter i think note other idea about using the array idnex to popint to the next 
    Block* next = nullptr;
    
};
