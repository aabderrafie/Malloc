#include "includes/malloc.h"

void print_zone_type(t_zone_type type, int fd)
{
    if (type == ZONE_TINY)
        putstr_fd("TINY : ", fd);
    else if (type == ZONE_SMALL)
        putstr_fd("SMALL : ", fd);
    else
        putstr_fd("LARGE : ", fd);
}

static size_t print_zone(t_zone *zone)
{
    t_block *block;
    void    *start;
    void    *end;
    size_t  total;

    print_zone_type(zone->type, 1);
    putaddr_fd(zone, 1);
    putstr_fd("\n", 1);

    total = 0;
    block = zone->blocks;

    while (block)
    {
        if (!block->free)
        {
            start = (void *)(block + 1);
            end = (void *)((char *)start + block->size);

            putaddr_fd(start, 1);
            putstr_fd(" - ", 1);
            putaddr_fd(end, 1);
            putstr_fd(" : ", 1);
            putnbr_fd(block->size, 1);
            putstr_fd(" bytes\n", 1);

            total += block->size;
        }

        block = block->next;
    }

    return (total);
}

static t_zone *find_next_zone(uintptr_t last)
{
    t_zone    *zone;
    t_zone    *next_zone;
    uintptr_t address;

    zone = g_allocator.zones;
    next_zone = NULL;

    while (zone)
    {
        address = (uintptr_t)zone;

        if (address > last)
        {
            if (!next_zone || address < (uintptr_t)next_zone)
                next_zone = zone;
        }

        zone = zone->next;
    }

    return (next_zone);
}

void show_alloc_mem(void)
{
    t_zone    *zone;
    size_t    total;
    uintptr_t last_address;

    pthread_mutex_lock(&g_malloc_mutex);

    total = 0;
    last_address = 0;

    while (1)
    {
        zone = find_next_zone(last_address);

        if (!zone)
            break;

        total += print_zone(zone);
        last_address = (uintptr_t)zone;
    }

    putstr_fd("Total : ", 1);
    putnbr_fd(total, 1);
    putstr_fd(" bytes\n", 1);

    pthread_mutex_unlock(&g_malloc_mutex);
}