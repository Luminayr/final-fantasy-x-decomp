#include "ffx/particle_step.h"
#include "particle_runtime.h"

extern HeapMgr D_01B00808;
extern int D_01B012C0;
extern u8 D_006A3930[];
extern u8 D_006A3970[];
extern u8 D_006A39B0[];
extern u8 D_006A3A70[];
extern u8 D_006A3AB0[];
void func_002DCE38(void *a, void *b, void *c);
int func_01B03970(char *fmt, ...);
extern char D_01B04D18[];

int func_01B029C0(Slot80 *p)
{
    pppSetMatrix(p);
    func_002DCE38(D_006A39B0, D_006A3970, D_006A3930);
    func_002DCE38(D_006A3AB0, D_006A3A70, D_006A39B0);
    D_006A3924 = &D_01B00808;
    return _pppRunPart(p, PARTICLE_STEP_CALLBACKS) == 0;
}

int func_01B02A48(Slot80 *p)
{
    func_01B03970(D_01B04D18, D_01B012C0);
    D_006A3924 = &D_01B00808;
    _pppAllFreePObject(p);
    return 1;
}
