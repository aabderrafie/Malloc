#include "includes/malloc.h"
#include <stdint.h>
#include <unistd.h>

int main(void)
{
    void    *ptr;
    size_t  size;

    size = 1;
    while (size <= 4096)
    {
        ptr = malloc(size);
        if (!ptr)
            return (1);

        if ((uintptr_t)ptr % 16 != 0)
        {
            write(1, "Alignment error\n", 16);
            return (1);
        }

        free(ptr);
        size++;
    }

    write(1, "Alignment OK\n", 13);
    return (0);
}
