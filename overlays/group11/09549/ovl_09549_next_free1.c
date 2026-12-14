#include "particle_runtime.h"
extern u8 D_006A3930[],D_006A3970[],D_006A39B0[],D_006A3A70[],D_006A3AB0[];
extern HeapMgr D_01B004C0;
extern int D_01B051A4;
int func_01B063F0(char *,...);

extern Slot80 D_01B004F0,D_01B00570;
extern char D_01B07020[],D_01B07050[];

int func_01B05990(void)
{
    D_006A3924 = &D_01B004C0;
    _pppAllFreePObject(&D_01B00570);
    func_01B063F0(D_01B07050,D_01B051A4);
    return 1;
}
