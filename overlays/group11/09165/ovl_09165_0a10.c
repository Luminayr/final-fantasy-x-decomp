#include "p8_particle_setup.h"
/* 09165 effect initializer (520 B). */

typedef struct { int w0; int count; } OvlHdr;
typedef struct { u8 pad00[0x40]; } OvlFade;

extern u8 g_ovl_buf[];
extern u8 g_ovl_res[];
extern u8 g_ovl_dat_0040[];
extern u8 g_ovl_dat_3eb8[];
extern u8 g_ovl_dat_0568[];
extern OvlHdr g_ovl_dat_05b8;
extern void *g_ovl_ptr_50c0;
extern void *g_ovl_ptr_50c4;
extern P8PppMgr g_ovl_mgr;
extern P8PObj g_ovl_ctx[];
extern OvlFade g_ovl_fade[];

extern void fn_ovl_3820(void *, void *, void *, int);
extern void fn_ovl_38f8(void *, void *, int, int, float, int, void *);
extern void fn_ovl_0fd8(int, void *, int);
extern int fn_ovl_0d88(int);
extern void fn_ovl_3080(void *, void *, void *);
extern void fn_ovl_4428(void *, int, int, float, float);
extern void fn_ovl_2e08(int);
extern P8Task *fn_ovl_3598(P8TaskFn);
extern void fn_ovl_3760(P8Task *);
extern void fn_ovl_09b8(P8Task *);

int ovl_09165_0a10(void)
{
    u8 *p = g_ovl_buf;
    P8PppMgr *mgr = &g_ovl_mgr;
    int i;
    int delay = 0;

    g_ovl_ptr_50c4 = p + 0x40000;
    g_ovl_ptr_50c0 = p;
    mgr->cfg = P8ParticleConfig(g_ovl_res, 0);
    fn_ovl_3820(mgr, g_ovl_dat_0040, g_ovl_ptr_50c0, 0x40000);
    for (i = 0; i < g_ovl_dat_05b8.count; i++) {
        P8PObj *ctx = &g_ovl_ctx[i];
        u8 *q;
        fn_ovl_38f8(mgr, ctx, 0, delay, 0.2f, 20, g_ovl_dat_3eb8);
        delay += 15;
        fn_ovl_0fd8(i, &ctx->trans.v.x, 5);
        ctx->param.chr = fn_ovl_0d88(i);
        q = p + ((i << 6) + 0x140000);
        fn_ovl_3080(q, g_ovl_res, g_ovl_dat_0568);
        ctx->attachment = q;
    }
    fn_ovl_4428(&g_ovl_fade[0], 8, 0, 1.0f, 0.5f);
    fn_ovl_4428(&g_ovl_fade[1], 16, (g_ovl_dat_05b8.count - 1) * 15 + 24, 0.5f, 1.0f);
    fn_ovl_2e08(1);
    fn_ovl_3760(fn_ovl_3598(fn_ovl_09b8));
    /* DEBT(ORDER): keep delay live past loop to match s2/s3 prologue zero-init order. */
    __asm__("" : : "r"(delay));
    return 0;
}
