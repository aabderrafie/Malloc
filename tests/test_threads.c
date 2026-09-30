#include <pthread.h>
#include <stdlib.h>
#include <stdint.h>

#define THREADS 8
#define LOOPS   10000

static void *worker(void *arg)
{
    void    *ptr;
    int     i;

    (void)arg;

    i = 0;
    while (i < LOOPS)
    {
        ptr = malloc((i % 1000) + 1);
        if (!ptr)
            return ((void *)1);

        ((char *)ptr)[0] = 'A';

        if (i % 3 == 0)
        {
            ptr = realloc(ptr, (i % 2000) + 500);
            if (!ptr)
                return ((void *)1);
        }

        free(ptr);
        i++;
    }

    return (NULL);
}

int main(void)
{
    pthread_t   threads[THREADS];
    void        *result;
    int         i;

    i = 0;
    while (i < THREADS)
    {
        if (pthread_create(&threads[i], NULL, worker, NULL) != 0)
            return (1);
        i++;
    }

    i = 0;
    while (i < THREADS)
    {
        if (pthread_join(threads[i], &result) != 0)
            return (1);

        if (result != NULL)
            return (1);

        i++;
    }

    return (0);
}