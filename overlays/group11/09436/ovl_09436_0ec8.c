#include "p9_vm.h"
#include "p8_particle_setup.h"

extern u8 D_01B00040[];
extern P9Word D_01B007A0[];
extern void D_01B00FC8(P8Task *);
extern void D_01B01078(P8Task *);
extern P8PppMgr D_01B09290;
extern void *D_01B092D0;
extern void *D_01B092D4;
extern P9Vm D_01B092D8;
extern void *D_01B09358;
extern void *D_01B0935C;
extern u8 D_01B10360[];
extern u8 D_01BD9FC0[];

extern void func_01B010E0(void);
extern void func_01B04A58(int);
extern P8Task *func_01B051E8(P8TaskFn);
extern void func_01B053B0(P8Task *);
extern void func_01B05470(void *, void *, void *, int);
extern void func_01B08AD8(P9Vm *, P9Word *);

int func_01B00EC8(void)
{
    u8 *p = D_01BD9FC0;
    P8PppMgr *mgr = &D_01B09290;
    P8Task *t;

    D_01B092D0 = 0;
    D_01B092D4 = p + 0x40000;
    D_01B0935C = p + 0x140000;
    D_01B09358 = p + 0x1C0000;
    mgr->cfg = P8ParticleConfig(D_01B10360, 0);
    func_01B05470(mgr, D_01B00040, p, 0x40000);
    func_01B010E0();
    func_01B08AD8(&D_01B092D8, D_01B007A0);
    func_01B04A58(1);
    t = func_01B051E8(D_01B00FC8);
    t->group = 1;
    func_01B053B0(t);
    t = func_01B051E8(D_01B01078);
    t->group = 2;
    func_01B053B0(t);
    return 0;
}
