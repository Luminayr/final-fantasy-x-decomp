#include "particle_runtime.h"
/* Overlay 09709: particle update and cleanup callbacks. */
extern HeapMgr D_01B00658;
extern int D_01B00A90;
extern char D_01B02638[];
void func_002DCE38(void *, void *, void *);
int func_01B02170(char *, ...);

int func_01B01980(Slot80 *p)
{
    func_01B02170(D_01B02638, D_01B00A90);
    D_006A3924 = &D_01B00658;
    _pppAllFreePObject(p);
    return 1;
}
