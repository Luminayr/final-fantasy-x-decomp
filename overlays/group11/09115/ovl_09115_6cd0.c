#include "p6_attach.h"

extern P6NodeVt D_01B02E00;

void func_01B03D98(P6RingInit *a)
{
    P6AttachRing(a, &D_01B02E00);
}
