#include <dlfcn.h>
#include "console.h"

typedef int (*gcd_function)(int, int);
typedef float (*area_function)(float, float);

typedef struct
{
    void *handle;
    gcd_function gcd_call;
    area_function area_call;
} DynamicLibrary;

static int load_library(DynamicLibrary *library, const char *path)
{
    library->handle = dlopen(path, RTLD_NOW);

    if (!library->handle)
    {
        return 0;
    }

    *(void **)(&library->gcd_call) =
        dlsym(library->handle, "gcd");

    *(void **)(&library->area_call) =
        dlsym(library->handle, "area");

    if (!library->gcd_call || !library->area_call)
    {
        dlclose(library->handle);
        library->handle = NULL;
        return 0;
    }

    return 1;
}

static void unload_library(DynamicLibrary *library)
{
    if (library->handle)
    {
        dlclose(library->handle);
    }
}

int main(void)
{
    const char *paths[2] =
        {
            "./build/lib/libimpl1.so",
            "./build/lib/libimpl2.so"};

    DynamicLibrary library;
    int current = 0;

    char line[INPUT_CAPACITY];

    if (!load_library(&library, paths[current]))
    {
        print_text("Ошибка загрузки библиотеки\n");
        return 1;
    }

    while (1)
    {
        int command;
        int a = 0;
        int b = 0;

        float x = 0;
        float y = 0;

        if (!read_line(line, sizeof(line)))
        {
            break;
        }

        if (line[0] == 'e' &&
            line[1] == 'x' &&
            line[2] == 'i' &&
            line[3] == 't' &&
            line[4] == '\0')
        {
            break;
        }

        if (!parse_command(line, &command, &a, &b, &x, &y))
        {
            print_text("Ошибка ввода\n");
            continue;
        }

        if (command == 0)
        {
            int next = 1 - current;
            DynamicLibrary next_library;

            if (!load_library(&next_library, paths[next]))
            {
                print_text("Ошибка загрузки библиотеки\n");
                continue;
            }

            unload_library(&library);

            library = next_library;
            current = next;
        }
        else if (command == 1)
        {
            if (a <= 0 || b <= 0)
            {
                print_text("Аргументы должны быть положительными\n");
                continue;
            }

            print_text("НОД = ");
            print_int(library.gcd_call(a, b));
            print_text("\n");
        }
        else if (command == 2)
        {
            if (x <= 0 || y <= 0)
            {
                print_text("Аргументы должны быть положительными\n");
                continue;
            }

            print_text("Площадь = ");
            print_float_value(library.area_call(x, y));
            print_text("\n");
        }
    }

    unload_library(&library);

    return 0;
}
