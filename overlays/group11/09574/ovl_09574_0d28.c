#include "particle_runtime.h"

extern float D_01B0079C;
extern void *D_01B007D4;
extern HeapCfg *D_01B007D8;
extern HeapMgr D_01B007E0;
extern void *D_01B00920;
extern s32 D_01B00928;

struct Chr;
extern void Ch_OptposGet(struct Chr *chr, int index, void *dst);
struct PtrHolder8;
extern int op_oef2_se_3d_on(struct PtrHolder8 *ent, int a, int b);

int func_01B00D28(Slot80 *p)
{
    float s;
    s32 flag;
    {
        PppPdt **parts = D_01B007D8->parts;
        /* DEBT(REG): Keep env in $3 to avoid an extra move. */
        register HeapMgr *env __asm__("$3") = &D_01B007E0;
        D_006A3924 = env;
        _pppStartPart(p, 0x1000, parts[0], 1);
    }
    Ch_OptposGet(D_01B00920, 0x10, &p->pose.position.x);

    s = D_01B0079C;
    flag = D_01B00928;
    p->pose.scale[0] = s;
    p->pose.scale[1] = s;
    p->pose.scale[2] = s;
    p->pose.scale[3] = 1.0f;
    p->pose.angles[0] = 0;
    p->pose.angles[1] = 0;
    p->pose.angles[2] = 0;
    p->pose.angles[3] = 1;

    if (flag != 0) {
        op_oef2_se_3d_on(D_01B007D4, (int)&p->pose.position.x, 0x100);
    }
    return 1;
}
