#include "p6_attach.h"

extern P6NodeVt g_vt_f9c8;

void func_01B0F9C8(P6BufferInit *a)
{
    P6AttachBuffer(a, &g_vt_f9c8);
}
