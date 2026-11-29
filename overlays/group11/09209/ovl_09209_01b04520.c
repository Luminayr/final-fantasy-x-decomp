#include "common.h"

extern u8 *D_01B0BD58;
extern void func_01B03BE8(void);
extern void func_01B0ACF8(void *, s32);
extern void func_01B0AE68(void *, s32);
extern s32 func_01B072E8(void (*)(void));
extern void func_01B074B0(s32);

void ovl_09209_01b04520(void)
{
    u8 *base = D_01B0BD58;
    s32 r;

    {
        u8 *p = base + 0x5BE0;
        p[0x82] = 0xFF;
        p[0x81] = 0xFF;
        p[0x80] = 0xFF;
        p[0x83] = 0x80;
        p[0x84] = 0xFF;
        p[0x85] = 0xFF;
        p[0x86] = 0xFF;
        p[0x87] = 0;
        *(s32 *)(p + 0x88) = 0;
        p[0x98] = 0x48;
        p[0x99] = 0;
        func_01B0ACF8(p, 0x18);
    }
    {
        u8 *p = base + 0x5C9C;
        register s32 c __asm__("$5") = 0x14;
        __asm__ volatile("" : "+r"(c));
        *(s32 *)(p + 0) = 0;
        *(s32 *)(p + 4) = 0x50;
        *(s32 *)(p + 8) = c;
        *(s32 *)(p + 12) = 0;
        func_01B0AE68(p, 0x5A);
    }

    *(s32 *)(base + 0x62A4) = 0xC;
    r = func_01B072E8(func_01B03BE8);
    *(s32 *)(base + 0x6270) = r;
    func_01B074B0(r);
}
