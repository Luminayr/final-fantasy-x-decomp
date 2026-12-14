#include "p8_types.h"
#include "screen_projection.h"
#include "common.h"

extern u8 *g_state_ptr;
extern u8 g_sym_1a8[];
extern void g_sym_7680(P8PObj *);

extern float g_fn_67d0(void);
extern void g_fn_b690(void *, void *, s32, s32, s32, s32, float);
extern void g_fn_fd00(void *, s32);

void ovl_09478_01b07730(void)
{
    u8 *base = g_state_ptr;
    P8PObj *p1 = (P8PObj *)(base + 0x850);
    ScreenProjection *p2;
    float s = g_fn_67d0() * 0.0018f;

    g_fn_b690(g_sym_1a8, p1, 7, 0, 0, 0, s);
    p1->on_tick = g_sym_7680;
    p1->mode = 2;

    p2 = (ScreenProjection *)(base + 0x19C0);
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
    g_fn_fd00(p2, 0x3C);
}
