#include "includes/malloc.h"

void *realloc_internal(void *ptr, size_t size)
{
    t_block    *block;
    void       *new_ptr;

    if (!ptr)
        return (malloc_internal(size));

    if (size == 0)
    {
        free_internal(ptr);
        return (NULL);
    }

    size = align_size(size);

    block = ((t_block *)ptr) - 1;

    if (block->size >= size)
    {
        split_block(block, size);
        return (ptr);
    }

    new_ptr = malloc_internal(size);
    if (!new_ptr)
        return (NULL);

    memcpy(new_ptr, ptr, block->size);

    free_internal(ptr);

    return (new_ptr);
}

void *realloc(void *ptr, size_t size)
{
    void *new_ptr;

    pthread_mutex_lock(&g_malloc_mutex);

    new_ptr = realloc_internal(ptr, size);

    pthread_mutex_unlock(&g_malloc_mutex);

    return (new_ptr);
}