#include "ffx/particle_step.h"
/* Battle-effect overlay 09533: byte-exact C helpers and callbacks. */
#include "particle_runtime.h"

extern HeapMgr D_01B006D0;
extern int D_01B00E60;
extern char D_01B03848[];

extern u8 D_006A3930[];
extern u8 D_006A3970[];
extern u8 D_006A39B0[];
extern u8 D_006A3A70[];
extern u8 D_006A3AB0[];

void func_002DCE38(void *a, void *b, void *c);

int func_01B02BC0(char *fmt, ...);

int func_01B02178(Slot80 *p)
{
    pppSetMatrix(p);
    func_002DCE38(D_006A39B0, D_006A3970, D_006A3930);
    func_002DCE38(D_006A3AB0, D_006A3A70, D_006A39B0);
    D_006A3924 = &D_01B006D0;
    return _pppRunPart(p, PARTICLE_STEP_CALLBACKS) == 0;
}

int func_01B02200(Slot80 *p)
{
    func_01B02BC0(D_01B03848, D_01B00E60);
    D_006A3924 = &D_01B006D0;
    _pppAllFreePObject(p);
    return 1;
}
