#include "p8_particle_setup.h"
/* 09147 effect initializer (452 B). */

typedef struct { u8 pad00[0x40]; } OvlFade;

extern u8 g_ovl_buf[];
extern u8 g_ovl_res[];
extern u8 g_ovl_dat_0040[];
extern u8 g_ovl_dat_3fb8[];
extern u8 g_ovl_dat_06a8[];
extern void *g_ovl_ptr_4ac0;
extern void *g_ovl_ptr_4ac4;
extern P8PppMgr g_ovl_mgr;
extern P8PObj g_ovl_ctx[];
extern OvlFade g_ovl_fade[];

extern void fn_ovl_3940(void *, void *, void *, int);
extern void fn_ovl_1740(float *);
extern void fn_ovl_3a18(void *, void *, int, int, float, int, void *);
extern void fn_ovl_31a0(void *, void *, void *);
extern void fn_ovl_4548(void *, int, int, float, float);
extern void fn_ovl_2f28(int);
extern P8Task *fn_ovl_36b8(P8TaskFn);
extern void fn_ovl_3880(P8Task *);
extern void fn_ovl_0b18(P8Task *);

int ovl_09147_0b70(void)
{
    u8 *p = g_ovl_buf;
    u8 *res = g_ovl_res;
    P8PppMgr *mgr = &g_ovl_mgr;
    P8PObj *ctx;
    float pos[4];

    g_ovl_ptr_4ac0 = p;
    g_ovl_ptr_4ac4 = p + 0x40000;
    mgr->cfg = P8ParticleConfig(res, 0);
    fn_ovl_3940(mgr, g_ovl_dat_0040, g_ovl_ptr_4ac0, 0x40000);
    fn_ovl_1740(pos);
    ctx = g_ovl_ctx;
    fn_ovl_3a18(mgr, ctx, 0, 0, 0.27f, 30, g_ovl_dat_3fb8);
    ctx->trans.v.x = pos[0];
    ctx->trans.v.y = pos[1];
    ctx->trans.v.z = pos[2];
    p += 0x140000;
    fn_ovl_31a0(p, res, g_ovl_dat_06a8);
    ctx->attachment = p;
    ctx++;
    fn_ovl_3a18(mgr, ctx, 1, 0, 0.27f, 0, 0);
    ctx->trans.v.x = pos[0];
    ctx->trans.v.y = pos[1];
    ctx->trans.v.z = pos[2];
    fn_ovl_4548(&g_ovl_fade[0], 8, 0, 1.0f, 1.5f);
    fn_ovl_4548(&g_ovl_fade[1], 16, 80, 1.5f, 1.0f);
    fn_ovl_2f28(1);
    fn_ovl_3880(fn_ovl_36b8(fn_ovl_0b18));
    return 0;
}
