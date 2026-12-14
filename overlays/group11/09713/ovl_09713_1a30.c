#include "particle_runtime.h"

extern float D_01B0086C;
extern HeapCfg *D_01B008A0;
extern HeapMgr D_01B008A8;
extern int D_01B00B20;
extern u8 D_01B00B40;
extern char D_01B04A48[];

extern u8 D_006A3930[];
extern u8 D_006A3970[];
extern u8 D_006A39B0[];
extern u8 D_006A3A70[];
extern u8 D_006A3AB0[];

extern void func_01B027D8(char *, ...);
extern void func_00267530(void *);
extern void func_002675B0(void *);
extern int func_00267FA0(void *, int);
extern void func_002DCE38(void *, void *, void *);
extern void func_002DD0B0(void *, void *);

int func_01B01A30(Slot80 *p)
{
    func_01B027D8(D_01B04A48, D_01B00B20);
    D_006A3924 = &D_01B008A8;
    func_00267658(p, 0x1000, D_01B008A0->parts[1], 1);
    p->pose.position.x = 0.0f;
    p->pose.position.y = 0.0f;
    p->pose.position.z = 0.0f;
    p->pose.position.w = 1.0f;
    p->pose.angles[0] = 0;
    p->pose.angles[1] = 0;
    p->pose.angles[2] = 0;
    p->pose.angles[3] = 1;
    p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = 0.127597004f;
    p->pose.scale[3] = 1.0f;
    return 1;
}

int func_01B01AE0(Slot80 *p)
{
    p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = D_01B0086C;
    p->pose.scale[3] = 1.0f;
    func_002DD0B0(&p->pose.position.x, &D_01B00B40);
    func_002675B0(p);
    func_002DCE38(D_006A39B0, D_006A3970, D_006A3930);
    func_002DCE38(D_006A3AB0, D_006A3A70, D_006A39B0);
    D_006A3924 = &D_01B008A8;
    if (func_00267FA0(p, 0x30) != 0) {
        D_006A3924 = &D_01B008A8;
        func_00267530(p);
        D_006A3924 = &D_01B008A8;
        func_00267658(p, 0x1000, D_01B008A0->parts[1], 1);
    }
    return 1;
}
