#include "Block.h"
#include "Typedesc.h"
#include <algorithm>
#include <iostream>

void Block::assignObject(Typedesc* desc)
{
    void* payloadStart = ((uint8_t*) this) + sizeof(Block);
    this->paylaodSize = desc->size;
    desc->construct(payloadStart);
}

// ntoe returns the address of te split of block and nullptr when no success
Block* Block::splitBlock(size_t size)
{
    this->paylaodSize = size;
    
    if (freeSpace() >=  sizeof(Block) +1)
    {
        void* nextBlockStart = ((uint8_t*) this) + sizeof(Block) + size; 
        Block* block =  new (nextBlockStart) Block();
        block->next = this->next;
        // itneressting idea would be to have two block classes one for occupied and one not to save memmory for this next
        this->next = block;
        return block;
    }

    std::cout << "Errpr split Block called on Block with not enough memory ";
    return nullptr;

    
}

size_t Block::freeSpace()
{
    return std::max(  totalSpacee - paylaodSize - sizeof(Block),std::size_t{0});
}


