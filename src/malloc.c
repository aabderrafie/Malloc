#include "includes/malloc.h"

void *malloc_internal(size_t size)
{
    t_zone_type type;
    t_zone      *zone;
    t_block     *block;

    if (size == 0)
        return (NULL);

    size = align_size(size);
    type = get_zone_type(size);

    if (type == ZONE_LARGE)
    {
        zone = create_zone(type, size);
        if (!zone)
            return (NULL);

        add_zone(zone);

        block = init_first_block(zone);
        block->size = size;
        block->free = 0;

        return ((void *)(block + 1));
    }

    block = find_free_block(type, size);

    if (!block)
    {
        zone = create_zone(type, size);
        if (!zone)
            return (NULL);

        add_zone(zone);

        block = init_first_block(zone);
    }

    split_block(block, size);

    block->free = 0;
    debug_malloc((void *)(block + 1), size);
    return ((void *)(block + 1));
}


void *malloc(size_t size)
{
    void *ptr;

    pthread_mutex_lock(&g_malloc_mutex);

    ptr = malloc_internal(size);

    pthread_mutex_unlock(&g_malloc_mutex);

    return (ptr);
}