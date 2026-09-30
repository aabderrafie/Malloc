#include "includes/malloc.h"

t_block *init_first_block(t_zone *zone)
{
    t_block *block;
    size_t  header_size;

    header_size = align_size(sizeof(t_zone));

    block = (t_block *)((char *)zone + header_size);

    block->size = zone->size - header_size - sizeof(t_block);
    block->free = 1;
    block->next = NULL;
    block->prev = NULL;

    zone->blocks = block;

    return (block);
}