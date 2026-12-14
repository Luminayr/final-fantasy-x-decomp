#include "particle_step.h"
#include "particle_runtime.h"

extern HeapCfg *D_01B007E0;
extern HeapMgr D_01B007E8;
extern int D_01B01058;
extern char D_01B041F8[];

extern u8 D_006A3930;
extern u8 D_006A3970;
extern u8 D_006A39B0;
extern u8 D_006A3A70;
extern u8 D_006A3AB0;

extern int func_01B03408(char *, ...);
extern int func_0014AA50(int);
extern void func_002675B0(void *);
extern void func_002DCE38(void *, void *, void *);

void func_01B02D30(Slot80 *p)
{
    func_01B03408(D_01B041F8, D_01B01058);
    D_006A3924 = &D_01B007E8;
    func_00267658(p, 0x1000, D_01B007E0->parts[8], 1);
    p->pose.position.x = -7.0f;
    p->pose.position.y = -10.5f;
    p->pose.position.z = -31.0f;
    p->pose.position.w = 1.0f;
    p->pose.angles[0] = 0;
    p->pose.angles[1] = 0x7E00;
    p->pose.angles[2] = 0;
    p->pose.angles[3] = 1;
    p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = 0.07049600035f;
    p->pose.scale[3] = 1.0f;
}

int func_01B02DF8(Slot80 *p)
{
    func_002675B0(p);
    func_002DCE38(&D_006A39B0, &D_006A3970, &D_006A3930);
    func_002DCE38(&D_006A3AB0, &D_006A3A70, &D_006A39B0);
    D_006A3924 = &D_01B007E8;
    if (func_00267FA0(p, PARTICLE_STEP_CALLBACKS) != 0) {
        return 0;
    }
    return func_0014AA50(1) == 0;
}
