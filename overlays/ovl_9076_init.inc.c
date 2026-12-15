#include "p8_particle_setup.h"
/* Shared 09076/09084/09092/09094 effect initializer (268 B, 4 containers). */

typedef struct {
    u8 pad00[0xD0];
    u8 bD0[0x40];
    void *w110;
} OvlCtx;

extern u8 g_ovl_buf[];
extern u8 g_ovl_res[];
extern u8 g_ovl_dat_0040[];
extern u8 g_ovl_dat_3d00[];
extern u8 g_ovl_dat_04c8[];
extern void *g_ovl_ptr_43d0;
extern void *g_ovl_ptr_43d4;
extern P8PppMgr g_ovl_mgr;
extern OvlCtx g_ovl_ctx;

extern void fn_ovl_3688(void *, void *, void *, int);
extern void fn_ovl_3760(void *, void *, int, int, int, void *, float);
extern void fn_ovl_0e40(int, void *, int);
extern void fn_ovl_2ee8(void *, void *, void *);
extern P8Task *fn_ovl_3400(P8TaskFn);
extern void fn_ovl_35c8(P8Task *);
extern void fn_ovl_0918(P8Task *);

int OVL_9076_FUNC(void)
{
    u8 *p = g_ovl_buf;
    /* DEBT(REG): pin s1 for &g_ovl_mgr to match original s1/s2 allocation */
    register P8PppMgr *mgr __asm__("$17") = &g_ovl_mgr;

    g_ovl_ptr_43d0 = p;
    {
        /* DEBT(REG): pin v0 for p + 0x40000 to match original v0/v1 allocation */
        register u8 *q __asm__("$2") = p + 0x40000;
        g_ovl_ptr_43d4 = q;
    }
    mgr->cfg = P8ParticleConfig(g_ovl_res, 0);
    fn_ovl_3688(mgr, g_ovl_dat_0040, g_ovl_ptr_43d0, 0x40000);
    fn_ovl_3760(mgr, &g_ovl_ctx, 0, 0, OVL_9076_ARG4, g_ovl_dat_3d00, OVL_9076_ARG6);
    fn_ovl_0e40(0, g_ovl_ctx.bD0, 5);
    p += 0x140000;
    fn_ovl_2ee8(p, g_ovl_res, g_ovl_dat_04c8);
    g_ovl_ctx.w110 = p;
    fn_ovl_35c8(fn_ovl_3400(fn_ovl_0918));
    return 0;
}
