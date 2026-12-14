#include "particle_runtime.h"

extern float D_01B007B8;
extern float D_01B007BC;
extern HeapCfg *D_01B00800;
extern HeapMgr D_01B00808;
extern Slot80 D_01B00840[];
extern int D_01B012C4;
extern int D_01B012C8;

extern u8 D_006A3930;
extern u8 D_006A3970;
extern u8 D_006A39B0;
extern u8 D_006A3A70;
extern u8 D_006A3AB0;

extern void func_01B01628(void *, void *, float, float);
extern void func_00267530(void *);
extern int func_00267FA0(void *, int);
extern void func_002DCE38(void *, void *, void *);
extern void func_002DD0C0(void *, void *);

int func_01B017B8(Slot80 *p)
{
    float m[4][4];

    if (p - D_01B00840 == 0) {
        func_01B01628(m, (void *)D_01B012C8, D_01B007B8, p->pose.scale[0]);
        func_002DD0C0(&D_006A3930, m);
    } else {
        func_01B01628(m, (void *)D_01B012C4, D_01B007BC, p->pose.scale[0]);
        func_002DD0C0(&D_006A3930, m);
    }
    func_002DCE38(&D_006A39B0, &D_006A3970, &D_006A3930);
    func_002DCE38(&D_006A3AB0, &D_006A3A70, &D_006A39B0);
    D_006A3924 = &D_01B00808;
    if (func_00267FA0(p, 0x30) != 0) {
        D_006A3924 = &D_01B00808;
        func_00267530(p);
        D_006A3924 = &D_01B00808;
        func_00267658(p, 0x1000, D_01B00800->parts[13], 1);
    }
    return 1;
}
