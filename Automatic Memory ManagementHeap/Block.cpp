#include "Block.h"

#include <algorithm>

size_t Block::freeSpace()
{
    return std::max(  size - sizeof(Block),std::size_t{0});
}
