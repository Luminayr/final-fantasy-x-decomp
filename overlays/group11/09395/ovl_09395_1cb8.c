#include "common.h"

typedef struct {
    u8 pad00[0x10];
    int *w10;
} TtCfg;

extern void *D_006A3924;
extern const float D_01B00970;
extern TtCfg *D_01B009D0;
extern u8 D_01B009D8[];
extern u8 D_01B01010[];
extern int D_01B011F0;

extern void func_00267658(void *, int, int, int);
extern void func_002DD0B0(void *, void *);

int func_01B01CB8(u8 *a0)
{
    register TtCfg *cfg __asm__("$6") = D_01B009D0;
    int *w10 = cfg->w10;
    float f;

    *(volatile void **)&D_006A3924 = D_01B009D8;
    func_00267658(a0, 0x1000, w10[4], 1);
    func_002DD0B0(a0 + 0x40, D_01B01010);
    *(volatile int *)(a0 + 0x50) = 0;
    f = D_01B00970;
    *(volatile int *)(a0 + 0x54) = 0;
    *(volatile int *)(a0 + 0x5C) = 1;
    *(volatile int *)(a0 + 0x58) = 0;
    *(volatile float *)(a0 + 0x6C) = 1.0f;
    *(volatile float *)(a0 + 0x68) = f;
    *(volatile float *)(a0 + 0x60) = f;
    __asm__("" : "+f"(f) : "m"(*(float *)(a0 + 0x60)));
    *(float *)(a0 + 0x64) = f;
    D_01B011F0 = 0x80;
    return 1;
}
