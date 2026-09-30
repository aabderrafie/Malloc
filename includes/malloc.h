#pragma once

#include <stddef.h>
#include <unistd.h>
#include <sys/mman.h>
#include <stdint.h>
#include <string.h>
#define TINY_MAX 128
#define SMALL_MAX 4096
#include <pthread.h>

extern pthread_mutex_t g_malloc_mutex;

typedef enum e_zone_type
{
    ZONE_TINY,
    ZONE_SMALL,
    ZONE_LARGE
}   t_zone_type;


typedef struct s_block{
    size_t size;
    int free;

    struct s_block *next;
    struct s_block *prev;
}t_block;
    
typedef struct s_zone
{
    size_t          size;
    t_zone_type     type;

    t_block         *blocks;

    struct s_zone   *next;
    struct s_zone   *prev;
}   t_zone;
 
typedef struct s_allocator
{
    t_zone *zones;
}   t_allocator;

extern t_allocator g_allocator;


void    *malloc(size_t size);
void    free(void *ptr);
void    *realloc(void *ptr, size_t size);
void    show_alloc_mem(void);
size_t  get_page_size(void);
size_t  round_to_pages(size_t size);
t_zone_type get_zone_type(size_t size);
size_t get_zone_size(t_zone_type type, size_t size);
t_zone *create_zone(t_zone_type type, size_t size);
t_block *init_first_block(t_zone *zone);
void split_block(t_block *block, size_t size);
void add_zone(t_zone *zone);
t_block *find_free_block(t_zone_type type, size_t size);
void merge_with_next(t_block *block);
t_zone *find_zone_by_block(t_block *target);
void remove_zone(t_zone *zone);
void show_alloc_mem(void);
size_t align_size(size_t size);

void    *malloc_internal(size_t size);
void    free_internal(void *ptr);
void    *realloc_internal(void *ptr, size_t size);
int     malloc_debug_enabled(void);
void debug_malloc(void *ptr, size_t size);
void debug_free(void *ptr);
void    putstr_fd(const char *str, int fd);
void    putnbr_fd(size_t n, int fd);
void    putaddr_fd(void *ptr, int fd);
void    puthexbyte_fd(unsigned char byte, int fd);
void    dump_memory_fd(void *ptr, size_t size, int fd);
void show_alloc_mem_ex(void);
void    print_zone_type(t_zone_type type, int fd);