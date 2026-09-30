#include "includes/malloc.h"

void ll(){
    atex
}
int main(void)
{
    void *a;
    void *b;
    void *c;

    a = malloc(50);
    b = malloc(60);

    show_alloc_mem();

    free(a);

    c = malloc(10);

    show_alloc_mem();

    free(b);
    free(c);

    //system()
    return (0);
}