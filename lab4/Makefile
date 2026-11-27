CC = gcc
CFLAGS = -Wall -Wextra -Wpedantic -std=c11 -O2 -fPIC
INCLUDES = -Iinclude -Icommon

.PHONY: all clean

all: bin/program1 bin/program2

build/lib:
	mkdir -p build/lib

bin:
	mkdir -p bin

build/lib/libimpl1.so: lib1/implementation.c include/contracts.h | build/lib
	$(CC) $(CFLAGS) $(INCLUDES) -shared -o $@ lib1/implementation.c

build/lib/libimpl2.so: lib2/implementation.c include/contracts.h | build/lib
	$(CC) $(CFLAGS) $(INCLUDES) -shared -o $@ lib2/implementation.c

bin/program1: program1/main.c common/console.h include/contracts.h build/lib/libimpl1.so | bin
	$(CC) -Wall -Wextra -Wpedantic -std=c11 -O2 $(INCLUDES) -o $@ program1/main.c -Lbuild/lib -limpl1 -Wl,-rpath,'$$ORIGIN/../build/lib'

bin/program2: program2/main.c common/console.h build/lib/libimpl1.so build/lib/libimpl2.so | bin
	$(CC) -Wall -Wextra -Wpedantic -std=c11 -O2 $(INCLUDES) -o $@ program2/main.c -ldl

clean:
	rm -rf build bin
	