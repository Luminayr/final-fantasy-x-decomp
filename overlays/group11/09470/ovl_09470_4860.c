#include "common.h"

#include "../../types/Call5C58.h"

typedef struct {
    u8 pad00[0x88];
    void *p88;
    u8 pad8C[0x28];
    u16 hB4;
} Ovl09470Obj;

typedef struct {
    Ovl09470Obj *obj;
} Arg4860;

extern void func_1B05C58(Call5C58 *);

void ovl_09470_4860(Arg4860 *a)
{
    Ovl09470Obj *s0 = a->obj;
    Call5C58 c;

    c.w04 = 1;
    c.p00 = s0->p88;
    func_1B05C58(&c);
    s0->hB4 |= 0x10;
}
