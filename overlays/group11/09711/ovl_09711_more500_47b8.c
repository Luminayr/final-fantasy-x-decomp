#include "common.h"

float func_01B047B8(int a, int b)
{
    if (a <= 0) {
        return 1.0f;
    }
    if (a >= b) {
        return 0.0f;
    }
    return (float)(b - a) / (float)b;
}
