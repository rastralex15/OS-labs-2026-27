#include "console.h"
#include "linear_allocator.h"
#include "buddy_allocator.h"
#include <stdint.h>
#include <string.h>
#include <sys/mman.h>

#define TEST_MEMORY_SIZE (1u * 1024u * 1024u)

static int test_linear(void)
{
    void *memory = mmap(NULL, TEST_MEMORY_SIZE, PROT_READ | PROT_WRITE,
                        MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    if (memory == MAP_FAILED)
    {
        return 0;
    }

    LinearAllocator *allocator = linear_allocator_create(memory, TEST_MEMORY_SIZE);
    if (allocator == NULL)
    {
        munmap(memory, TEST_MEMORY_SIZE);
        return 0;
    }

    void *a = linear_allocator_alloc(allocator, 100);
    void *b = linear_allocator_alloc(allocator, 200);
    if (a == NULL || b == NULL || a == b)
    {
        munmap(memory, TEST_MEMORY_SIZE);
        return 0;
    }

    memset(a, 0xA5, 100);
    memset(b, 0x5A, 200);
    for (size_t i = 0; i < 100; i++)
    {
        if (((unsigned char *)a)[i] != 0xA5)
        {
            munmap(memory, TEST_MEMORY_SIZE);
            return 0;
        }
    }

    linear_allocator_free(allocator, a);
    linear_allocator_free(allocator, b);
    void *large = linear_allocator_alloc(allocator, TEST_MEMORY_SIZE / 2);
    int success = large != NULL;
    munmap(memory, TEST_MEMORY_SIZE);
    return success;
}

static int test_buddy(void)
{
    void *memory = mmap(NULL, TEST_MEMORY_SIZE, PROT_READ | PROT_WRITE,
                        MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    if (memory == MAP_FAILED)
    {
        return 0;
    }

    BuddyAllocator *allocator = buddy_allocator_create(memory, TEST_MEMORY_SIZE);
    if (allocator == NULL)
    {
        munmap(memory, TEST_MEMORY_SIZE);
        return 0;
    }

    void *a = buddy_allocator_alloc(allocator, 100);
    void *b = buddy_allocator_alloc(allocator, 200);
    if (a == NULL || b == NULL || a == b)
    {
        munmap(memory, TEST_MEMORY_SIZE);
        return 0;
    }

    memset(a, 0xA5, 100);
    memset(b, 0x5A, 200);
    buddy_allocator_free(allocator, a);
    buddy_allocator_free(allocator, b);

    void *large = buddy_allocator_alloc(allocator, TEST_MEMORY_SIZE / 8);
    int success = large != NULL;
    munmap(memory, TEST_MEMORY_SIZE);
    return success;
}

int main(void)
{
    int linear_ok = test_linear();
    int buddy_ok = test_buddy();

    console_write("First Fit tests: ");
    console_write(linear_ok ? "PASS\n" : "FAIL\n");
    console_write("Buddy tests: ");
    console_write(buddy_ok ? "PASS\n" : "FAIL\n");

    return linear_ok && buddy_ok ? 0 : 1;
}
