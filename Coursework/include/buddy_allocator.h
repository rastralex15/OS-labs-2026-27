#ifndef BUDDY_ALLOCATOR_H
#define BUDDY_ALLOCATOR_H

#include <stddef.h>

typedef struct BuddyAllocator BuddyAllocator;

BuddyAllocator *buddy_allocator_create(void *memory, size_t memory_size);
void *buddy_allocator_alloc(BuddyAllocator *allocator, size_t block_size);
void buddy_allocator_free(BuddyAllocator *allocator, void *block);
void buddy_allocator_destroy(BuddyAllocator *allocator);

#endif
