#include "ffx/particle_step.h"
#include "particle_runtime.h"
extern u8 D_006A3930[],D_006A3970[],D_006A39B0[],D_006A3A70[],D_006A3AB0[];
void func_002DCE38(void *,void *,void *);
extern HeapMgr D_01B00478;
extern int D_01B00458;
int func_01B01EB0(char *,...);
extern char D_01B02AB0[];

int func_01B00D28(Slot80 *p)
{
    pppSetMatrix(p);
    func_002DCE38(D_006A39B0, D_006A3970, D_006A3930);
    func_002DCE38(D_006A3AB0, D_006A3A70, D_006A39B0);
    D_006A3924 = &D_01B00478;
    return _pppRunPart(p, PARTICLE_STEP_CALLBACKS) == 0;
}

int func_01B00DB0(Slot80 *p)
{
    func_01B01EB0(D_01B02AB0,D_01B00458);
    D_006A3924 = &D_01B00478;
    _pppAllFreePObject(p);
    return 1;
}
