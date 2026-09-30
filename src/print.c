#include "includes/malloc.h"
#include <stdint.h>
#include <unistd.h>

void putstr_fd(const char *str, int fd)
{
    size_t i;

    i = 0;
    while (str[i])
        i++;
    write(fd, str, i);
}

void putnbr_fd(size_t n, int fd)
{
    char    buffer[32];
    size_t  i;

    if (n == 0)
    {
        write(fd, "0", 1);
        return;
    }

    i = 0;
    while (n > 0)
    {
        buffer[i] = '0' + (n % 10);
        n /= 10;
        i++;
    }

    while (i > 0)
    {
        i--;
        write(fd, &buffer[i], 1);
    }
}

void putaddr_fd(void *ptr, int fd)
{
    char        buffer[32];
    const char  *hex;
    uintptr_t   value;
    size_t      i;

    hex = "0123456789ABCDEF";
    value = (uintptr_t)ptr;

    putstr_fd("0x", fd);

    if (value == 0)
    {
        write(fd, "0", 1);
        return;
    }

    i = 0;
    while (value > 0)
    {
        buffer[i] = hex[value % 16];
        value /= 16;
        i++;
    }

    while (i > 0)
    {
        i--;
        write(fd, &buffer[i], 1);
    }
}

void puthexbyte_fd(unsigned char byte, int fd)
{
    const char  *hex;
    char        out[2];

    hex = "0123456789ABCDEF";

    out[0] = hex[byte >> 4];
    out[1] = hex[byte & 0x0F];

    write(fd, out, 2);
}

void dump_memory_fd(void *ptr, size_t size, int fd)
{
    unsigned char   *data;
    size_t          i;

    data = (unsigned char *)ptr;
    i = 0;

    while (i < size)
    {
        puthexbyte_fd(data[i], fd);
        putstr_fd(" ", fd);
        i++;
    }

    putstr_fd("\n", fd);
}