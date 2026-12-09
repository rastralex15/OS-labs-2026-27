CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic -O2 -Iinclude -Isrc -fPIC
BUILD = build

.PHONY: all clean test bench

all: $(BUILD)/allocator_benchmark $(BUILD)/test_allocators

$(BUILD):
	mkdir -p $(BUILD)

$(BUILD)/console.o: libraries/console/console.c include/console.h | $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD)/libconsole.a: $(BUILD)/console.o
	ar rcs $@ $^

$(BUILD)/liblinear_alloc.so: libraries/linear_allocator/linear_allocator.c include/linear_allocator.h | $(BUILD)
	$(CC) $(CFLAGS) -shared $< -o $@

$(BUILD)/libbuddy_alloc.so: libraries/buddy_allocator/buddy_allocator.c include/buddy_allocator.h | $(BUILD)
	$(CC) $(CFLAGS) -shared $< -o $@

$(BUILD)/allocator_benchmark: src/main.c src/benchmark.c src/benchmark.h $(BUILD)/libconsole.a $(BUILD)/liblinear_alloc.so $(BUILD)/libbuddy_alloc.so
	$(CC) $(CFLAGS) src/main.c src/benchmark.c -L$(BUILD) -llinear_alloc -lbuddy_alloc $(BUILD)/libconsole.a -Wl,-rpath,'$$ORIGIN' -o $@

$(BUILD)/test_allocators: tests/test_allocators.c $(BUILD)/libconsole.a $(BUILD)/liblinear_alloc.so $(BUILD)/libbuddy_alloc.so
	$(CC) $(CFLAGS) tests/test_allocators.c -L$(BUILD) -llinear_alloc -lbuddy_alloc $(BUILD)/libconsole.a -Wl,-rpath,'$$ORIGIN' -o $@

test: $(BUILD)/test_allocators
	./$(BUILD)/test_allocators

bench: $(BUILD)/allocator_benchmark
	./$(BUILD)/allocator_benchmark

clean:
	rm -rf $(BUILD)
