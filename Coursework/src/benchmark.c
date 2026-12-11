#define _POSIX_C_SOURCE 200809L
#include "benchmark.h"
#include "console.h"
#include "linear_allocator.h"
#include "buddy_allocator.h"
#include <stdint.h>
#include <time.h>
#include <sys/mman.h>
#include <unistd.h>

#define ARENA_SIZE (32u * 1024u * 1024u)
#define BLOCK_COUNT 10000
#define REQUEST_SIZE 256

typedef struct
{
    size_t alloc_ns;
    size_t free_ns;
    size_t successful_allocations;
    size_t requested_bytes;
    size_t reserved_bytes;
} BenchResult;

typedef struct
{
    size_t size;
    int free;
    void *next;
    void *previous;
} BenchmarkBlockHeader;

static size_t align_up(size_t value)
{
    size_t alignment = sizeof(max_align_t);
    return (value + alignment - 1) / alignment * alignment;
}

static size_t buddy_block_size(size_t request_size)
{
    size_t needed = request_size + align_up(sizeof(BenchmarkBlockHeader));
    size_t result = 128;
    while (result < needed)
    {
        result *= 2;
    }
    return result;
}

static void print_percent(size_t numerator, size_t denominator)
{
    if (denominator == 0)
    {
        console_write("0.00");
        return;
    }

    size_t value = numerator * 10000 / denominator;
    console_write_size(value / 100);
    console_write_char('.');
    if (value % 100 < 10)
    {
        console_write_char('0');
    }
    console_write_size(value % 100);
}

static size_t elapsed_ns(struct timespec start, struct timespec finish)
{
    int64_t seconds = (int64_t)finish.tv_sec - (int64_t)start.tv_sec;
    int64_t nanoseconds = (int64_t)finish.tv_nsec - (int64_t)start.tv_nsec;
    return (size_t)(seconds * 1000000000LL + nanoseconds);
}

static void print_result(const char *name, BenchResult result)
{
    console_write("Алгоритм: ");
    console_write(name);

    console_write("\nколичество блоков: ");
    console_write_size(BLOCK_COUNT);

    console_write("\nвремя выделения памяти (нс): ");
    console_write_size(result.alloc_ns);

    console_write("\nвремя освобождения памяти (нс): ");
    console_write_size(result.free_ns);

    console_write("\nколичество успешных выделений: ");
    console_write_size(result.successful_allocations);

    console_write("\nсуммарный запрошенный размер (байт): ");
    console_write_size(result.requested_bytes);

    console_write("\nсуммарный зарезервированный размер (байт): ");
    console_write_size(result.reserved_bytes);

    console_write("\nиспользование памяти (%): ");
    print_percent(result.requested_bytes, ARENA_SIZE);

    console_write("\nвнутренние потери памяти (%): ");
    print_percent(result.reserved_bytes - result.requested_bytes,
                  result.reserved_bytes);

    console_write("\n\n");
}

static BenchResult benchmark_linear(void)
{
    BenchResult result = {0};
    void *memory = mmap(NULL, ARENA_SIZE, PROT_READ | PROT_WRITE,
                        MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    if (memory == MAP_FAILED)
    {
        console_write("mmap failed for linear allocator\n");
        return result;
    }

    LinearAllocator *allocator = linear_allocator_create(memory, ARENA_SIZE);
    if (allocator == NULL)
    {
        munmap(memory, ARENA_SIZE);
        return result;
    }

    void **blocks = mmap(NULL, BLOCK_COUNT * sizeof(void *), PROT_READ | PROT_WRITE,
                         MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    if (blocks == MAP_FAILED)
    {
        munmap(memory, ARENA_SIZE);
        return result;
    }

    struct timespec start, finish;
    clock_gettime(CLOCK_MONOTONIC, &start);
    for (size_t i = 0; i < BLOCK_COUNT; i++)
    {
        blocks[i] = linear_allocator_alloc(allocator, REQUEST_SIZE);
        if (blocks[i] != NULL)
        {
            result.successful_allocations++;
            result.requested_bytes += REQUEST_SIZE;
            result.reserved_bytes += align_up(REQUEST_SIZE) + align_up(sizeof(BenchmarkBlockHeader));
        }
    }
    clock_gettime(CLOCK_MONOTONIC, &finish);
    result.alloc_ns = elapsed_ns(start, finish);

    clock_gettime(CLOCK_MONOTONIC, &start);
    for (size_t i = 0; i < BLOCK_COUNT; i++)
    {
        linear_allocator_free(allocator, blocks[i]);
    }
    clock_gettime(CLOCK_MONOTONIC, &finish);
    result.free_ns = elapsed_ns(start, finish);

    munmap(blocks, BLOCK_COUNT * sizeof(void *));
    munmap(memory, ARENA_SIZE);
    return result;
}

static BenchResult benchmark_buddy(void)
{
    BenchResult result = {0};
    void *memory = mmap(NULL, ARENA_SIZE, PROT_READ | PROT_WRITE,
                        MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    if (memory == MAP_FAILED)
    {
        console_write("mmap failed for buddy allocator\n");
        return result;
    }

    BuddyAllocator *allocator = buddy_allocator_create(memory, ARENA_SIZE);
    if (allocator == NULL)
    {
        munmap(memory, ARENA_SIZE);
        return result;
    }

    void **blocks = mmap(NULL, BLOCK_COUNT * sizeof(void *), PROT_READ | PROT_WRITE,
                         MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    if (blocks == MAP_FAILED)
    {
        munmap(memory, ARENA_SIZE);
        return result;
    }

    struct timespec start, finish;
    clock_gettime(CLOCK_MONOTONIC, &start);
    for (size_t i = 0; i < BLOCK_COUNT; i++)
    {
        blocks[i] = buddy_allocator_alloc(allocator, REQUEST_SIZE);
        if (blocks[i] != NULL)
        {
            result.successful_allocations++;
            result.requested_bytes += REQUEST_SIZE;
            result.reserved_bytes += buddy_block_size(REQUEST_SIZE);
        }
    }
    clock_gettime(CLOCK_MONOTONIC, &finish);
    result.alloc_ns = elapsed_ns(start, finish);

    clock_gettime(CLOCK_MONOTONIC, &start);
    for (size_t i = 0; i < BLOCK_COUNT; i++)
    {
        buddy_allocator_free(allocator, blocks[i]);
    }
    clock_gettime(CLOCK_MONOTONIC, &finish);
    result.free_ns = elapsed_ns(start, finish);

    munmap(blocks, BLOCK_COUNT * sizeof(void *));
    munmap(memory, ARENA_SIZE);
    return result;
}

void run_benchmarks(void)
{
    console_write("algorithm,operations,alloc_time_ns,free_time_ns,successful_allocations,requested_bytes,reserved_bytes,arena_utilization_percent,internal_overhead_percent\n");
    print_result("First Fit", benchmark_linear());
    print_result("Buddy", benchmark_buddy());
}
