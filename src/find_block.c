#include "includes/malloc.h"

t_block *find_free_block(t_zone_type type, size_t size)
{
    t_zone  *zone;
    t_block *block;

    zone = g_allocator.zones;

    while (zone)
    {
        if (zone->type == type)
        {
            block = zone->blocks;

            while (block)
            {
                if (block->free && block->size >= size)
                    return (block);

                block = block->next;
            }
        }

        zone = zone->next;
    }

    return (NULL);
}