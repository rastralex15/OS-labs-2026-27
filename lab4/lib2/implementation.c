#include "contracts.h"

// наивный перебор общих делителей
int gcd(int a, int b)
{
    int candidate = (a < b) ? a : b;

    while (candidate > 1)
    {
        if (a % candidate == 0 && b % candidate == 0)
        {
            return candidate;
        }

        --candidate;
    }

    return 1;
}

// площадь прямоугольного треугольника
float area(float a, float b)
{
    return (a * b) / 2.0f;
}
