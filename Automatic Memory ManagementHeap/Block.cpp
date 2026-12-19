#include "Block.h"
#include "Typedesc.h"
#include <algorithm>
#include <iostream>
#include <sstream>
#include <string>
#include "Heap.h"

Block::Block(size_t dataSpace)
{
    this->dataSpace = dataSpace;
}

void* Block::assignObject(Typedesc* desc)
{
    void* payloadStart = ((uint8_t*) this) + sizeof(Block);
    this->dataSpace = desc->size;
    //desc->construct(payloadStart);
    // check if this works could be done smarter but I think its funny but have to make sure to interpret it depending if it is i nthe free list void* woulkd prob be better
    this->next = reinterpret_cast<Block*>( desc);
    return payloadStart;
}

// ntoe returns the address of te split of block and nullptr when no success
Block* Block::splitBlock(size_t sizeofwnatedObject)
{
    size_t oldSize = this->dataSpace;
    
    if (oldSize >=  sizeofwnatedObject + sizeof(Block) +1) // only split when one additional byte of data can be filled in 
    {
        void* nextBlockStart = ((uint8_t*) this) + sizeof(Block) + sizeofwnatedObject; 
        
        
        Block* block =  new (nextBlockStart) Block(oldSize - sizeofwnatedObject);
        this->dataSpace = sizeofwnatedObject;
        
        block->next = this->next;
        // itneressting idea would be to have two block classes one for occupied and one not to save memmory for this next
        // addendum use nex t to point at the typedesc when Block is not in free list
        this->next = block;
        return block;
    }

    std::cout << "Errpr split Block called on Block with not enough memory ";
    return nullptr;

    
}



size_t Block::totalSpace()
{
    return this->dataSpace + sizeof(Block);
}


Block* Block::nextBlockAddress()
{
    return reinterpret_cast<Block*>(reinterpret_cast<uint8_t*>( this) + totalSpace());
}

// i did it with  return  reinterpret_cast<uint8_t*>( this) >= reinterpret_cast<uint8_t*>(heap->data) && 
// (reinterpret_cast<uint8_t*>( this) <  (reinterpret_cast<uint8_t*>( heap->data) + sizeof(heap->data)));
// but this only checks where it is for a non free this is stupid 
bool Block::isFreeBlock(Heap* heap)
{
    // if next is a nullpointer or an obejct inside the heap it is a free lsit as for used it points to the typedesc
    if ( this->next == nullptr ||(
        reinterpret_cast<uint8_t*>( this->next) >= reinterpret_cast<uint8_t*>(heap->data) && 
        (reinterpret_cast<uint8_t*>( this->next) <  (reinterpret_cast<uint8_t*>( heap->data) + sizeof(heap->data)))))
    {
        return true;
    }
    
        return false;
    
}



void Block::mergewithNextneighbourBlock(Heap* heap)
{
    Block* nextBlock = nextBlockAddress();
    if (nextBlock != nullptr && 
        reinterpret_cast<uint8_t*>( nextBlock) >= reinterpret_cast<uint8_t*>(heap->data) && 
        reinterpret_cast<uint8_t*>( nextBlock) <  reinterpret_cast<uint8_t*>( heap->data) + sizeof(heap->data) &&
        nextBlock->isFreeBlock(heap)
        )
    {
        
        this->dataSpace += nextBlock->dataSpace + sizeof(Block);
        //delete nextBlock; // still ahve to check how toe decosntrcutor of an object can be called idea pass it to the typedesc but this owuld not allign with the signatures lsited but it should not matter for the type of things the task uses to demo 
        
    }
}

std::vector<Block*> Block::getVecotrs()
{
    uint8_t* base = reinterpret_cast<uint8_t*>( this) + sizeof(Block);
    std::vector<Block*> returns = std::vector<Block*>();
    Typedesc* desc =  reinterpret_cast<Typedesc*>( this->next);
    for ( size_t offset : desc->pointerOffsets)
    {
        void* child =  *reinterpret_cast<uint8_t**>( base + offset);
        if (child != nullptr)returns.push_back(reinterpret_cast<Block*>(static_cast<uint8_t*>(child) - sizeof(Block))); 
    }
    return returns;
}

std::string Block::toString()
{
    std::stringstream ss("");
    ss << " Block{" << "marked= " << marked  << " totalSpace= " << totalSpace() << " dataSpace= " << dataSpace << "}";
    
    return ss.str();
}
