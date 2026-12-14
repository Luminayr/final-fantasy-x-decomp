#include "model_node.h"

typedef struct {
    CharacterDraw *obj;
    int count;
    u16 val;
} Arg5DE0;

void func_01B05DE0(Arg5DE0 *a0)
{
    CharacterDraw *o = a0->obj;
    float cnt = (float)a0->count;
    float one = 1.0f;
    u32 flags;
    u16 val;

    flags = o->flags;
    o->progress = one;
    flags |= 8;
    /* DEBT(ORDER): Finish setting bit 3 before loading the message value. */
    __asm__("" : "+r"(flags));
    one = one / cnt;
    val = a0->val;
    o->flags = flags;
    /* DEBT(ORDER): Store the flags before writing the new value and step. */
    __asm__("" : : "m"(o->flags));
    o->hA8 = val;
    o->step = one;
}
