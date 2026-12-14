#include "particle_step.h"
#include "particle_runtime.h"
#include "common.h"

extern u8 D_006A3930[];
extern u8 D_006A3970[];
extern u8 D_006A39B0[];
extern u8 D_006A3A70[];
extern u8 D_006A3AB0[];
extern HeapMgr D_01B00878;
extern u8 D_01B00BB0[];

extern void func_01B04148(void *, float);
extern void func_002DD0C0(void *, void *);
extern void func_002DCE38(void *, void *, void *);

s32 func_01B01FE0(Slot80 *s2) {
    func_01B04148(D_01B00BB0, 208.333333f);
    func_002DD0C0(D_006A3930, D_01B00BB0);
    func_002DCE38(D_006A39B0, D_006A3970, D_006A3930);
    func_002DCE38(D_006A3AB0, D_006A3A70, D_006A39B0);
    SelectParticleHeap(&D_01B00878);
    return func_00267FA0(s2, PARTICLE_STEP_CALLBACKS) == 0;
}
