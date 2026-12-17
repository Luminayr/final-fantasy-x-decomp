#include "particle_step.h"
#include "particle_runtime.h"

#include "ovl_resident.h"
extern HeapCfg *D_01B007B0;
extern HeapMgr D_01B007B8;
extern u8 D_01B00A30;
extern int D_01B00AA4;
extern float D_01B00AB0[4];

extern u8 D_006A3930;
extern u8 D_006A3970;
extern u8 D_006A39B0;
extern u8 D_006A3A70;
extern u8 D_006A3AB0;

extern void func_01B05610(void *, int, int, int, float, float);

#define SHARED_FN func_01B03E90
#include "shared/func_01B03E90_09487.inc.c"
#undef SHARED_FN
