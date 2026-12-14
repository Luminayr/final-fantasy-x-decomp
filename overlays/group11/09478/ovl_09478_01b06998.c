#include "p8_types.h"
#include "screen_projection.h"
#include "common.h"

extern u8 *g_state_ptr;
extern u8 g_sym_1a8[];
extern void g_sym_6908(P8PObj *);

extern float g_fn_67d0(void);
extern void g_fn_b690(void *, void *, s32, s32, s32, s32, float);
extern void g_fn_9210(s32, s32, s32, void *);
extern void g_fn_fd00(void *, s32);

void ovl_09478_01b06998(void)
{
    u8 *base = g_state_ptr;
    P8PObj *p1 = (P8PObj *)(base + 0x980);
    ScreenProjection *p2;
    float s = g_fn_67d0() * 0.0022f;

    g_fn_b690(g_sym_1a8, p1, 8, 0, 0, 0, s);
    {
        u32 two = 2;
        /* DEBT(REG): Hold the tick callback in v1 while storing the mode. */
        register P8PObjFn fn __asm__("$3") = g_sym_6908;
        p1->mode = two;
        p1->on_tick = fn;
    }

    p1 = (P8PObj *)(base + 0x130);
    g_fn_b690(g_sym_1a8, p1, 1, 0, 0, 0, 0.005f);
    p1->rot.v.y = *(float *)(base + 0x1B08);
    g_fn_9210(-1, 0x73, 0, base + 0x200);

    p2 = (ScreenProjection *)(base + 0x1880);
    p2->rgba[0] = 0x80;
    p2->rgba[1] = 0x80;
    p2->rgba[2] = 0x80;
    p2->rgba[3] = 0x30;
    p2->mode = 4;
    p2->target = 0;
    p2->w110 = 0;
    p2->params[0] = 0.025f;
    p2->params[1] = 0.025f;
    p2->params[2] = 0.025f;
    g_fn_fd00(p2, 0x50);
}
