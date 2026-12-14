#include "p6_reserve.inc"
#include "p6_consume.h"

void func_01B0A928(P6Reservation *a)
{
    ReserveRing(a);
}

void func_01B0AA58(P6Consume *arg)
{
    ConsumeRingSegments(arg);
}
