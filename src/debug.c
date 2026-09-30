#include "includes/malloc.h"
#include <stdlib.h>

int malloc_debug_enabled(void)
{
    char *value;

    value = getenv("MALLOC_DEBUG");
    if (value && value[0] == '1')
        return (1);
    return (0);
}

void debug_malloc(void *ptr, size_t size)
{
    if (!malloc_debug_enabled())
        return;

    putstr_fd("[MALLOC] ", 2);
    putnbr_fd(size, 2);
    putstr_fd(" bytes at ", 2);
    putaddr_fd(ptr, 2);
    putstr_fd("\n", 2);
}

void debug_free(void *ptr)
{
    if (!malloc_debug_enabled())
        return;

    putstr_fd("[FREE] ", 2);
    putaddr_fd(ptr, 2);
    putstr_fd("\n", 2);
}