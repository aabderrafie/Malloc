#include "includes/malloc.h"

void split_block(t_block *block, size_t size)
{
    t_block *new_block;

    if (block->size < size + sizeof(t_block) + 16)
        return;

    new_block = (t_block *)((char *)(block + 1) + size);

    new_block->size = block->size - size - sizeof(t_block);
    new_block->free = 1;

    new_block->next = block->next;
    new_block->prev = block;

    if (block->next)
        block->next->prev = new_block;

    block->next = new_block;
    block->size = size;
}