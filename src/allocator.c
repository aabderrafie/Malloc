#include "includes/malloc.h"

t_allocator g_allocator = {NULL};
pthread_mutex_t g_malloc_mutex = PTHREAD_MUTEX_INITIALIZER;

void add_zone(t_zone *zone)
{
    t_zone *current;

    if (!g_allocator.zones)
    {
        g_allocator.zones = zone;
        return;
    }

    current = g_allocator.zones;

    while (current->next)
        current = current->next;

    current->next = zone;
    zone->prev = current;
}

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

void remove_zone(t_zone *zone)
{
    if (!zone)
        return;

    if (zone->prev)
        zone->prev->next = zone->next;
    else
        g_allocator.zones = zone->next;

    if (zone->next)
        zone->next->prev = zone->prev;
}