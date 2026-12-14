#include "p6_reserve.inc"

extern P6NodeVt D_01B08C10;

void func_01B0A4F8(P6RingInit *a)
{
    P6AttachRing(a, &D_01B08C10);
}

void func_01B0A588(P6Reservation *a)
{
    ReserveRing(a);
}
