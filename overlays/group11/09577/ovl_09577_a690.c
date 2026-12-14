#include "p6_attach.h"

extern P6NodeVt D_01B05A80;

void func_01B0A690(P6BufferInit *a)
{
    P6AttachBuffer(a, &D_01B05A80);
}
