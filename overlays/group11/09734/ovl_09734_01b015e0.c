#include "particle_runtime.h"
#include "ffx/particle_step.h"
#include "common.h"

extern int D_01B009B4;
extern float D_01B007AC;
extern u8 D_006A3930[];
extern u8 D_006A3970[];
extern u8 D_006A39B0[];
extern u8 D_006A3A70[];
extern u8 D_006A3AB0[];
extern HeapMgr D_01B00800;

extern void func_002DCE38(void *, void *, void *);

int func_01B015E0(Slot80 *s1)
{
    if (D_01B009B4 == 0) {
        return 0;
    }
    {
        float f = D_01B007AC;
        s1->pose.scale[3] = 1.0f;
        s1->pose.scale[0] = f;
        s1->pose.scale[1] = f;
        s1->pose.scale[2] = f;
    }
    pppSetMatrix(s1);
    func_002DCE38(D_006A39B0, D_006A3970, D_006A3930);
    func_002DCE38(D_006A3AB0, D_006A3A70, D_006A39B0);
    D_006A3924 = &D_01B00800;
    return _pppRunPart(s1, PARTICLE_STEP_CALLBACKS) == 0;
}
