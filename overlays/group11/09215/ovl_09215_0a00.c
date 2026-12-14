#include "sequence.h"
#include "p8_particle_setup.h"
/* 09215 effect init (296 B). */

extern u8 g_ovl_buf[];
extern u8 g_ovl_res[];
extern u8 g_ovl_dat_0040[];
extern int g_ovl_6100;
extern Sequence g_ovl_6108;
extern void *g_ovl_ptr_9340;
extern P8PppMgr g_ovl_mgr;
extern void *g_ovl_ptr_9388;
extern void *g_ovl_ptr_938c;

extern void fn_ovl_0b28(P8Task *);
extern void fn_ovl_0b58(P8Task *);
extern void fn_ovl_0fa0(P8Task *);
extern void fn_ovl_1390(int, int);
extern P8Task *fn_ovl_3be8(P8TaskFn);
extern void fn_ovl_3db0(P8Task *);
extern void fn_ovl_3e70(void *, void *, void *, int);
extern void fn_ovl_5c98(void *, int);

int ovl_09215_0a00(void)
{
    u8 *p = g_ovl_buf;
    P8PppMgr *mgr;
    P8Task *t;

    g_ovl_ptr_9388 = p;
    g_ovl_ptr_938c = p + 0x40000;
    g_ovl_ptr_9340 = p + 0x140000;
    fn_ovl_1390(g_ovl_6100, 0);
    mgr = &g_ovl_mgr;
    mgr->cfg = P8ParticleConfig(g_ovl_res, 0);
    fn_ovl_3e70(mgr, g_ovl_dat_0040, g_ovl_ptr_9388, 0x40000);
    g_ovl_6108.motion.done = 1;
    g_ovl_6108.done = 0;
    g_ovl_6108.index = 0;
    g_ovl_6108.delay = 0;
    g_ovl_6108.phase = 0;
    t = fn_ovl_3be8(fn_ovl_0b28);
    t->group = 1;
    fn_ovl_3db0(t);
    fn_ovl_3db0(fn_ovl_3be8(fn_ovl_0b58));
    fn_ovl_5c98(p + 0x160000, 256);
    t = fn_ovl_3be8(fn_ovl_0fa0);
    t->group = 2;
    fn_ovl_3db0(t);
    return 0;
}
