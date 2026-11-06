#include "includes/malloc.h"

int main(void)
{
    char *a;
    char *b;

    a = malloc(8);
    b = malloc(4);

    if (!a || !b)
        return (1);

    a[0] = 'H';
    a[1] = 'i';
    a[2] = '!';
    a[3] = '\0';

    b[0] = 'A';
    b[1] = 'B';
    b[2] = 'C';
    b[3] = '\0';

    show_alloc_mem_ex();

    free(a);
    free(b);
    return (0);
}
