#ifndef CONSOLE_H
#define CONSOLE_H

#include <unistd.h>
#include <stddef.h>
#include <limits.h>

#define INPUT_CAPACITY 256

int write_all(int fd, const char *buffer, size_t length);

void print_text(const char *text);

int read_line(char *buffer, size_t capacity);

void skip_spaces(const char **s);

int parse_int(const char **s, int *value);

int parse_float(const char **s, float *value);

int only_spaces_remain(const char *s);

void print_unsigned(size_t value);

void print_int(int value);

void print_float_value(float value);

int parse_command(const char *line, int *command, int *a, int *b,
                  float *x, float *y);

#endif
