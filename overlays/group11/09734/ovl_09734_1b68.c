#include "ffx/particle_step.h"
/* Overlay 9250: particle and scene helpers. */
#include "timed_effect.h"
#include "particle_runtime.h"
#include "ovl_globals.h"

extern HeapMgr D_01B00560;


void func_002DCE38(void *a, void *b, void *c);


int func_01B011C8(Slot80 *p)
{
    pppSetMatrix(p);
    func_002DCE38(D_006A39B0, D_006A3970, D_006A3930);
    func_002DCE38(D_006A3AB0, D_006A3A70, D_006A39B0);
    D_006A3924 = &D_01B00560;
    return _pppRunPart(p, PARTICLE_STEP_CALLBACKS) == 0;
}
