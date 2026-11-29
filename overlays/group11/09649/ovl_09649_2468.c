#include "vu0.h"

static __inline__ void copy_vec(void *dst, void *src) {
    MMI_COPY_LQ_A3(dst, src);
    MMI_COPY_SQ_A3(dst);
}

typedef struct {
    u8 pad00[4];
    float f04;
    float f08;
    float f0C;
    float f10;
    float f14;
    float f18;
    u8 pad1C[8];
    int w24;
    u8 pad28[4];
    u16 h2C;
} Sub2C64;

typedef struct {
    u8 pad00[0xF0];
    u8 bF0;
    u8 bF1;
    u8 bF2;
    u8 bF3;
    u8 padF4[4];
    float fF8;
    float fFC;
    float f100;
    u8 pad104[0xC];
    int w110;
    u8 pad114[0xC];
    int w120;
    s16 h124;
} Sub2E80;

typedef struct {
    u8 pad00[0x1430];
    u8 b1430[0x30];
    u8 b1460[0x10];
    float f1470;
    float f1474;
    float f1478;
    u8 pad147C[0x64];
    u8 b14E0[0x10];
    u8 pad14F0[0x2C64 - 0x14F0];
    Sub2C64 s2C64;
    u8 pad2C94[0x2E80 - 0x2C94];
    Sub2E80 s2E80;
    u8 pad2FA8[0x3178 - 0x2FA8];
    float f3178;
} Ovl9649State;

extern Ovl9649State *D_01B0B1F8;

extern void func_01B05888(int, void *, void *);
extern void func_01B0A1D8(void *, int);
extern void func_01B0AC88(void *, int);

static __inline__ void add_angle(float *p, float d) {
    float f = *p + d;
    if (f > 3.1415927f) {
        f -= 6.2831855f;
    } else if (f < -3.1415927f) {
        f += 6.2831855f;
    }
    *p = f;
}

void func_01B02468(void) {
    Ovl9649State *s = D_01B0B1F8;
    Sub2C64 *s0;
    Sub2E80 *v0;

    s->f1470 = 0.0f;
    s->f1474 = s->f3178;
    s->f1478 = 0.0f;
    add_angle(&s->f1474, -0.52359879f);
    func_01B05888(-1, s->b1430, &s->f1470);
    copy_vec(s->b1460, s->b14E0);

    s0 = &s->s2C64;
    func_01B0A1D8(s0, 0x65);
    s0->f04 = 1.5f;
    s0->f08 = 0.0f;
    s0->f0C = 1.0f;
    s0->f10 = 1.5f;
    s0->f14 = 0.0f;
    s0->f18 = 1.0f;
    s0->w24 = 0x28;
    s0->h2C |= 3;

    v0 = &s->s2E80;
    v0->bF0 = 0x80;
    v0->bF1 = 0x80;
    v0->bF2 = 0x80;
    v0->bF3 = 0x40;
    v0->h124 = 4;
    v0->w110 = 0x28;
    v0->fFC = 0.05f;
    v0->w120 = 0;
    v0->fF8 = 0.0f;
    v0->f100 = 0.0f;
    func_01B0AC88(v0, 0x50);
}
