#include "common.h"
#include "vu0.h"

#define COPY_VEC(dst, src) { MMI_COPY_LQ_A3(dst, src); MMI_COPY_SQ_A3(dst); }

typedef struct {
    u8 pad00[0xC0];
    float fC0;
    float fC4;
    u8 padC8[0x8];
    float vD0[4];
    float fE0;
    float fE4;
    float fE8;
    u8 padEC[0x44];
} Item44E8; /* size 0x130 */

typedef struct {
    u8 pad00[0x4];
    float f04;
    float f08;
    float f0C;
    float f10;
    float f14;
    float f18;
    u8 pad1C[0x8];
    s32 s24;
    u8 pad28[0x4];
    u16 h2C;
    u8 pad2E[2];
} Sub2414;

typedef struct {
    u8 pad00[0xF0];
    u8 bF0;
    u8 bF1;
    u8 bF2;
    u8 bF3;
    u8 padF4[4];
    s32 sF8;
    float fFC;
    s32 s100;
    u8 pad104[0xC];
    s32 s110;
    u8 pad114[0xC];
    s32 s120;
    s16 h124;
    u8 pad126[2];
} Sub2640;

typedef struct {
    u8 pad00[0x14];
    s16 h14;
    s16 h16;
} Task44E8;

typedef struct {
    u8 pad00[0xBE0];
    float mBE0[4][4];
    float vC10[4];   /* wait: mBE0 is 0x40 bytes? No, 0xBE0..0xC10 is 0x30? Wait! */
} Dummy44E8;

typedef struct {
    u8 pad00[0xBE0];
    float vBE0[4];   /* 0xBE0 */
    u8 padBF0[0x20];
    float vC10[4];   /* 0xC10 */
    float vC20[4];   /* 0xC20 */
    u8 padC30[0x60];
    float vC90[4];   /* 0xC90 */
    u8 padCA0[0x1774];
    Sub2414 sub2414; /* 0x2414..0x2444 */
    Sub2414 sub2444; /* 0x2444..0x2474 */
    u8 pad2474[0x1CC];
    Sub2640 sub2640; /* 0x2640..0x2768 */
    u8 pad2768[0x1D0];
    float f2938;     /* 0x2938 */
} Global44E8;

extern u8 D_01B042A0[];
extern u8 D_01B0D6B8[];
extern Item44E8 D_01B0D960[];
extern Global44E8 *D_01B0E828;

extern void func_01B079E8(s32, void *, void *);
extern void func_01B08B18(void *, void *, s32, s32, s32, s32, float);
extern void func_01B0C758(void *, s32);
extern void func_01B0D208(void *, s32);
extern Task44E8 *func_01B087B8(void *);
extern void func_01B08980(void *);

void func_01B044E8(void)
{
    Global44E8 *s2 = D_01B0E828;
    Item44E8 *s0;
    Sub2414 *s1;
    Sub2640 *v0;
    Task44E8 *t;
    float *p;
    float ang;

    s2->vC20[0] = 0.0f;
    s2->vC20[1] = s2->f2938;
    s2->vC20[2] = 0.0f;
    p = &s2->vC20[1];
    ang = *p + -0.5235988f;
    if (ang > 3.1415927f) {
        ang -= 6.2831855f;
    } else if (ang < -3.1415927f) {
        ang += 6.2831855f;
    }
    *p = ang;

    func_01B079E8(-1, s2->vBE0, s2->vC20);
    COPY_VEC(s2->vC10, s2->vC90);

    s0 = D_01B0D960;
    func_01B08B18(D_01B0D6B8, s0, 2, 0x11, 0, 0, 0.12f);
    {
        register float *v1 __asm__("$3") = s0->vD0;
        COPY_VEC(v1, s2->vC90);
    }
    s0->fC0 = s2->vC20[0];
    s0->fC4 = s2->vC20[1];
    s0->vD0[1] -= 1.0f;
    s0->fE0 = 10.0f;
    s0->fE8 = 30.0f;

    s1 = &s2->sub2414;
    func_01B0C758(s1, 0x10);
    s1->h2C |= 3;
    s1->f08 = 1.0f;
    s1->f14 = 1.0f;
    s1->f04 = 2.0f;
    s1->f0C = 0.0f;
    s1->f10 = 2.0f;
    s1->f18 = 0.0f;
    s1->s24 = 0xF;

    s1 = &s2->sub2444;
    func_01B0C758(s1, 0x65);
    *(volatile u16 *)&s1->h2C |= 3;
    *(volatile float *)&s1->f18 = 1.0f;
    *(volatile float *)&s1->f0C = 1.0f;
    *(volatile float *)&s1->f10 = 1.5f;
    *(volatile float *)&s1->f04 = 1.5f;
    *(volatile float *)&s1->f08 = 0.0f;
    *(volatile float *)&s1->f14 = 0.0f;
    *(volatile s32 *)&s1->s24 = 0x7C;

    v0 = &s2->sub2640;
    v0->bF0 = 0x80;
    v0->bF1 = 0x80;
    v0->bF2 = 0x80;
    v0->bF3 = 0x40;
    v0->h124 = 4;
    v0->s110 = 0x7C;
    v0->fFC = 0.05f;
    v0->s120 = 0;
    v0->sF8 = 0;
    v0->s100 = 0;
    func_01B0D208(v0, 0x50);

    t = func_01B087B8(D_01B042A0);
    t->h14 = 0xA;
    t->h16 = 0x2E;
    func_01B08980(t);
}
