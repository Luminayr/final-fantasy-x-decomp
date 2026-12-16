#include "particle_runtime.h"

extern float D_01B00748;
extern float D_01B00764;
extern HeapCfg *D_01B007B0;
extern HeapMgr D_01B007B8;

extern void func_002DD0B0(void *, void *);

int func_01B03778(Slot80 *p, void *pos)
{
    HeapCfg *cfg = D_01B007B0;
    PppPdt **arr = cfg->parts;
    float s;

    SelectParticleHeap(&D_01B007B8);
    func_00267658(p, 0x1000, arr[1], 1);
    func_002DD0B0(&p->pose.position.x, pos);
    p->pose.angles[0] = 0;
    s = D_01B00748 * D_01B00764;
    p->pose.angles[3] = 1;
    p->pose.scale[3] = 1.0f;
    p->pose.angles[1] = 0;
    p->pose.angles[2] = 0;
    p->pose.scale[0] = s;
    p->pose.scale[1] = s;
    p->pose.scale[2] = s;
    return 1;
}
