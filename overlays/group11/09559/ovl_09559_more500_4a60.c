#include "common.h"

float func_01B04A60(int a, int b)
{
    if (a <= 0) {
        return 0.0f;
    }
    if (a >= b) {
        return 1.0f;
    }
    return (float)a / (float)b;
}
