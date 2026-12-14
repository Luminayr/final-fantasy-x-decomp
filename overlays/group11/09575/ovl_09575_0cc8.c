#include "common.h"

typedef struct {
    u8 pad00[0x10];
    u32 **w10;
} TtCfg;

typedef struct {
    u8 pad00[0x40];
    float pos[4];
    int rot[4];
    float scale[4];
} TtPart;

extern const float D_01B00724;
extern void *D_01B0075C;
extern TtCfg *D_01B00760;
extern u8 D_01B00768[];
extern int D_01B008B0;
extern int D_01B008BC;
extern float D_01B008C0[];
extern void *D_006A3924;

extern void _pppStartPart(TtPart *, int, u32 *, int);
struct Chr;
extern void Ch_OptposGet(struct Chr *chr, int index, void *dst);
struct PtrHolder8;
extern int op_oef2_se_3d_on(struct PtrHolder8 *ent, int a, int b);

static __inline__ void start_part(u8 *env, TtPart *p, void **envslot)
{
    u32 **args = D_01B00760->w10;
    *envslot = env;
    _pppStartPart(p, 0x1000, args[0], 1);
}

int func_01B00CC8(TtPart *p)
{
    start_part(D_01B00768, p, &D_006A3924);
    Ch_OptposGet((struct Chr *)D_01B008B0, 0x10, p->pos);
    {
        /* DEBT(CODEGEN): keep the character handle in a0 during the transform writes. */
        register int actor __asm__("$4");
        float s = D_01B00724;
        p->rot[3] = 1;
        actor = *(volatile int *)&D_01B008B0;
        p->scale[3] = 1.0f;
        p->scale[0] = s;
        p->scale[1] = s;
        p->rot[0] = 0;
        p->rot[1] = 0;
        p->rot[2] = 0;
        p->scale[2] = s;
        Ch_OptposGet((struct Chr *)actor, 0x10, D_01B008C0);
    }
    if (D_01B008BC != 0) {
        op_oef2_se_3d_on(D_01B0075C, (int)D_01B008C0, 0x100);
    }
    return 1;
}
