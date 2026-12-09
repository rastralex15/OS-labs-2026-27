#ifndef LINEAR_ALLOCATOR_H
#define LINEAR_ALLOCATOR_H

#include <stddef.h>

typedef struct LinearAllocator LinearAllocator;

LinearAllocator *linear_allocator_create(void *memory, size_t memory_size);
void *linear_allocator_alloc(LinearAllocator *allocator, size_t block_size);
void linear_allocator_free(LinearAllocator *allocator, void *block);
void linear_allocator_destroy(LinearAllocator *allocator);

#endif
