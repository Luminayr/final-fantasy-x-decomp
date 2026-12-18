#include "particle_step.h"
#include "particle_runtime.h"
#include "common.h"
#include "ovl_resident.h"
#include "ovl_globals.h"

extern HeapMgr D_01B00808;


s32 func_01B01BF8(Slot80 *s1) {
    func_002675B0(s1);
    func_002DCE38(D_006A39B0, D_006A3970, D_006A3930);
    func_002DCE38(D_006A3AB0, D_006A3A70, D_006A39B0);
    SelectParticleHeap(&D_01B00808);
    return func_00267FA0(s1, PARTICLE_STEP_CALLBACKS) == 0;
}
