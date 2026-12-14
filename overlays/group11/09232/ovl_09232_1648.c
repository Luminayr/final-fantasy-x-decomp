#include "particle_step.h"
#include "particle_runtime.h"
#include "common.h"

extern u8 D_006A3930[];
extern u8 D_006A3970[];
extern u8 D_006A39B0[];
extern u8 D_006A3A70[];
extern u8 D_006A3AB0[];
extern float D_01B007AC;
extern HeapMgr D_01B00808;
extern s32 D_01B009C4;

extern void func_002675B0(Slot80 *);
extern void func_002DCE38(void *, void *, void *);

s32 func_01B01648(Slot80 *s1) {
    float f;

    if (D_01B009C4 == 0) {
        return 0;
    }
    f = D_01B007AC;
    s1->pose.scale[3] = 1.0f;
    s1->pose.scale[2] = s1->pose.scale[1] = s1->pose.scale[0] = f;
    func_002675B0(s1);
    func_002DCE38(D_006A39B0, D_006A3970, D_006A3930);
    func_002DCE38(D_006A3AB0, D_006A3A70, D_006A39B0);
    SelectParticleHeap(&D_01B00808);
    return func_00267FA0(s1, PARTICLE_STEP_CALLBACKS) == 0;
}
