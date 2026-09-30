#include "includes/malloc.h"

void free_internal(void *ptr)
{
    t_block *block;
    t_zone  *zone;

    if (!ptr)
        return;

    block = ((t_block *)ptr) - 1;
    zone = find_zone_by_block(block);

    if (!zone)
        return;

    if (zone->type == ZONE_LARGE)
    {
        remove_zone(zone);
        munmap(zone, zone->size);
        return;
    }

    block->free = 1;
    debug_free(ptr);
    merge_with_next(block);

    if (block->prev && block->prev->free)
        merge_with_next(block->prev);
}

void free(void *ptr)
{
    pthread_mutex_lock(&g_malloc_mutex);

    free_internal(ptr);

    pthread_mutex_unlock(&g_malloc_mutex);
}