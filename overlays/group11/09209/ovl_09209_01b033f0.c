#include "common.h"

typedef struct {
    u8 pad00[0xC4];
    float fC4;
    u8 padC8[0x3C];
    void (*fn104)(void);
    u8 pad108[0x1C];
    u16 h124;
    u8 pad126[0xA];
} Item33f0;

typedef struct {
    Item33f0 items[8];
    u8 pad980[0x5300];
    s32 f5C80[4];
    u8 pad5C90[0x5E8];
    float f6278;
    u8 pad627C[0x30];
    s32 idx;
} State33f0;

extern State33f0 *D_01B0BD58;
extern u8 D_01B0BC30[];
extern void func_01B033E8(void);
extern void func_01B07648(void *, void *, s32, s32, s32, s32, float);
extern void func_01B0AE68(void *, s32);

void ovl_09209_01b033f0(void)
{
    State33f0 *s = D_01B0BD58;
    Item33f0 *obj = &s->items[2];
    Item33f0 *cur;
    s32 *p;

    func_01B07648(D_01B0BC30, obj, 2, 0, 0, 0, 0.11f);
    {
        register void (*fn)(void) __asm__("$3") = func_01B033E8;
        register s32 v80 __asm__("$7") = 0x50;
        register s32 v20 __asm__("$8") = 0x14;
        cur = &s->items[s->idx];
        obj->fn104 = fn;
        obj->fC4 = *(volatile float *)&s->f6278;
        p = s->f5C80;
        *(volatile s32 *)&p[0] = 0;
        p[1] = v80;
        p[2] = v20;
        p[3] = 0;
        cur->h124 |= 1;
        func_01B0AE68(p, 0x3C);
    }
}
