#include "particle_runtime.h"

extern float D_01B00748;
extern float D_01B00758;
extern float D_01B0075C;
extern HeapCfg *D_01B007B0;
extern HeapMgr D_01B007B8;
extern float D_01B00A00[4];

extern void func_002DD0B0(void *, void *);

int func_01B03B90(Slot80 *p)
{
    HeapCfg *cfg = D_01B007B0;
    PppPdt **arr = cfg->parts;
    float s;
    float y;

    SelectParticleHeap(&D_01B007B8);
    func_00267658(p, 0x1000, arr[2], 1);
    func_002DD0B0(&p->pose.position.x, D_01B00A00);
    y = D_01B0075C;
    s = D_01B00748 * D_01B00758;
    p->pose.position.y += y;
    p->pose.angles[3] = 1;
    p->pose.scale[3] = 1.0f;
    p->pose.angles[0] = 0;
    p->pose.angles[1] = 0;
    p->pose.angles[2] = 0;
    p->pose.scale[0] = s;
    p->pose.scale[1] = s;
    p->pose.scale[2] = s;
    return 1;
}
