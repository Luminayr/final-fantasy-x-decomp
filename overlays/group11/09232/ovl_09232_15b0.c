#include "common.h"

typedef struct {
    u8 pad00[0x10];
    int *w10;
} TtCfg;

extern void *D_006A3924;
extern float D_01B007AC;
extern TtCfg *D_01B00800;
extern u8 D_01B00808[];
extern int D_01B00A4C;

extern void func_00267658(void *, int, int, int);
extern void func_00108910(int, int, void *);

int func_01B015B0(u8 *a0)
{
    register TtCfg *cfg __asm__("$6") = D_01B00800;
    int *w10 = cfg->w10;
    float f;

    *(volatile void **)&D_006A3924 = D_01B00808;
    func_00267658(a0, 0x1000, w10[1], 1);
    func_00108910(D_01B00A4C, 0x10, a0 + 0x40);
    *(int *)(a0 + 0x50) = 0;
    f = D_01B007AC;
    *(int *)(a0 + 0x5C) = 1;
    *(int *)(a0 + 0x54) = 0;
    *(int *)(a0 + 0x58) = 0;
    *(float *)(a0 + 0x68) = *(float *)(a0 + 0x64) = *(float *)(a0 + 0x60) = f;
    *(float *)(a0 + 0x6C) = 1.0f;
    return 1;
}
