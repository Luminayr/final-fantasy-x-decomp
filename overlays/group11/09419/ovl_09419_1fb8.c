#include "particle_runtime.h"

extern HeapCfg *D_01B007E0;
extern HeapMgr D_01B007E8;
extern int D_01B01058;
extern char D_01B040B0[];

extern u8 D_006A3930;
extern u8 D_006A3970;
extern u8 D_006A39B0;
extern u8 D_006A3A70;
extern u8 D_006A3AB0;

extern int func_01B03408(char *, ...);
extern void func_00267530(void *);
extern void func_002675B0(void *);
extern int func_00267FA0(void *, int);
extern void func_002DCE38(void *, void *, void *);

void func_01B01FB8(Slot80 *p)
{
    func_01B03408(D_01B040B0, D_01B01058);
    D_006A3924 = &D_01B007E8;
    func_00267658(p, 0x1000, D_01B007E0->parts[10], 1);
    p->pose.position.x = -1.0f;
    p->pose.position.y = -40.5f;
    p->pose.position.z = 18.0f;
    p->pose.position.w = 1.0f;
    p->pose.angles[0] = 0;
    p->pose.angles[1] = -0xE000;
    p->pose.angles[2] = 0;
    p->pose.angles[3] = 1;
    p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = 0.09249600023f;
    p->pose.scale[3] = 1.0f;
}

int func_01B02088(Slot80 *p)
{
    func_002675B0(p);
    func_002DCE38(&D_006A39B0, &D_006A3970, &D_006A3930);
    func_002DCE38(&D_006A3AB0, &D_006A3A70, &D_006A39B0);
    D_006A3924 = &D_01B007E8;
    if (func_00267FA0(p, 0x30) != 0) {
        D_006A3924 = &D_01B007E8;
        func_00267530(p);
        D_006A3924 = &D_01B007E8;
        func_00267658(p, 0x1000, D_01B007E0->parts[10], 1);
    }
    return 1;
}
