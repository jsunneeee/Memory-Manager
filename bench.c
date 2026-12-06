
#include <stdio.h>
#include <assert.h>
#include <stdint.h>
#include <string.h>
#include "mem.h"

int main(void) {
    printf("Testing memory allocator...\n");

    // Test memory allocation
    void *p1 = getmem(32);
    void *p2 = getmem(64);

    assert(p1 != NULL);
    assert(p2 != NULL);
    assert(p1 != p2);

    // Test memory alignment
    assert((uintptr_t)p1 % 16 == 0);
    assert((uintptr_t)p2 % 16 == 0);

    // Test writing to allocated memory
    memset(p1, 1, 32);
    memset(p2, 2, 64);

    // Test deallocation
    freemem(p1);
    freemem(p2);
    freemem(NULL);

    // Test memory reuse
    void *p3 = getmem(96);
    assert(p3 != NULL);
    freemem(p3);

    // Display memory statistics
    uintptr_t total_size, total_free, n_free_blocks;

    get_mem_stats(&total_size, &total_free, &n_free_blocks);

    printf("Total memory: %zu bytes\n", (size_t)total_size);
    printf("Free memory: %zu bytes\n", (size_t)total_free);
    printf("Free blocks: %zu\n", (size_t)n_free_blocks);

    printf("All assertions passed!\n");

    return 0;
}
