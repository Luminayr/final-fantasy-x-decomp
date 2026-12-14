#include "particle_runtime.h"

extern float D_01B00748;
extern float D_01B00760;
extern HeapCfg *D_01B007B0;
extern HeapMgr D_01B007B8;
extern float D_01B00A00[4];
extern float D_01B00AB0[4];

extern void func_002DD0B0(void *, void *);

int func_01B03DB8(Slot80 *p)
{
    PppPdt **arr = D_01B007B0->parts;
    /* DEBT(REG): Keep h in $3 to avoid an extra move. */
    register HeapMgr *h __asm__("$3") = &D_01B007B8;
    float s;

    D_006A3924 = h;
    func_00267658(p, 0x1000, arr[3], 1);
    D_01B00AB0[0] = 0.0f;
    D_01B00AB0[1] = 4.999995231628418f;
    D_01B00AB0[2] = -8.5999275f;
    D_01B00AB0[3] = 1.0f;
    func_002DD0B0(&p->pose.position.x, D_01B00A00);
    s = D_01B00748 * D_01B00760;
    p->pose.scale[3] = 1.0f;
    p->pose.angles[3] = 1;
    p->pose.angles[0] = 0;
    p->pose.angles[1] = 0;
    p->pose.angles[2] = 0;
    p->pose.scale[0] = s;
    p->pose.scale[1] = s;
    p->pose.scale[2] = s;
    return 1;
}
