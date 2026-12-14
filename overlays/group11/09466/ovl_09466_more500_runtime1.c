#include "particle_slot.h"

extern T6_PrOps *D_01B00788[];
extern HeapCfg *D_01B0A710[64];
extern HeapMgr D_01B0CA10;

int func_01B01378(void *target);

void func_01B014D0(V6HeapOwner *o)
{
    INIT_PARTICLE_SLOT(o, D_01B0CA10, func_01B01378, D_01B0A710, D_01B00788);
}
