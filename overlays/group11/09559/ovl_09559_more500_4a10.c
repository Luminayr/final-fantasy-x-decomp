#include "common.h"

float func_01B04A10(int a, int b)
{
    if (a <= 0) {
        return 1.0f;
    }
    if (a >= b) {
        return 0.0f;
    }
    return (float)(b - a) / (float)b;
}
