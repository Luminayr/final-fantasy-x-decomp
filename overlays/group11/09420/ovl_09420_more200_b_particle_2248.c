#include "ffx/particle_step.h"
/* Battle-effect overlay 09420: byte-exact C helpers and callbacks. */
#include "particle_runtime.h"

extern HeapMgr D_01B00880;
extern int D_01B01258;
extern char D_01B04538[];

extern u8 D_006A3930[];
extern u8 D_006A3970[];
extern u8 D_006A39B0[];
extern u8 D_006A3A70[];
extern u8 D_006A3AB0[];

void func_002DCE38(void *a, void *b, void *c);

int func_01B03858(char *fmt, ...);

int func_01B02248(Slot80 *p)
{
    pppSetMatrix(p);
    func_002DCE38(D_006A39B0, D_006A3970, D_006A3930);
    func_002DCE38(D_006A3AB0, D_006A3A70, D_006A39B0);
    D_006A3924 = &D_01B00880;
    return _pppRunPart(p, PARTICLE_STEP_CALLBACKS) == 0;
}

int func_01B022D0(Slot80 *p)
{
    func_01B03858(D_01B04538, D_01B01258);
    D_006A3924 = &D_01B00880;
    _pppAllFreePObject(p);
    return 1;
}
