#include "includes/malloc.h"

t_allocator g_allocator = {NULL};
pthread_mutex_t g_malloc_mutex = PTHREAD_MUTEX_INITIALIZER;


t_zone *find_zone_by_block(t_block *target)
{
    t_zone  *zone;
    t_block *block;

    zone = g_allocator.zones;

    while (zone)
    {
        block = zone->blocks;

        while (block)
        {
            if (block == target)
                return (zone);

            block = block->next;
        }

        zone = zone->next;
    }

    return (NULL);
}

