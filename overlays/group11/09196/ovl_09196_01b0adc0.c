#include "p6_attach.h"

extern P6NodeVt D_01B05D30;

void func_01B0ADC0(P6BufferInit *a)
{
    P6AttachBuffer(a, &D_01B05D30);
}
