#include "common.h"

typedef struct {
    u8 pad00[0x10];
    int *w10;
} TtCfg;

typedef struct {
    s32 pad00[0x10];
    float pos[4];
    s32 rot[4];
    float scale[4];
    s32 pad70[4];
} Obj20C8;

extern void *D_006A3924;
extern void * const D_01B00658;
extern float D_01B00838;
extern TtCfg *D_01B00874;
extern u8 D_01B00878[];
extern Obj20C8 D_01B00930[];
extern s32 D_01B00B84;

extern void func_00267658(void *, int, int, int);
extern void func_00107428(void *, s32, void *, void *);

s32 func_01B020C8(Obj20C8 *s0)
{
    float v[4];
    s32 idx;

    v[0] = 0.0f;
    v[1] = 0.0f;
    v[2] = D_01B00838 * 1000.0f;
    v[3] = 1.0f;
    idx = s0 - D_01B00930;
    if (idx == 0) {
        register TtCfg *cfg __asm__("$6") = D_01B00874;
        int *w10 = cfg->w10;
        *(volatile void **)&D_006A3924 = D_01B00878;
        func_00267658(s0, 0x1000, w10[2], 1);
        s0->scale[2] = s0->scale[1] = s0->scale[0] = 0.04f;
        s0->scale[3] = 1.0f;
    } else if (idx == 1) {
        int *w10 = D_01B00874->w10;
        *(volatile void **)&D_006A3924 = D_01B00878;
        func_00267658(s0, 0x1000, w10[3], 1);
        s0->scale[2] = s0->scale[1] = s0->scale[0] = 0.056f;
        s0->scale[3] = 1.0f;
        func_00107428(D_01B00658, 0x2A, v, s0->pos);
        D_01B00B84 = 0x80;
    }
    s0->rot[0] = 0;
    s0->rot[1] = 0;
    s0->rot[2] = 0;
    s0->rot[3] = 1;
    return 1;
}
