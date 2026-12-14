#include "p6_attach.h"

extern P6NodeVt D_01B02DE0;

void func_01B03BE0(P6BufferInit *a)
{
    P6AttachBuffer(a, &D_01B02DE0);
}
