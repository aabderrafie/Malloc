
#include "includes/malloc.h"

void show_alloc_mem_ex(void)
{
    t_zone  *zone;
    t_block *block;
    void    *start;

    pthread_mutex_lock(&g_malloc_mutex);

    zone = g_allocator.zones;

    while (zone)
    {
        print_zone_type(zone->type, 1);
        putaddr_fd((void *)zone, 1);
        putstr_fd("\n", 1);

        block = zone->blocks;

        while (block)
        {
            if (!block->free)
            {
                start = (void *)(block + 1);

                putstr_fd("BLOCK : ", 1);
                putaddr_fd(start, 1);

                putstr_fd("\nSIZE  : ", 1);
                putnbr_fd(block->size, 1);
                putstr_fd(" bytes\n", 1);

                putstr_fd("DATA  : ", 1);
                dump_memory_fd(start, block->size, 1);

                putstr_fd("\n", 1);
            }

            block = block->next;
        }

        zone = zone->next;
    }

    pthread_mutex_unlock(&g_malloc_mutex);
}