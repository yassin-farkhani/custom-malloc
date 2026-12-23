#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include "../include/malloc_custom.h"

static int failures = 0;

static void check(bool ok, const char *name)
{
    printf("[%s] %s\n", ok ? "PASS" : "FAIL", name);
    if (!ok)
        failures++;
}

static void test_foreign_memory_is_preserved()
{
    char *a = (char *)my_malloc(16);
    char *foreign = (char *)sbrk(64);
    memset(foreign, 'A', 64);
    char *b = (char *)my_malloc(16);
    my_free(b);
    my_free(a);
    char *c = (char *)my_malloc(56);
    memset(c, 'X', 56);

    int overwritten = 0;
    for (int i = 0; i < 64; i++)
        overwritten += foreign[i] != 'A';

    check(overwritten == 0, "memory between non-adjacent blocks is preserved");
    if (overwritten)
        printf("       %d foreign bytes overwritten\n", overwritten);
}

static void test_adjacent_blocks_are_merged()
{
    // larger than any block freed above, so both come from sbrk
    char *a = (char *)my_malloc(256);
    char *b = (char *)my_malloc(256);
    bool adjacent = b == a + 256 + BLOCK_SIZE;
    my_free(b);
    my_free(a);
    char *c = (char *)my_malloc(512 + BLOCK_SIZE);

    check(adjacent, "consecutive allocations are adjacent");
    check(c == a, "adjacent free blocks are merged and reused");
}

static void test_oversized_requests_are_rejected()
{
    size_t sizes[] = {SIZE_MAX, SIZE_MAX - 7, SIZE_MAX - 100, PTRDIFF_MAX};
    void *heap_end = sbrk(0);
    bool rejected = true;
    for (size_t size : sizes)
        rejected = rejected && my_malloc(size) == NULL;

    check(rejected, "oversized requests return NULL");
    check(sbrk(0) == heap_end, "oversized requests do not move the heap end");
    check(my_malloc(16) != NULL, "allocator still works after oversized requests");
}

int main()
{
    // keep stdio from calling the libc malloc between allocations
    setvbuf(stdout, NULL, _IONBF, 0);

    test_foreign_memory_is_preserved();
    test_adjacent_blocks_are_merged();
    test_oversized_requests_are_rejected();
    return failures ? 1 : 0;
}
