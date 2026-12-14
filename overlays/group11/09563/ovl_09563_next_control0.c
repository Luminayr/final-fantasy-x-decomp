#include "common.h"

extern u16 D_01B07000[], D_01B07008[], D_01B07010[];

u16 func_01B01968(int i)
{
    return D_01B07000[i];
}

u16 func_01B01980(int i)
{
    return D_01B07008[i];
}

u16 func_01B01998(int i)
{
    return D_01B07010[i];
}
