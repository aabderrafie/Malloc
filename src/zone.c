#include "includes/malloc.h"

size_t get_zone_size(t_zone_type type, size_t size)
{
    size_t total;
    size_t header_size;

    header_size = align_size(sizeof(t_zone));

    if (type == ZONE_TINY)
        total = header_size + 100 * (sizeof(t_block) + TINY_MAX);
    else if (type == ZONE_SMALL)
        total = header_size + 100 * (sizeof(t_block) + SMALL_MAX);
    else
        total = header_size + sizeof(t_block) + size;

    return (round_to_pages(total));
}


t_zone *create_zone(t_zone_type type, size_t size)
{
    t_zone  *zone;
    size_t  zone_size;
    void    *memory;

    zone_size = get_zone_size(type, size);

    memory = mmap(NULL,zone_size,PROT_READ | PROT_WRITE,MAP_PRIVATE | MAP_ANONYMOUS,-1,0);

    if (memory == MAP_FAILED)
        return (NULL);

    zone = (t_zone *)memory;

    zone->size = zone_size;
    zone->type = type;
    zone->blocks = NULL;
    zone->next = NULL;
    zone->prev = NULL;

    return (zone);
}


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