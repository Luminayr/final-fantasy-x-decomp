#include "p6_attach.h"

extern P6NodeVt D_01B08BF0;

void func_01B0A340(P6BufferInit *a)
{
    P6AttachBuffer(a, &D_01B08BF0);
}
