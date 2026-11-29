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
} Sub3804;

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
} Sub3900;

typedef struct {
    u8 pad00[0x2AC0];
    u8 b2AC0[0x40];
    float f2B00;
    float f2B04;
    float f2B08;
    u8 pad2B0C[4];
    u8 b2B10[0x40];
    u8 b2B50[0x10];
    u8 pad2B60[0x3804 - 0x2B60];
    Sub3804 s3804;
    u8 pad3834[0x3900 - 0x3834];
    Sub3900 s3900;
    u8 pad3A28[0x3BF4 - 0x3A28];
    float f3BF4;
} Ovl9656State;

extern Ovl9656State *D_01B0A988;

extern void func_01B04FB8(int, void *, void *);
extern void func_01B09908(void *, int);
extern void func_01B0A3B8(void *, int);

void func_01B01DE0(void) {
    Ovl9656State *s = D_01B0A988;
    Sub3804 *s0;
    Sub3900 *v0;
    float f;

    s->f2B00 = 0.0f;
    f = s->f3BF4 - 0.52359879f;
    if (f > 3.1415927f) {
        f -= 6.2831855f;
    } else if (f < -3.1415927f) {
        f += 6.2831855f;
    }
    s->f2B08 = 0.0f;
    s->f2B04 = f;
    func_01B04FB8(-1, s->b2AC0, &s->f2B00);
    copy_vec(s->b2B10, s->b2B50);

    s0 = &s->s3804;
    func_01B09908(s0, 0x65);
    s0->f04 = 1.5f;
    s0->f08 = 0.0f;
    s0->f0C = 1.0f;
    s0->f10 = 1.5f;
    s0->f14 = 0.0f;
    s0->f18 = 1.0f;
    s0->w24 = 0x28;
    s0->h2C |= 3;

    v0 = &s->s3900;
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
    func_01B0A3B8(v0, 0x50);
}
