#include "p6_attach.h"

extern P6NodeVt g_vt_fb80;

void func_01B0FB80(P6RingInit *a)
{
    P6AttachRing(a, &g_vt_fb80);
}
