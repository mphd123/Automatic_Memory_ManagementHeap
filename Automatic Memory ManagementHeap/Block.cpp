#include "Block.h"
#include "Typedesc.h"
#include <algorithm>
#include <iostream>
#include <sstream>
#include <string>
#include "Heap.h"

Block::Block(size_t totalSpacee)
{
    this->totalSpacee = totalSpacee;
}

void Block::assignObject(Typedesc* desc)
{
    void* payloadStart = ((uint8_t*) this) + sizeof(Block);
    this->paylaodSize = desc->size;
    desc->construct(payloadStart);
    // check if this works could be done smarter but I think its funny but have to make sure to interpret it depending if it is i nthe free list void* woulkd prob be better
    this->next = reinterpret_cast<Block*>( desc);
}

// ntoe returns the address of te split of block and nullptr when no success
Block* Block::splitBlock(size_t sizeofwnatedObject)
{
    this->paylaodSize = sizeofwnatedObject;
    
    if (freeSpace() >=  sizeof(Block) +1)
    {
        void* nextBlockStart = ((uint8_t*) this) + sizeof(Block) + sizeofwnatedObject; 
        
        
        Block* block =  new (nextBlockStart) Block(freeSpace() - sizeofwnatedObject);
        this->totalSpacee = sizeof(Block) + sizeofwnatedObject;
        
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
    return std::max(  totalSpacee - paylaodSize - sizeof(Block),std::size_t{0});
}




Block* Block::nextBlockAddress()
{
    return reinterpret_cast<Block*>(reinterpret_cast<uint8_t*>( this) + totalSpacee);
}

bool Block::isFreeBlock(Heap* heap)
{

    return  reinterpret_cast<uint8_t*>( this) >= reinterpret_cast<uint8_t*>(heap->data) && 
        (reinterpret_cast<uint8_t*>( this) <  (reinterpret_cast<uint8_t*>( heap->data) + sizeof(heap->data)));
}

void Block::mergewithNextneighbourBlock(Heap* heap)
{
    Block* nextBlock = nextBlockAddress();
    if (nextBlock != nullptr && nextBlock->isFreeBlock(heap))
    {
        
        this->totalSpacee += nextBlock->totalSpacee;
        delete nextBlock;
        
    }
}

std::string Block::toString()
{
    std::stringstream ss("");
    ss << " Block{" << "marked= " << marked  << " totalSpacee= " << totalSpacee << " freeSpace= " << freeSpace() << " payloadpace= " << paylaodSize << "}";
    
    return ss.str();
}
