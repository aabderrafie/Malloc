#include "includes/malloc.h"
#include <pthread.h>
#include <unistd.h>

#define THREADS 8
#define LOOPS 10000

void *worker(void *arg)
{
    void    *ptr;
    int     i;

    (void)arg;
    i = 0;
    while (i < LOOPS)
    {
        ptr = malloc(64 + (i % 2048));
        if (!ptr)
            return ((void *)1);

        ptr = realloc(ptr, 128 + (i % 4096));
        if (!ptr)
            return ((void *)1);

        free(ptr);
        i++;
    }
    return (NULL);
}

int main(void)
{
    pthread_t threads[THREADS];
    int       i;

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
        pthread_join(threads[i], NULL);
        i++;
    }

    write(1, "Thread test OK\n", 15);
    return (0);
}
