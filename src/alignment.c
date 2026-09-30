#include "includes/malloc.h"

size_t align_size(size_t size)
{
    return (size + 15) & ~15;
}