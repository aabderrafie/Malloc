#include <stdlib.h>

int main(void)
{
    char    *ptr[1024];
    int     i;
    int     j;

    i = 0;
    while (i < 1024)
    {
        ptr[i] = malloc(1024);
        if (!ptr[i])
            return (1);

        j = 0;
        while (j < 1024)
        {
            ptr[i][j] = 42;
            j++;
        }
        i++;
    }
    return (0);
}
