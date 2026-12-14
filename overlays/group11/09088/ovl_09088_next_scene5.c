#include "scene.h"

int MsSetChrVisible(int, int);

void func_01B01228(int i, int visible)
{
    MsSetChrVisible(func_01B00BE0(i), visible);
}

void func_01B01258(int visible)
{
    MsSetChrVisible(1, visible);
}
