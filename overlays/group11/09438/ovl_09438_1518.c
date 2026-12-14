#include "p9_vm.h"
#include "scene.h"

extern u8 D_01B00040[];
extern P9Word D_01B00458[];
extern void D_01B01648(P8Task *);
extern void D_01B016F0(P8Task *);
extern void *D_01B08FD0;
extern P9Vm D_01B08FD8;
extern void *D_01B0905C;
extern void *D_01B09060;
extern u8 D_01B0F660[];
extern u8 D_01B84980[];

extern void *func_002B49A0(void *, int, int);
extern void func_01B01760(void);
extern void func_01B04578(int);
extern void func_01B04F90(P8PppMgr *, void *, void *, int);
extern void func_01B085F8(P9Vm *, P9Word *);
extern void func_01B08888(void *, int);

int ovl_09438_1518(void)
{
    /* DEBT(REG): Without $16 for the manager, gcc swaps it with the arena base in $17. */
    register P8PppMgr *mgr __asm__("$16") = &D_01B08F90;
    u8 *p = D_01B84980;
    P8Task *t;

    D_01B08FD0 = p;
    D_01B08FD4 = p + 0x40000;
    D_01B09060 = p + 0x140000;
    D_01B0905C = p + 0x180000;
    D_01B09058 = (SceneWork *)(p + 0x1F8000);
    mgr->cfg = func_002B49A0(D_01B0F660, 8, 0);
    func_01B04F90(mgr, D_01B00040, D_01B08FD0, 0x40000);
    func_01B01760();
    func_01B085F8(&D_01B08FD8, D_01B00458);
    func_01B04578(1);
    t = func_01B04D08(D_01B01648);
    t->group = 1;
    func_01B04ED0(t);
    func_01B08888(p + 0x1E8000, 0x200);
    t = func_01B04D08(D_01B016F0);
    t->group = 2;
    func_01B04ED0(t);
    return 0;
}
