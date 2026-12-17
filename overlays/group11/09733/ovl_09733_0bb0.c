#include "p9_vm.h"
#include "p8_particle_setup.h"
/* 09733 init, script task, update task, and reset (456 B span / 448 B code, 4 funcs). */

typedef struct {
    u8 pad00[0x390];
    int done;
} OvlWork_09733_0bb0;

extern u8 g_ovl_buf[];
extern u8 g_ovl_res[];
extern u8 g_ovl_dat_0040[];
extern P9Word g_ovl_dat_06c0[];
extern P9Vm g_ovl_script;
extern int g_ovl_arg0;
extern void *g_ovl_ptr_6bd8;
extern void *g_ovl_ptr_6bdc;
extern OvlWork_09733_0bb0 *g_ovl_work;
extern P8PppMgr g_ovl_mgr;

extern void fn_ovl_3ab0(void *, void *, void *, int);
extern void fn_ovl_6a68(P9Vm *, P9Word *);
extern P8Task *fn_ovl_3828(P8TaskFn);
extern void fn_ovl_39f0(P8Task *);
extern int fn_ovl_6a88(P9Vm *);
extern void fn_ovl_0d78(void);
extern void fn_ovl_38a8(void *);
extern int fn_ovl_3c68(void *, void *);
extern void func_001CDDD8(int);

void ovl_09733_0c98(P8Task *task);
void ovl_09733_0d00(P8Task *);
void ovl_09733_0d68(void);

int ovl_09733_0bb0(void)
{
    u8 *p = g_ovl_buf;
    P8PppMgr *mgr = &g_ovl_mgr;
    P8Task *task;

    g_ovl_ptr_6bdc = p + 0x40000;
    g_ovl_ptr_6bd8 = p;
    g_ovl_work = (OvlWork_09733_0bb0 *)(p + 0x140000);
    mgr->cfg = P8ParticleConfig(g_ovl_res, 0);
    fn_ovl_3ab0(mgr, g_ovl_dat_0040, g_ovl_ptr_6bd8, 0x40000);
    ovl_09733_0d68();
    fn_ovl_6a68(&g_ovl_script, g_ovl_dat_06c0);
    task = fn_ovl_3828(ovl_09733_0c98);
    task->group = 1;
    fn_ovl_39f0(task);
    task = fn_ovl_3828(ovl_09733_0d00);
    task->group = 2;
    fn_ovl_39f0(task);
    return 0;
}

void ovl_09733_0c98(P8Task *task)
{
    OvlWork_09733_0bb0 *w = g_ovl_work;

    if (fn_ovl_6a88(&g_ovl_script) == 1) {
        w->done = 1;
        fn_ovl_0d78();
        fn_ovl_38a8(task);
    }
}

void ovl_09733_0d00(P8Task *task)
{
    OvlWork_09733_0bb0 *w = g_ovl_work;

    if (fn_ovl_3c68(&g_ovl_mgr, g_ovl_ptr_6bdc) == 1 && w->done == 1) {
        func_001CDDD8(g_ovl_arg0);
    }
}

void ovl_09733_0d68(void)
{
    g_ovl_work->done = 0;
}
