#include "particle_step.h"
#include "particle_runtime.h"

#include "ovl_resident.h"
extern float D_01B007B8;
extern float D_01B007BC;
extern HeapCfg *D_01B00800;
extern HeapMgr D_01B00808;
extern Slot80 D_01B00CC0[];
extern int D_01B012C4;
extern int D_01B012C8;

extern u8 D_006A3930;
extern u8 D_006A3970;
extern u8 D_006A39B0;
extern u8 D_006A3A70;
extern u8 D_006A3AB0;

extern void func_01B01628(void *, int, float, float);

#define SHARED_FN func_01B02518
#define SHARED_S1 D_01B00CC0
#include "shared/func_01B02518_09710.inc.c"
#undef SHARED_FN
#undef SHARED_S1
