#include "particle_step.h"
#include "particle_runtime.h"

#include "ovl_resident.h"
extern float D_01B007B8;
extern float D_01B007BC;
extern HeapCfg *D_01B00800;
extern HeapMgr D_01B00808;
extern Slot80 D_01B01140[];
extern int D_01B012C0;
extern int D_01B012C4;
extern int D_01B012C8;
extern char D_01B04D60[];

extern u8 D_006A3930;
extern u8 D_006A3970;
extern u8 D_006A39B0;
extern u8 D_006A3A70;
extern u8 D_006A3AB0;

extern void func_01B01628(void *, int, float, float);
extern int func_01B03970(char *, ...);

int func_01B02CD0(Slot80 *p)
{
    func_01B03970(D_01B04D60, D_01B012C0);
    D_006A3924 = &D_01B00808;
    func_00267658(p, 0x1000, D_01B00800->parts[13], 1);
    p->pose.position.x = 0.0f;
    p->pose.position.y = 0.0f;
    p->pose.position.z = 0.0f;
    p->pose.position.w = 1.0f;
    p->pose.angles[0] = 0;
    p->pose.angles[1] = 0;
    p->pose.angles[2] = 0;
    p->pose.angles[3] = 1;
    p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = 0.07624399662f;
    p->pose.scale[3] = 1.0f;
    return 1;
}

#define SHARED_FN func_01B02D80
#define SHARED_S1 D_01B01140
#include "shared/func_01B02518_09710.inc.c"
#undef SHARED_FN
#undef SHARED_S1
