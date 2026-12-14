#include "ffx/particle_step.h"
/* Overlay 9250: particle and scene helpers. */
#include "timed_effect.h"
#include "particle_runtime.h"

extern HeapMgr D_01B00560;

extern u8 D_006A3930[];
extern u8 D_006A3970[];
extern u8 D_006A39B0[];
extern u8 D_006A3A70[];
extern u8 D_006A3AB0[];

void func_002DCE38(void *a, void *b, void *c);

extern int D_01B00850;
extern char D_01B02AC0[],D_01B02AE8[],D_01B02B18[];
int func_01B01E48(char *,...);

int func_01B015D0(Slot80 *p)
{
    pppSetMatrix(p);
    func_002DCE38(D_006A39B0, D_006A3970, D_006A3930);
    func_002DCE38(D_006A3AB0, D_006A3A70, D_006A39B0);
    D_006A3924 = &D_01B00560;
    return _pppRunPart(p, PARTICLE_STEP_CALLBACKS) == 0;
}

int func_01B01658(Slot80 *p)
{
    func_01B01E48(D_01B02B18, D_01B00850);
    D_006A3924 = &D_01B00560;
    _pppAllFreePObject(p);
    return 1;
}
