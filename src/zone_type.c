#include "includes/malloc.h"

t_zone_type get_zone_type(size_t size)
{
    if (size <= TINY_MAX)
        return (ZONE_TINY);
    if (size <= SMALL_MAX)
        return (ZONE_SMALL);
    return (ZONE_LARGE);
}