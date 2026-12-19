#pragma once
#include <string>
#include <vector>

class Typedesc
{
public:
    std::string name;
    Typedesc( std::string name,size_t size, const std::vector<size_t>& pointer_offsets)
        : name(name),
          size(size),
          pointerOffsets(pointer_offsets)
    {
    }

    
    size_t size;                       
    std::vector<size_t> pointerOffsets; 
    
    // i htink this is the only way to make it work with adr = Heap::alloc("Product")  iwanted to also supply the data with with alloc so maybe alloc wiht a fucntion poinnter but that is for later 

    
    
};
