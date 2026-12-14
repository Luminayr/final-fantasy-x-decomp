#include "scene.h"

float Ch_GetFixHeight(struct Chr *);
float func_001109E0(struct Chr *);

float func_01B00F20(int i)
{
    return Ch_GetFixHeight(func_01B00C08(i));
}

float func_01B00F48(int i)
{
    return func_001109E0(func_01B00C08(i));
}
