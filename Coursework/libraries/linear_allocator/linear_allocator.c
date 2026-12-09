#include "linear_allocator.h"
#include <stdint.h>

#define ALIGNMENT sizeof(max_align_t)
#define ALIGN_UP(value) (((value) + ALIGNMENT - 1) / ALIGNMENT * ALIGNMENT)

struct LinearAllocator
{
    size_t memory_size;
    struct LinearBlock *first;
};

typedef struct LinearBlock
{
    size_t size;
    int free;
    struct LinearBlock *next;
    struct LinearBlock *previous;
} LinearBlock;

LinearAllocator *linear_allocator_create(void *memory, size_t memory_size)
{
    if (memory == NULL || memory_size <= ALIGN_UP(sizeof(LinearAllocator)) + ALIGN_UP(sizeof(LinearBlock)))
    {
        return NULL;
    }

    LinearAllocator *allocator = (LinearAllocator *)memory;
    size_t offset = ALIGN_UP(sizeof(LinearAllocator));
    allocator->memory_size = memory_size;
    allocator->first = (LinearBlock *)((char *)memory + offset);

    LinearBlock *first = allocator->first;
    first->size = memory_size - offset - ALIGN_UP(sizeof(LinearBlock));
    first->free = 1;
    first->next = NULL;
    first->previous = NULL;

    return allocator;
}

void *linear_allocator_alloc(LinearAllocator *allocator, size_t block_size)
{
    if (allocator == NULL || block_size == 0 || block_size > SIZE_MAX - ALIGNMENT)
    {
        return NULL;
    }

    size_t needed = ALIGN_UP(block_size);
    LinearBlock *current = allocator->first;

    while (current != NULL)
    {
        if (current->free && current->size >= needed)
        {
            size_t header_size = ALIGN_UP(sizeof(LinearBlock));
            if (current->size >= needed + header_size + ALIGNMENT)
            {
                LinearBlock *next = (LinearBlock *)((char *)current + header_size + needed);
                next->size = current->size - needed - header_size;
                next->free = 1;
                next->next = current->next;
                next->previous = current;
                if (next->next != NULL)
                {
                    next->next->previous = next;
                }
                current->next = next;
                current->size = needed;
            }

            current->free = 0;
            return (char *)current + header_size;
        }
        current = current->next;
    }

    return NULL;
}

void linear_allocator_free(LinearAllocator *allocator, void *block)
{
    if (allocator == NULL || block == NULL)
    {
        return;
    }

    size_t header_size = ALIGN_UP(sizeof(LinearBlock));
    LinearBlock *current = (LinearBlock *)((char *)block - header_size);
    current->free = 1;

    if (current->next != NULL && current->next->free)
    {
        LinearBlock *next = current->next;
        current->size += header_size + next->size;
        current->next = next->next;
        if (current->next != NULL)
        {
            current->next->previous = current;
        }
    }

    if (current->previous != NULL && current->previous->free)
    {
        LinearBlock *previous = current->previous;
        previous->size += header_size + current->size;
        previous->next = current->next;
        if (previous->next != NULL)
        {
            previous->next->previous = previous;
        }
    }
}

void linear_allocator_destroy(LinearAllocator *allocator)
{
    (void)allocator;
}
