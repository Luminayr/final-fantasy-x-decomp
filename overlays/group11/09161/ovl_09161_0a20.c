#include "p8_particle_setup.h"
/* 09161 effect initializer (672 B). */

typedef struct { int w0; int count; } OvlHdr;
typedef struct { u8 pad00[0x40]; } OvlFade;
typedef struct { u8 pad00[0x64]; float f64; } OvlObj;

extern u8 g_ovl_buf[];
extern u8 g_ovl_res[];
extern u8 g_ovl_dat_0040[];
extern u8 g_ovl_dat_3f88[];
extern u8 g_ovl_dat_0568[];
extern u8 g_ovl_dat_0580[];
extern OvlHdr g_ovl_hdr;
extern void *g_ovl_ptr_5b10;
extern void *g_ovl_ptr_5b14;
extern P8PppMgr g_ovl_mgr;
extern P8PObj g_ovl_ctx[];
extern OvlFade g_ovl_fade[];

extern void fn_ovl_38f0(void *, void *, void *, int);
extern void fn_ovl_10a8(int, void *, int);
extern OvlObj *fn_ovl_39c8(void *, void *, int, int, float, int, void *);
extern void fn_ovl_3150(void *, void *, void *);
extern int fn_ovl_0e58(int);
extern void fn_ovl_44f8(void *, int, int, float, float);
extern void fn_ovl_2ed8(int);
extern P8Task *fn_ovl_3668(P8TaskFn);
extern void fn_ovl_3830(P8Task *);
extern void fn_ovl_09f0(P8Task *);

int ovl_09161_0a20(void)
{
    u8 *p = g_ovl_buf;
    P8PppMgr *mgr = &g_ovl_mgr;
    P8PObj *ctx;
    int n;
    u8 *dat;
    int i;
    int delay = 0;

    g_ovl_ptr_5b14 = p + 0x40000;
    g_ovl_ptr_5b10 = p;
    mgr->cfg = P8ParticleConfig(g_ovl_res, 0);
    fn_ovl_38f0(mgr, g_ovl_dat_0040, g_ovl_ptr_5b10, 0x40000);
    n = g_ovl_hdr.count;
    ctx = g_ovl_ctx;
    dat = (n == 1) ? g_ovl_dat_0580 : g_ovl_dat_0568;
    for (i = 0; i < n; i++) {
        float pos[4];
        OvlObj *obj;
        u8 *q;
        fn_ovl_10a8(i, pos, 0);
        obj = fn_ovl_39c8(mgr, ctx, 1, delay, 0.025f, 0, 0);
        fn_ovl_10a8(i, &ctx->trans.v.x, 5);
        ctx->trans.v.y = pos[1] - 90.0f;
        obj->f64 += obj->f64;
        q = p + ((i << 6) + 0x140000);
        fn_ovl_3150(q, g_ovl_res, dat);
        ctx->attachment = q;
        ctx++;
        fn_ovl_39c8(mgr, ctx, 0, delay + 22, 0.032f, 0, g_ovl_dat_3f88);
        delay += 15;
        fn_ovl_10a8(i, &ctx->trans.v.x, 5);
        ctx->trans.v.y = pos[1] - 6.0f;
        ctx->param.chr = fn_ovl_0e58(i);
        ctx++;
    }
    fn_ovl_44f8(&g_ovl_fade[0], 8, 0, 1.0f, 0.33f);
    fn_ovl_44f8(&g_ovl_fade[1], 16, (g_ovl_hdr.count - 1) * 15 + 46, 0.33f, 1.0f);
    fn_ovl_2ed8(1);
    fn_ovl_3830(fn_ovl_3668(fn_ovl_09f0));
    return 0;
}
