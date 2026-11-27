#ifndef CONSOLE_H
#define CONSOLE_H

#include <unistd.h>
#include <stddef.h>
#include <limits.h>

#define INPUT_CAPACITY 256

int write_all(int fd, const char *buffer, size_t length)
{
    size_t i = 0;

    while (i < length)
    {
        ssize_t result = write(fd, buffer + i, length - i);

        if (result <= 0)
        {
            return 0;
        }

        i += (size_t)result;
    }

    return 1;
}

void print_text(const char *text)
{
    size_t i = 0;

    while (text[i] != '\0')
    {
        i++;
    }

    write_all(STDOUT_FILENO, text, i);
}

int read_line(char *buffer, size_t capacity)
{
    size_t i = 0;
    char c;

    while (i + 1 < capacity)
    {
        ssize_t result = read(STDIN_FILENO, &c, 1);

        if (result <= 0)
        {
            break;
        }

        if (c == '\n')
        {
            break;
        }

        if (c != '\r')
        {
            buffer[i++] = c;
        }
    }

    buffer[i] = '\0';
    return i > 0;
}

void skip_spaces(const char **s)
{
    while (**s == ' ' || **s == '\t')
    {
        (*s)++;
    }
}

int parse_int(const char **s, int *value)
{
    int sign = 1;
    int result = 0;
    int digit;

    skip_spaces(s);

    if (**s == '-')
    {
        sign = -1;
        (*s)++;
    }
    else if (**s == '+')
    {
        (*s)++;
    }

    if (**s < '0' || **s > '9')
    {
        return 0;
    }

    while (**s >= '0' && **s <= '9')
    {
        digit = **s - '0';

        if (sign > 0 && result > (INT_MAX - digit) / 10)
        {
            return 0;
        }

        if (sign < 0 && result < (INT_MIN + digit) / 10)
        {
            return 0;
        }

        result = result * 10 + sign * digit;
        (*s)++;
    }

    *value = result;
    return 1;
}

int parse_float(const char **s, float *value)
{
    float result = 0.0f;
    float fraction = 0.1f;
    int sign = 1;
    int has_digit = 0;

    skip_spaces(s);

    if (**s == '-')
    {
        sign = -1;
        (*s)++;
    }
    else if (**s == '+')
    {
        (*s)++;
    }

    while (**s >= '0' && **s <= '9')
    {
        result = result * 10.0f + (**s - '0');
        (*s)++;
        has_digit = 1;
    }

    if (**s == '.')
    {
        (*s)++;

        while (**s >= '0' && **s <= '9')
        {
            result += (**s - '0') * fraction;
            fraction *= 0.1f;
            (*s)++;
            has_digit = 1;
        }
    }

    if (!has_digit || result > 1000000.0f)
    {
        return 0;
    }

    *value = result * sign;
    return 1;
}

int only_spaces_remain(const char *s)
{
    skip_spaces(&s);
    return *s == '\0';
}

void print_unsigned(size_t value)
{
    char buffer[32];
    size_t i = 0;

    do
    {
        buffer[i++] = '0' + value % 10;
        value /= 10;
    } while (value > 0);

    while (i > 0)
    {
        write_all(STDOUT_FILENO, &buffer[--i], 1);
    }
}

void print_int(int value)
{
    if (value < 0)
    {
        print_text("-");
        print_unsigned((size_t)(-(value + 1)) + 1);
    }
    else
    {
        print_unsigned((size_t)value);
    }
}

void print_float_value(float value)
{
    size_t integer = (size_t)value;
    size_t fraction = (size_t)((value - integer) * 1000000.0f + 0.5f);
    size_t divisor = 100000;

    print_unsigned(integer);
    print_text(".");

    if (fraction >= 1000000)
    {
        integer++;
        fraction -= 1000000;
    }

    while (divisor > 0)
    {
        print_unsigned(fraction / divisor);
        fraction %= divisor;
        divisor /= 10;
    }
}

int parse_command(const char *line, int *command, int *a, int *b,
                  float *x, float *y)
{
    if (!parse_int(&line, command))
    {
        return 0;
    }

    if (*command == 0)
    {
        return only_spaces_remain(line);
    }

    if (*command == 1)
    {
        return parse_int(&line, a) &&
               parse_int(&line, b) &&
               only_spaces_remain(line);
    }

    if (*command == 2)
    {
        return parse_float(&line, x) &&
               parse_float(&line, y) &&
               only_spaces_remain(line);
    }

    return 0;
}

#endif
