#include "particle_runtime.h"
extern u8 D_006A3930[],D_006A3970[],D_006A39B0[],D_006A3A70[],D_006A3AB0[];
extern HeapMgr D_01B00478;
extern int D_01B00458;
int func_01B01EB0(char *,...);
extern char D_01B02B78[];
extern Slot80 D_01B006B0;

int func_01B018A0(void)
{
    D_006A3924 = &D_01B00478;
    _pppAllFreePObject(&D_01B006B0);
    func_01B01EB0(D_01B02B78,D_01B00458);
    return 1;
}
