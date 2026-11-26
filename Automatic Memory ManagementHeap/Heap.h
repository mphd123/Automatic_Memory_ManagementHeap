#pragma once
#include <cstdint>
#include <string_view>
#include <unordered_map>

#include "Typedesc.h"
// 64kb  unint is one byte so divide by 8
const size_t MaxSize = 64000;

class Heap
{
public:
    
    int* freelistStart = nullptr;
    std::unordered_map<std::string_view, Typedesc> types;
    void alloc(std::string_view name);
    
private:
    uint8_t data[MaxSize/8]{} ;
    
    
};
