#include "particle_step.h"
#include "particle_runtime.h"
#include "ovl_resident.h"
#include "ovl_globals.h"
extern HeapMgr D_01B007B8;

int ovl_09730_43a0(Slot80 *a0)
{
    func_002675B0(a0);
    func_002DCE38(D_006A39B0, D_006A3970, D_006A3930);
    func_002DCE38(D_006A3AB0, D_006A3A70, D_006A39B0);
    SelectParticleHeap(&D_01B007B8);
    return func_00267FA0(a0, PARTICLE_STEP_CALLBACKS) == 0;
}
