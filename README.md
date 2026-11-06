# malloc

Custom implementation of the C memory allocation functions:

- `malloc`
- `free`
- `realloc`

The allocator manages memory using `mmap` / `munmap` and separates allocations into three zones:

- **TINY** — allocations up to 128 bytes
- **SMALL** — allocations up to 4096 bytes
- **LARGE** — bigger allocations with dedicated mappings

## Features

- 16-byte memory alignment
- TINY / SMALL zone preallocation
- Block splitting and merging
- Memory reuse after `free`
- Thread safety with `pthread_mutex`
- `show_alloc_mem()`
- `show_alloc_mem_ex()` hexadecimal dump
- Optional debug output with `MALLOC_DEBUG=1`

## Build

```bash
make
```

The Makefile creates:

```text
libft_malloc_<HOSTTYPE>.so
libft_malloc.so
```

## Tests

Run all tests with:

```bash
./tests/run_all.sh
```

The tests cover allocation, free/reuse, realloc, alignment, thread safety, debug output and memory display.

## Debug

```bash
MALLOC_DEBUG=1 ./your_program
```

Example:

```text
[MALLOC] 64 bytes at 0x...
[FREE] 0x...
```

## Author

Abderrafie Askal