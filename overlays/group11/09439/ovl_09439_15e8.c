/* EE Battle-Effect Overlay: group 0x11, file 09439 (0x01B015E8..0x01B016E8)
 * Load base: 0x01B00000, .text: 0x01B015E8..0x01B016E8 (1 function)
 */
#include "p9_vm.h"
#include "ffx/oef2.h"
#include "scene.h"

extern u8 D_01B00040[];
extern P9Word D_01B00588[];
extern void *D_01B08118;
extern P9Vm D_01B08120;
extern void *D_01B081A4;
extern Oef2Hdr D_01B0DF70;
extern u8 D_01BD3200[];


void func_01B04968(P8PppMgr *, void *, void *, int);
void func_01B017F0(void);
void func_01B07920(P9Vm *, P9Word *);
void func_01B03F50(int);
P8Task *func_01B046E0(P8TaskFn);
void func_01B048A8(P8Task *);

int func_01B015E8(void)
{
    u8 *buf = D_01BD3200;
    P8PppMgr *mgr = &D_01B080D8;
    P8Task *t;

    D_01B0811C = buf + 0x40000;
    D_01B081A4 = buf + 0x140000;
    D_01B081A0 = (SceneWork *)(buf + 0x1A8000);
    D_01B08118 = buf;
    mgr->cfg = op_oef2_a_get(&D_01B0DF70, 8, 0);
    func_01B04968(mgr, D_01B00040, D_01B08118, 0x40000);
    func_01B017F0();
    func_01B07920(&D_01B08120, D_01B00588);
    func_01B03F50(1);
    t = func_01B046E0(func_01B016E8);
    t->group = 1;
    func_01B048A8(t);
    t = func_01B046E0(func_01B01780);
    t->group = 2;
    func_01B048A8(t);
    return 0;
}
