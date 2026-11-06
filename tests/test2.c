#include <stdlib.h>

int main(void)
{
    char    *ptr;
    int     i;
    int     j;

    i = 0;
    while (i < 1024)
    {
        ptr = malloc(1024);
        if (!ptr)
            return (1);

        j = 0;
        while (j < 1024)
        {
            ptr[j] = 42;
            j++;
        }

        free(ptr);
        i++;
    }
    return (0);
}
