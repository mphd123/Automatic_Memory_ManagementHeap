#include "Block.h"
#include "Typedesc.h"
#include <algorithm>
#include <iostream>

void Block::assignObject(Typedesc* desc)
{
    void* payloadStart = ((uint8_t*) this) + sizeof(Block);
    this->paylaodSize = desc->size;
    desc->construct(payloadStart);
    // check if this works could be done smarter but I think its funny but have to make sure to interpret it depending if it is i nthe free list void* woulkd prob be better
    this->next = reinterpret_cast<Block*>( desc);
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
        // addendum use nex t to point at the typedesc when Block is not in free list
        this->next = block;
        return block;
    }

    std::cout << "Errpr split Block called on Block with not enough memory ";
    return nullptr;

    
}

size_t Block::freeSpace()
{
    return std::max(  totalSpacee() - paylaodSize - sizeof(Block),std::size_t{0});
}

size_t Block::totalSpacee()
{
    return std::max(   paylaodSize + sizeof(Block),std::size_t{0});
}


Block* Block::nextBlockAddress()
{
    return reinterpret_cast<Block*>(reinterpret_cast<uint8_t*>( this) + totalSpacee());
}
