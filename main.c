#include "includes/malloc.h"
#include <stdio.h>
#include <unistd.h>

int main(void)
{
    void *p;

    p = malloc(1024 * 1024);

    printf("malloc returned: %p\n", p);

    sleep(30);

    free(p);
    return (0);
}