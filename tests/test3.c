#include "includes/malloc.h"
#include <unistd.h>

int main(void)
{
    char    *ptr;
    char    *str;
    int     i;

    str = "Hello world!\n";

    ptr = malloc(13);
    if (!ptr)
        return (1);

    i = 0;
    while (i < 13)
    {
        ptr[i] = str[i];
        i++;
    }

    write(1, ptr, 13);

    ptr = realloc(ptr, 1024);
    if (!ptr)
        return (1);

    write(1, ptr, 13);

    free(ptr);
    return (0);
}
