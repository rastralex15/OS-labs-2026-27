#include "contracts.h"

// алгоритм Евклида
int gcd(int a, int b)
{
    while (b != 0)
    {
        int remainder = a % b;
        a = b;
        b = remainder;
    }

    return a;
}

// площадь прямоугольника
float area(float a, float b)
{
    return a * b;
}
