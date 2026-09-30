#include "includes/malloc.h"
#include <unistd.h>

size_t get_page_size(void)
{
    return ((size_t)sysconf(_SC_PAGESIZE));
}

size_t round_to_pages(size_t size)
{
    size_t page;

    page = get_page_size();
    return (((size + page - 1) / page) * page);
}