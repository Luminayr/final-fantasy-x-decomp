#include "vu0.h"

extern u8 *g_state_ptr;
extern u8 g_sym_6e90[];

extern void g_fn_a560(s32, void *, void *);
extern void *g_fn_b330(void *);
extern void g_fn_b4f8(void *);

void ovl_09478_01b072a8(void)
{
    u8 *base = g_state_ptr;
    u8 *p_c80;
    void *p;

    *(s32 *)(base + 0x1B0C) = 0;
    *(s32 *)(base + 0x1B10) = 0;
    *(float *)(base + 0x1B14) = 0.15707963705062866f;
    *(s32 *)(base + 0x1B18) = 15;
    *(s32 *)(base + 0x1B1C) = 48;

    p_c80 = base + 0xC80;
    MMI_COPY_LQ_A3(p_c80, base + 0xC60);
    MMI_COPY_SQ_A3(p_c80);

    *(float *)(base + 0xC88) = -1.5707963705062866f;
    *(float *)(base + 0xC94) -= 15.0f;
    g_fn_a560(0, base + 0xC20, p_c80);

    p = g_fn_b330(g_sym_6e90);
    *(void **)(base + 0x1B00) = p;
    g_fn_b4f8(p);
}
