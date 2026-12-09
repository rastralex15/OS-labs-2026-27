#include "buddy_allocator.h"
#include <stdint.h>

#define MAX_ORDERS (sizeof(size_t) * 8)
#define MIN_BLOCK 128
#define ALIGNMENT sizeof(max_align_t)
#define ALIGN_UP(value) (((value) + ALIGNMENT - 1) / ALIGNMENT * ALIGNMENT)

typedef struct BuddyBlock
{
    size_t size;
    int free;
    struct BuddyBlock *next;
    struct BuddyBlock *previous;
} BuddyBlock;

struct BuddyAllocator
{
    char *base;
    size_t managed_size;
    size_t minimum_size;
    size_t minimum_order;
    BuddyBlock *free_lists[MAX_ORDERS];
};

static size_t order_for_size(size_t size, size_t minimum_order)
{
    size_t order = 0;
    size_t current = minimum_order;

    while (current < size && order + 1 < MAX_ORDERS)
    {
        current <<= 1;
        order++;
    }
    return order;
}

static void add_free_block(BuddyAllocator *allocator, BuddyBlock *block, size_t order)
{
    block->free = 1;
    block->previous = NULL;
    block->next = allocator->free_lists[order];
    if (block->next != NULL)
    {
        block->next->previous = block;
    }
    allocator->free_lists[order] = block;
}

static void remove_free_block(BuddyAllocator *allocator, BuddyBlock *block, size_t order)
{
    if (block->previous != NULL)
    {
        block->previous->next = block->next;
    }
    else
    {
        allocator->free_lists[order] = block->next;
    }

    if (block->next != NULL)
    {
        block->next->previous = block->previous;
    }
    block->next = NULL;
    block->previous = NULL;
    block->free = 0;
}

BuddyAllocator *buddy_allocator_create(void *memory, size_t memory_size)
{
    if (memory == NULL || memory_size <= ALIGN_UP(sizeof(BuddyAllocator)) + MIN_BLOCK)
    {
        return NULL;
    }

    BuddyAllocator *allocator = (BuddyAllocator *)memory;
    size_t offset = ALIGN_UP(sizeof(BuddyAllocator));
    size_t available = memory_size - offset;
    size_t managed_size = 1;

    while (managed_size <= available / 2)
    {
        managed_size <<= 1;
    }

    if (managed_size < MIN_BLOCK)
    {
        return NULL;
    }

    allocator->base = (char *)memory + offset;
    allocator->managed_size = managed_size;
    allocator->minimum_size = MIN_BLOCK;
    allocator->minimum_order = 0;

    for (size_t i = 0; i < MAX_ORDERS; i++)
    {
        allocator->free_lists[i] = NULL;
    }

    BuddyBlock *first = (BuddyBlock *)allocator->base;
    first->size = managed_size;
    add_free_block(allocator, first, order_for_size(managed_size, MIN_BLOCK));
    return allocator;
}

void *buddy_allocator_alloc(BuddyAllocator *allocator, size_t block_size)
{
    if (allocator == NULL || block_size == 0 || block_size > SIZE_MAX - ALIGNMENT)
    {
        return NULL;
    }

    size_t header_size = ALIGN_UP(sizeof(BuddyBlock));
    if (block_size > SIZE_MAX - header_size)
    {
        return NULL;
    }
    size_t needed = block_size + header_size;
    if (needed < allocator->minimum_size)
    {
        needed = allocator->minimum_size;
    }

    size_t target_order = order_for_size(needed, allocator->minimum_size);
    size_t target_size = allocator->minimum_size;
    for (size_t i = 0; i < target_order; i++)
    {
        if (target_size > SIZE_MAX / 2)
        {
            return NULL;
        }
        target_size <<= 1;
    }

    size_t max_order = order_for_size(allocator->managed_size, allocator->minimum_size);
    if (target_size > allocator->managed_size)
    {
        return NULL;
    }

    size_t order = target_order;
    while (order <= max_order && allocator->free_lists[order] == NULL)
    {
        order++;
    }
    if (order > max_order)
    {
        return NULL;
    }

    BuddyBlock *block = allocator->free_lists[order];
    remove_free_block(allocator, block, order);

    while (order > target_order)
    {
        order--;
        size_t half = block->size / 2;
        block->size = half;
        BuddyBlock *right = (BuddyBlock *)((char *)block + half);
        right->size = half;
        add_free_block(allocator, right, order);
    }

    block->free = 0;
    return (char *)block + ALIGN_UP(sizeof(BuddyBlock));
}

void buddy_allocator_free(BuddyAllocator *allocator, void *pointer)
{
    if (allocator == NULL || pointer == NULL)
    {
        return;
    }

    BuddyBlock *block = (BuddyBlock *)((char *)pointer - ALIGN_UP(sizeof(BuddyBlock)));
    size_t order = order_for_size(block->size, allocator->minimum_size);
    block->free = 1;

    while (block->size < allocator->managed_size)
    {
        size_t offset = (size_t)((char *)block - allocator->base);
        size_t buddy_offset = offset ^ block->size;
        BuddyBlock *buddy = (BuddyBlock *)(allocator->base + buddy_offset);

        if (!buddy->free || buddy->size != block->size)
        {
            break;
        }

        remove_free_block(allocator, buddy, order);
        if (buddy < block)
        {
            block = buddy;
        }
        block->size *= 2;
        order++;
    }

    add_free_block(allocator, block, order);
}

void buddy_allocator_destroy(BuddyAllocator *allocator)
{
    (void)allocator;
}
