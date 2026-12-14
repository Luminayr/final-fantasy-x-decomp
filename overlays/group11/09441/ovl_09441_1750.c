#include "p9_vm.h"
#include "ffx/oef2.h"
#include "scene.h"

extern u8 D_01B00040[];
extern P9Word D_01B005B0[];
extern void *D_01B09320;
extern void *D_01B09324;
extern P9Vm D_01B09328;
extern void *D_01B093AC;
extern Oef2Hdr D_01B10250;
extern u8 D_01C01380[];

void func_01B05B70(void *, void *, void *, int);
void func_01B01958(void);
void func_01B08B28(P9Vm *, P9Word *);
void func_01B05158(int);

int func_01B01750(void)
{
    u8 *buf = D_01C01380;
    P8PppMgr *mgr = &D_01B092E0;
    P8Task *t;

    D_01B09324 = buf + 0x40000;
    D_01B093AC = buf + 0x140000;
    D_01B093A8 = (SceneWork *)(buf + 0x1A8000);
    D_01B09320 = buf;
    mgr->cfg = op_oef2_a_get(&D_01B10250, 8, 0);
    func_01B05B70(mgr, D_01B00040, D_01B09320, 0x40000);
    func_01B01958();
    func_01B08B28(&D_01B09328, D_01B005B0);
    func_01B05158(1);
    t = func_01B058E8(func_01B01850);
    t->group = 1;
    func_01B05AB0(t);
    t = func_01B058E8(func_01B018E8);
    t->group = 2;
    func_01B05AB0(t);
    return 0;
}
