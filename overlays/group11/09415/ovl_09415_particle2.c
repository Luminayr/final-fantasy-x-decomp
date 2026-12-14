#include "ffx/particle_step.h"
#include "particle_runtime.h"
extern u8 D_006A3930[],D_006A3970[],D_006A39B0[],D_006A3A70[],D_006A3AB0[];
void func_002DCE38(void *,void *,void *);
extern HeapMgr D_01B005B8;
extern int D_01B00594;
int func_01B01CA8(char *,...);
extern char D_01B02940[];

int func_01B01638(Slot80 *p)
{
    pppSetMatrix(p);
    func_002DCE38(D_006A39B0, D_006A3970, D_006A3930);
    func_002DCE38(D_006A3AB0, D_006A3A70, D_006A39B0);
    D_006A3924 = &D_01B005B8;
    return _pppRunPart(p, PARTICLE_STEP_CALLBACKS) == 0;
}

int func_01B016C0(Slot80 *p)
{
    D_006A3924 = &D_01B005B8;
    _pppAllFreePObject(p);
    func_01B01CA8(D_01B02940,D_01B00594);
    return 1;
}
