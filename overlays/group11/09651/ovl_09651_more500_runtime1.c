#include "particle_slot.h"

extern T6_PrOps *D_01B00918[];
extern HeapCfg *D_01B0A8A0[64];
extern HeapMgr D_01B0CBA0;

int func_01B01508(void *target);

void func_01B01660(V6HeapOwner *o)
{
    INIT_PARTICLE_SLOT(o, D_01B0CBA0, func_01B01508, D_01B0A8A0, D_01B00918);
}
