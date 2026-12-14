#include "particle_step.h"
#include "particle_runtime.h"

extern float D_01B00748;
extern float D_01B00764;
extern HeapMgr D_01B007B8;

extern u8 D_006A3930;
extern u8 D_006A3970;
extern u8 D_006A39B0;
extern u8 D_006A3A70;
extern u8 D_006A3AB0;

extern void func_002675B0(void *);
extern void func_002DCE38(void *, void *, void *);

int func_01B03820(Slot80 *p)
{
    float s;

    s = D_01B00748 * D_01B00764;
    p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = s;
    p->pose.scale[3] = 1.0f;
    func_002675B0(p);
    func_002DCE38(&D_006A39B0, &D_006A3970, &D_006A3930);
    func_002DCE38(&D_006A3AB0, &D_006A3A70, &D_006A39B0);
    {
        HeapMgr *h = &D_01B007B8;
        D_006A3924 = h;
    }
    return func_00267FA0(p, PARTICLE_STEP_CALLBACKS) == 0;
}
