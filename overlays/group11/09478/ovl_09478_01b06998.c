#include "common.h"

extern u8 *g_state_ptr;
extern u8 g_sym_1a8[];
extern u8 g_sym_6908[];

extern float g_fn_67d0(void);
extern void g_fn_b690(void *, void *, s32, s32, s32, s32, float);
extern void g_fn_9210(s32, s32, s32, void *);
extern void g_fn_fd00(void *, s32);

void ovl_09478_01b06998(void)
{
    u8 *base = g_state_ptr;
    u8 *p1 = base + 0x980;
    u8 *p2;
    float s = g_fn_67d0() * 0.0022f;

    g_fn_b690(g_sym_1a8, p1, 8, 0, 0, 0, s);
    {
        register u32 two __asm__("$2") = 2;
        register void *fn __asm__("$3") = g_sym_6908;
        *(u8 *)(p1 + 0x126) = two;
        *(void **)(p1 + 0x104) = fn;
    }

    p1 = base + 0x130;
    g_fn_b690(g_sym_1a8, p1, 1, 0, 0, 0, 0.005f);
    *(float *)(p1 + 0xC4) = *(float *)(base + 0x1B08);
    g_fn_9210(-1, 0x73, 0, base + 0x200);

    p2 = base + 0x1880;
    *(u8 *)(p2 + 0xF0) = 0x80;
    *(u8 *)(p2 + 0xF1) = 0x80;
    *(u8 *)(p2 + 0xF2) = 0x80;
    *(u8 *)(p2 + 0xF3) = 0x30;
    *(s16 *)(p2 + 0x124) = 4;
    *(s32 *)(p2 + 0x120) = 0;
    *(s32 *)(p2 + 0x110) = 0;
    *(float *)(p2 + 0xF8) = 0.025f;
    *(float *)(p2 + 0xFC) = 0.025f;
    *(float *)(p2 + 0x100) = 0.025f;
    g_fn_fd00(p2, 0x50);
}
