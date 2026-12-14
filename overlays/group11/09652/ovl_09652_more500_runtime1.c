#include "particle_slot.h"

extern T6_PrOps *D_01B00828[];
extern HeapCfg *D_01B0A7B0[64];
extern HeapMgr D_01B0CAB0;

int func_01B01418(void *target);

void func_01B01578(V6HeapOwner *o)
{
    INIT_PARTICLE_SLOT(o, D_01B0CAB0, func_01B01418, D_01B0A7B0, D_01B00828);
}
