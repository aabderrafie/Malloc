#include "includes/malloc.h"

int main(void)
{
    void *a;
    void *b;
    void *c;

    a = malloc(64);
    b = malloc(1024);
    c = malloc(8192);

    show_alloc_mem();

    free(a);
    free(b);
    free(c);

    return (0);
}
