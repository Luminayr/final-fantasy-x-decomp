#include "ffx/particle_step.h"
#include "particle_runtime.h"

extern HeapMgr D_01B003E0;
extern u8 D_006A3930[];
extern u8 D_006A3970[];
extern u8 D_006A39B0[];
extern u8 D_006A3A70[];
extern u8 D_006A3AB0[];
void func_002DCE38(void *a, void *b, void *c);
extern char D_01B02300[];
extern int D_01B00490;
int func_01B010B8(char *fmt, ...);

int func_01B008C8(Slot80 *p)
{
    pppSetMatrix(p);
    func_002DCE38(D_006A39B0, D_006A3970, D_006A3930);
    func_002DCE38(D_006A3AB0, D_006A3A70, D_006A39B0);
    D_006A3924 = &D_01B003E0;
    return _pppRunPart(p, PARTICLE_STEP_CALLBACKS) == 0;
}

int func_01B00950(Slot80 *p)
{
    func_01B010B8(D_01B02300, D_01B00490);
    D_006A3924 = &D_01B003E0;
    _pppAllFreePObject(p);
    return 1;
}
