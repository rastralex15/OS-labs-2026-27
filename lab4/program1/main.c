#include "contracts.h"
#include "console.h"

int main(void)
{
    char line[INPUT_CAPACITY];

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

        if (command == 1)
        {
            if (a <= 0 || b <= 0)
            {
                print_text("Аргументы должны быть положительными\n");
                continue;
            }

            print_text("НОД = ");
            print_int(gcd(a, b));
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
            print_float_value(area(x, y));
            print_text("\n");
        }
    }

    return 0;
}
