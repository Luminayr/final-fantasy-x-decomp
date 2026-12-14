#include "common.h"

typedef struct {
    u8 pad00[0x10];
    int *w10;
} TtCfg;

typedef struct {
    u8 pad00[0x40];
    float pos[4];
    int rot[4];
    float scale[4];
} TtPart;

extern void *D_006A3924;
extern float D_01B00798;
extern void *D_01B007D0;
extern TtCfg *D_01B007D8;
extern u8 D_01B007E0[];
extern void *D_01B00918;

struct Chr;
extern void *Ch_GetRootGlobalMatrix(struct Chr *chr, void *src);
struct PppMngFull;
extern void _pppStartPart(struct PppMngFull *mng, s32 a1, u32 *pdt, s32 a3);
struct PtrHolder8;
extern int op_oef2_se_3d_on(struct PtrHolder8 *ent, int a, int b);

int func_01B00F80(TtPart *p)
{
    float mtx[16];

    Ch_GetRootGlobalMatrix(D_01B00918, mtx);
    {
        void **p3924 = &D_006A3924;
        int *w10 = D_01B007D8->w10;
        u8 *env = D_01B007E0;
        *p3924 = env;
        _pppStartPart((struct PppMngFull *)p, 0x1000, (u32 *)w10[1], 1);
    }

    p->pos[0] = 0.0f;
    {
        float s = D_01B00798;
        register float one __asm__("$f0") = 1.0f;
        register int one_i __asm__("$3") = 1;
        p->pos[3] = one;
        p->scale[3] = one;
        p->scale[0] = s;
        p->scale[1] = s;
        p->scale[2] = s;
        p->pos[1] = 0.0f;
        p->pos[2] = 0.0f;
        p->rot[0] = 0;
        p->rot[1] = 0;
        p->rot[2] = 0;
        p->rot[3] = one_i;
    }

    op_oef2_se_3d_on(D_01B007D0, (int)&mtx[12], 0x100);
    return 1;
}
