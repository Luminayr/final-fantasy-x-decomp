#include "common.h"

typedef struct {
    u8 pad00[0x94];
    float f94;
    float f98;
    u8 pad9C[0x08];
    u16 fA4;
    u16 fA6;
    u16 fA8;
} Obj5DE0;

typedef struct {
    Obj5DE0 *obj;
    int count;
    u16 val;
} Arg5DE0;

void func_01B05DE0(Arg5DE0 *a0)
{
    Obj5DE0 *o = a0->obj;
    float cnt = (float)a0->count;
    float one = 1.0f;
    u32 flags;
    u16 val;

    flags = o->fA4;
    o->f94 = one;
    flags |= 8;
    __asm__("" : "+r"(flags));
    one = one / cnt;
    val = a0->val;
    o->fA4 = flags;
    __asm__("" : : "m"(o->fA4));
    o->fA8 = val;
    o->f98 = one;
}
