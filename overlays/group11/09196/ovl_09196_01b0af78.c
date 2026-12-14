#include "p6_attach.h"

extern P6NodeVt D_01B05D50;

void func_01B0AF78(P6RingInit *a)
{
    P6AttachRing(a, &D_01B05D50);
}
