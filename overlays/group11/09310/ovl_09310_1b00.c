#include "common.h"

typedef struct {
    u8 pad00[0x10];
    float pos[4];
    float vel[3];
    float f2c;
    float f30;
    u8 pad34[0x04];
    int w38;
    int w3c;
    int w40;
    u8 pad44[0x07];
    u8 b4b;
} Particle;

extern int D_01B07164;
extern u8 D_01B07170[];
extern u8 D_01B0CBD0[];

extern Particle *func_01B06768(void);
extern void func_01B02818(int, int, float *, float *);
extern int *func_01B05228(void *, int);
extern void func_01B06060(Particle *, int);
extern float func_002B3DB0(float);
extern float func_001ACED8(void);
extern int func_002EFD78(void);
extern int func_002B49A0(void *, int, int);

void func_01B01B00(void)
{
    float v0[4];
    float v1[4];
    float v2[4];
    Particle *p;
    int t;

    if (D_01B07164 <= 0) {
        return;
    }
    D_01B07164--;

    p = func_01B06768();
    if (p == 0) {
        return;
    }

    v0[0] = -200.0f;
    v0[1] = 0.0f;
    v0[2] = 0.0f;
    v0[3] = 1.0f;
    {
        register int b __asm__("$5") = 62;
        func_01B02818(-1, b, v0, v1);
    }

    func_01B06060(p, *func_01B05228(D_01B07170, 1));
    p->pos[0] = v1[0] + func_002B3DB0(5.0f);
    p->pos[1] = v1[1] + func_002B3DB0(5.0f);
    p->pos[2] = v1[2] + func_002B3DB0(5.0f);
    p->pos[3] = 1.0f;
    p->vel[0] = (func_001ACED8() - 1.5f) * 0.4f;
    p->vel[1] = (func_001ACED8() - 1.5f) * 0.4f;
    p->vel[2] = (func_001ACED8() - 1.5f) * 0.4f;
    p->f2c = func_002B3DB0(3.1415927f);
    p->f30 = 0.17f;
    t = ((func_002EFD78() % 33) & 0xfffffffeU) + 32;
    p->w38 = t;
    p->w3c = t >> 1;
    p->w40 = -(t >> 1);
    p->b4b = 0;

    p = func_01B06768();
    if (p == 0) {
        return;
    }

    {
        register void *cbd __asm__("$4") = D_01B0CBD0;
        __asm__ volatile("" : "+r"(cbd));
        func_01B06060(p, func_002B49A0(cbd, 9, 0));
    }
    p->pos[0] = v1[0] + func_002B3DB0(5.0f);
    p->pos[1] = v1[1] + func_002B3DB0(5.0f);
    p->pos[2] = v1[2] + func_002B3DB0(5.0f);
    p->pos[3] = 1.0f;
    p->vel[0] = (func_001ACED8() - 1.5f) * 0.4f;
    p->vel[1] = (func_001ACED8() - 1.5f) * 0.4f;
    p->vel[2] = (func_001ACED8() - 1.5f) * 0.4f;
    p->f2c = 0.0f;
    p->f30 = 0.17f;
    t = ((func_002EFD78() % 25) & 0xfffffffeU) + 24;
    p->w38 = t;
    p->w3c = t >> 1;
    p->w40 = -(t >> 1);
    p->b4b = 0;
}
