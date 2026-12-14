#include "particle_step.h"
#include "particle_runtime.h"

extern float D_01B00874;
extern HeapCfg *D_01B008A0;
extern HeapMgr D_01B008A8;
extern int D_01B00B20;
extern char D_01B04AA8[];

extern u8 D_006A3930[];
extern u8 D_006A3970[];
extern u8 D_006A39B0[];
extern u8 D_006A3A70[];
extern u8 D_006A3AB0[];

extern void func_01B027D8(char *, ...);
extern void func_002675B0(void *);
extern void func_002DCE38(void *, void *, void *);

int func_01B01E10(Slot80 *p)
{
    func_01B027D8(D_01B04AA8, D_01B00B20);
    D_006A3924 = &D_01B008A8;
    func_00267658(p, 0x1000, D_01B008A0->parts[0], 1);
    p->pose.position.x = -11.0f;
    p->pose.position.y = -80.0f;
    p->pose.position.z = -7.0f;
    p->pose.position.w = 1.0f;
    p->pose.angles[0] = 0;
    p->pose.angles[1] = 0;
    p->pose.angles[2] = 0;
    p->pose.angles[3] = 1;
    p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = 0.127597004f;
    p->pose.scale[3] = 1.0f;
    return 1;
}

int func_01B01ED8(Slot80 *p)
{
    p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = D_01B00874;
    p->pose.scale[3] = 1.0f;
    func_002675B0(p);
    func_002DCE38(D_006A39B0, D_006A3970, D_006A3930);
    func_002DCE38(D_006A3AB0, D_006A3A70, D_006A39B0);
    D_006A3924 = &D_01B008A8;
    return func_00267FA0(p, PARTICLE_STEP_CALLBACKS) == 0;
}
