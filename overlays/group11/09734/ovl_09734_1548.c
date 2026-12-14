#include "particle_runtime.h"
#include "common.h"

extern float D_01B007AC;
extern HeapCfg *D_01B007FC;
extern HeapMgr D_01B00800;
extern void *D_01B00A3C;

extern void func_00108910(void *, s32, void *);

s32 func_01B01548(Slot80 *s0) {
    float f;

    D_006A3924 = &D_01B00800;
    func_00267658(s0, 0x1000, D_01B007FC->parts[1], 1);
    func_00108910(D_01B00A3C, 0x10, &s0->pose.position);
    f = D_01B007AC;
    s0->pose.angles[0] = 0;
    s0->pose.angles[1] = 0;
    s0->pose.angles[2] = 0;
    s0->pose.angles[3] = 1;
    s0->pose.scale[0] = f;
    s0->pose.scale[1] = f;
    s0->pose.scale[2] = f;
    s0->pose.scale[3] = 1.0f;
    return 1;
}
