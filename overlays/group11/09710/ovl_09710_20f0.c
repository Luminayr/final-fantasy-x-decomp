#include "particle_runtime.h"

extern float D_01B007D0;
extern HeapCfg *D_01B00800;
extern HeapMgr D_01B00808;
extern Slot80 D_01B00BC0[];
extern int D_01B012C0;
extern int D_01B012C8;
extern char D_01B04C70[];

extern u8 D_006A3930;
extern u8 D_006A3970;
extern u8 D_006A39B0;
extern u8 D_006A3A70;
extern u8 D_006A3AB0;

extern void func_01B03508(int, int, void *);
extern void func_01B03608(void *, float);
extern void func_01B03698(void *, void *);
extern int func_01B03970(char *, ...);
extern void func_01B04860(void *, float);
extern void func_00267530(void *);
extern int func_00267FA0(void *, int);
extern void func_002DCE08(void *, void *, void *);
extern void func_002DCE38(void *, void *, void *);
extern void func_002DD0B0(void *, void *);
extern void func_002DD0C0(void *, void *);
extern void func_002DD998(void *, void *, float);

int func_01B020F0(Slot80 *p)
{
    func_01B03970(D_01B04C70, D_01B012C0);
    D_006A3924 = &D_01B00808;
    func_00267658(p, 0x1000, D_01B00800->parts[10], 1);
    if (p - D_01B00BC0 == 0) {
        p->pose.position.x = 0.0f;
        p->pose.position.y = 0.0f;
        p->pose.position.z = 2.0f;
        p->pose.position.w = 1.0f;
        p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = 0.01253399998f;
        p->pose.scale[3] = 1.0f;
    } else {
        p->pose.position.x = 0.0f;
        p->pose.position.y = 0.0f;
        p->pose.position.z = -3.000025988f;
        p->pose.position.w = 1.0f;
        p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = 0.003748999909f;
        p->pose.scale[3] = 1.0f;
    }
    p->pose.angles[0] = 0;
    p->pose.angles[1] = 0;
    p->pose.angles[2] = 0;
    p->pose.angles[3] = 1;
    return 1;
}

int func_01B021E8(Slot80 *p)
{
    float m0[4][4];
    float m1[4][4];
    float m2[4][4];
    float v0[4];
    float v1[4];

    if (p - D_01B00BC0 == 0) {
        func_01B03508(D_01B012C8, 0x64, m1);
        func_002DD0B0(v0, m1[1]);
        func_002DD998(v0, v0, -1.0f);
    } else {
        func_01B03508(D_01B012C8, 7, m1);
        func_002DD0B0(v0, m1[0]);
        func_002DD998(v0, v0, -1.0f);
    }
    v0[1] = 0.0f;
    func_01B03698(m0, v0);
    func_002DD0B0(m0[3], m1[3]);
    m0[3][1] = D_01B007D0;
    func_002DCE08(v1, m0, &p->pose.position.x);
    func_002DD0B0(m0[3], v1);
    func_01B04860(m0, 20.0f);
    func_01B03608(m2, p->pose.scale[0]);
    func_002DCE38(m0, m0, m2);
    func_002DD0C0(&D_006A3930, m0);
    func_002DCE38(&D_006A39B0, &D_006A3970, &D_006A3930);
    func_002DCE38(&D_006A3AB0, &D_006A3A70, &D_006A39B0);
    D_006A3924 = &D_01B00808;
    if (func_00267FA0(p, 0x30) != 0) {
        D_006A3924 = &D_01B00808;
        func_00267530(p);
        D_006A3924 = &D_01B00808;
        func_00267658(p, 0x1000, D_01B00800->parts[10], 1);
    }
    return 1;
}
