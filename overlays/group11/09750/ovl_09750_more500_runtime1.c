#include "particle_slot.h"

extern T6_PrOps *D_01B005F8[];
extern HeapCfg *D_01B0A580[64];
extern HeapMgr D_01B0C880;

int func_01B011E8(void *target);

void func_01B01340(V6HeapOwner *o)
{
    INIT_PARTICLE_SLOT(o, D_01B0C880, func_01B011E8, D_01B0A580, D_01B005F8);
}
