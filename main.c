#include "includes/malloc.h"

int main(void)
{
    char *p;

    p = malloc(6);

    p[0] = 'H';
    p[1] = 'e';
    p[2] = 'l';
    p[3] = 'l';
    p[4] = 'o';
    p[5] = '\0';

    show_alloc_mem_ex();

    free(p);
    return (0);
}