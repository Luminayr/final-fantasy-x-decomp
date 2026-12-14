#include "p8_particle_setup.h"
/* Overlay 09409 effect initializer (300 B). */

extern u8 g_ovl_buf[];
extern u8 g_ovl_res[];
extern u8 g_ovl_dat_0040[];
extern u8 g_ovl_dat_3d70[];
extern u8 g_ovl_dat_0518[];
extern void *g_ovl_ptr_4440;
extern void *g_ovl_ptr_4444;
extern P8PppMgr g_ovl_mgr;
extern P8PObj g_ovl_ctx;

extern void fn_ovl_36f8(void *, void *, void *, int);
extern void fn_ovl_37d0(void *, void *, int, int, int, void *, float);
extern void fn_ovl_0eb0(int, void *, int);
extern float fn_ovl_0d88(int);
extern void fn_ovl_2f58(void *, void *, void *);
extern P8Task *fn_ovl_3470(P8TaskFn);
extern void fn_ovl_3638(P8Task *);
extern void fn_ovl_0968(P8Task *);

int ovl_09409_09c0(void)
{
    u8 *p = g_ovl_buf;
    P8PppMgr *mgr = &g_ovl_mgr;

    g_ovl_ptr_4440 = p;
    {
        /* DEBT(REG): pin v0 for p + 0x40000 to match original v0/v1 allocation */
        register u8 *q __asm__("$2") = p + 0x40000;
        g_ovl_ptr_4444 = q;
    }
    mgr->cfg = P8ParticleConfig(g_ovl_res, 0);
    fn_ovl_36f8(mgr, g_ovl_dat_0040, g_ovl_ptr_4440, 0x40000);
    fn_ovl_37d0(mgr, &g_ovl_ctx, 0, 0, 40, g_ovl_dat_3d70, 0.07f);
    fn_ovl_0eb0(0, &g_ovl_ctx.trans.v.x, 1);
    g_ovl_ctx.rot.v.y = fn_ovl_0d88(0);
    g_ovl_ctx.trans.v.y -= 3.0f;
    p += 0x100000;
    fn_ovl_2f58(p, g_ovl_res, g_ovl_dat_0518);
    g_ovl_ctx.attachment = p;
    fn_ovl_3638(fn_ovl_3470(fn_ovl_0968));
    return 0;
}
