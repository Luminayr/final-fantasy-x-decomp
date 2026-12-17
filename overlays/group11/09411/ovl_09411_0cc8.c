/* 09411 bone position copy helper (84 B, 09411 @ 0x01B00CC8). */

#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad00[0x80];
    u8 b80[0x30];
    u8 bB0[0x20];
    u8 bD0[0x56];
    u8 b126;
} EffObj_09411;

extern int func_01B01430(int);
struct Chr;
extern void func_001089E0(struct Chr *a, s32 b, s32 c, void *d);

void ovl_09411_0cc8(EffObj_09411 *o)
{
    func_001089E0((struct Chr *)func_01B01430(-1), 2, 0, o->b80);
    o->b126 = 2;
    __asm__ volatile("lq       $7, 0(%1)\n"
                     "sq       $7, 0(%0)"
                     :
                     : "r"(o->bD0), "r"(o->bB0)
                     : "$7", "memory");
}
