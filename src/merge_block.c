#include "includes/malloc.h"

void merge_with_next(t_block *block)
{
    t_block *next;

    if (!block || !block->next)
        return;

    next = block->next;

    if (!block->free || !next->free)
        return;

    block->size += sizeof(t_block) + next->size;

    block->next = next->next;

    if (next->next)
        next->next->prev = block;
}