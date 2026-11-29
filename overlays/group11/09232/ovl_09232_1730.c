#include "common.h"

typedef struct {
    u8 pad00[0x10];
    int *w10;
} TtCfg1730;

typedef struct {
    u8 pad00[0x40];
    float pos[4];
    s32 rot[4];
    float scale[4];
} Obj1730;

extern void *D_006A3924;
extern float D_01B00798;
extern float D_01B007A0;
extern float D_01B007A4;
extern void *D_01B007F8;
extern TtCfg1730 *D_01B00800;
extern u8 D_01B00808[];
extern float D_01B009D0[4];

extern void func_00267658(void *, int, int, int);
extern void func_002DD0B0(void *, void *);
extern void func_00294968(void *, void *, int);

s32 func_01B01730(Obj1730 *s0) {
    float pos[4];
    register TtCfg1730 *cfg __asm__("$6") = D_01B00800;
    int *w10 = cfg->w10;
    float f;

    *(volatile void **)&D_006A3924 = D_01B00808;
    func_00267658(s0, 0x1000, w10[0], 1);
    s0->rot[0] = 0;
    f = D_01B007A0;
    s0->scale[3] = 1.0f;
    s0->rot[3] = 1;
    s0->scale[2] = s0->scale[1] = s0->scale[0] = f;
    s0->rot[2] = 0;
    s0->rot[1] = 0;
    func_002DD0B0(pos, D_01B009D0);
    pos[1] = D_01B009D0[1] + D_01B007A4 * D_01B00798;
    func_00294968(D_01B007F8, pos, 0x100);
    return 1;
}
