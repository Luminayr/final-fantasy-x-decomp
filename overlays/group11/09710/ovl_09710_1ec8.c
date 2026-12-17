#include "particle_step.h"
#include "particle_runtime.h"

#include "ovl_resident.h"
extern float D_01B007D0;
extern HeapCfg *D_01B00800;
extern HeapMgr D_01B00808;
extern int D_01B012C0;
extern int D_01B012C8;
extern char D_01B04C40[];

extern u8 D_006A3930;
extern u8 D_006A3970;
extern u8 D_006A39B0;
extern u8 D_006A3A70;
extern u8 D_006A3AB0;

extern void func_01B03508(int, int, void *);
extern void func_01B03608(void *, float);
extern void func_01B03698(void *, void *);
extern int func_01B03970(char *, ...);
extern void func_01B04860(void *, float);

int func_01B01EC8(Slot80 *p)
{
    func_01B03970(D_01B04C40, D_01B012C0);
    D_006A3924 = &D_01B00808;
    func_00267658(p, 0x1000, D_01B00800->parts[4], 1);
    p->pose.position.x = 0.0f;
    p->pose.position.y = 0.0f;
    p->pose.position.z = 0.0f;
    p->pose.position.w = 1.0f;
    p->pose.angles[0] = 0;
    p->pose.angles[1] = 0;
    p->pose.angles[2] = 0;
    p->pose.angles[3] = 1;
    p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = 0.2059500068f;
    p->pose.scale[3] = 1.0f;
    return 1;
}

#define SHARED_FN func_01B01F78
#define SHARED_S1 D_01B007D0
#include "shared/func_01B01F78_09710.inc.c"
#undef SHARED_FN
#undef SHARED_S1
