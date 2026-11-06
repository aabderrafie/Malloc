#include "includes/malloc.h"

void show_alloc_mem_ex(void)
{
    t_zone  *zone;
    t_block *block;

    pthread_mutex_lock(&g_malloc_mutex);

    zone = g_allocator.zones;
    while (zone)
    {
        block = zone->blocks;

        while (block)
        {
            if (!block->free)
            {
                putaddr_fd((void *)(block + 1), 1);
                putstr_fd(" : ", 1);
                putnbr_fd(block->size, 1);
                putstr_fd(" bytes\n", 1);

                dump_memory_fd(
                    (void *)(block + 1),
                    block->size,
                    1
                );
            }

            block = block->next;
        }

        zone = zone->next;
    }

    pthread_mutex_unlock(&g_malloc_mutex);
}