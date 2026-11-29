#include "common.h"
#include "vu0.h"

typedef unsigned int u128 __attribute__((mode(TI)));

typedef union QWord {
    u128 q;
    float f[4];
} QWord;

typedef struct Sub56F0A {
    u8 pad00[0x14];
    s32 w14;            /* 0x14 */
    u8 pad18[0x08];
    u8 f20[0x30];       /* 0x20 */
    float f50;          /* 0x50 */
    float f54;          /* 0x54 */
    float f58;          /* 0x58 */
    u8 pad5C[0x04];
    float f60;          /* 0x60 */
    float f64;          /* 0x64 */
    float f68;          /* 0x68 */
    float f6C;          /* 0x6C */
    float f70;          /* 0x70 */
    float f74;          /* 0x74 */
    float f78;          /* 0x78 */
    float f7C;          /* 0x7C */
    float f80;          /* 0x80 */
    float f84;          /* 0x84 */
    float f88;          /* 0x88 */
    u8 pad8C[0x04];
    float f90;          /* 0x90 */
    float f94;          /* 0x94 */
    float f98;          /* 0x98 */
    u8 pad9C[0x04];
    float fA0;          /* 0xA0 */
    float fA4;          /* 0xA4 */
    float fA8;          /* 0xA8 */
    u8 padAC[0x0C];
    s32 wB8;            /* 0xB8 */
    s32 wBC;            /* 0xBC */
    s32 wC0;            /* 0xC0 */
    s32 wC4;            /* 0xC4 */
    u8 padC8[0x04];
    s32 wCC;            /* 0xCC */
    s32 wD0;            /* 0xD0 */
    u8 padD4[0x0C];
} Sub56F0A; /* size 0xE0 = 224 */

typedef struct Sub56F0B {
    u8 pad00[0xD0];
    QWord qD0;          /* 0xD0 */
    u8 padE0[0x40];
    s32 w120;           /* 0x120 */
    u8 pad124[0x0C];
} Sub56F0B; /* size 0x130 = 304 */

typedef struct Sub56F0C {
    u8 pad00[0x04];
    float f04;          /* 0x04 */
    float f08;          /* 0x08 */
    s32 w0C;            /* 0x0C */
    float f10;          /* 0x10 */
    float f14;          /* 0x14 */
    s32 w18;            /* 0x18 */
    u8 pad1C[0x08];
    s32 w24;            /* 0x24 */
    u8 pad28[0x04];
    u16 h2C;            /* 0x2C */
    u8 pad2E[0x02];
} Sub56F0C; /* size 0x30 = 48 */

typedef struct Part5948 {
    QWord q00;          /* 0x00 */
    float f10;          /* 0x10 */
    float f14;          /* 0x14 */
    float f18;          /* 0x18 */
    float f1C;          /* 0x1C */
    s32 w20;            /* 0x20 */
    float f24;          /* 0x24 */
    s32 w28;            /* 0x28 */
    float f2C;          /* 0x2C */
    u8 f30[0x0C];       /* 0x30 */
    float f3C;          /* 0x3C */
    s32 w40;            /* 0x40 */
    u8 pad44[0x04];
    float f48;          /* 0x48 */
    s32 w4C;            /* 0x4C */
    s32 w50;            /* 0x50 */
    u8 pad54[0x04];
    s32 w58;            /* 0x58 */
    s32 w5C;            /* 0x5C */
    s32 w60;            /* 0x60 */
    u8 pad64[0x04];
    u8 b68;             /* 0x68 */
    u8 b69;             /* 0x69 */
    u8 b6A;             /* 0x6A */
} Part5948;

extern u8 *D_01B0E828;
extern s32 D_01B011F4;
extern u8 D_01B0D6B8[];
extern u8 D_01B05658[];
extern u8 D_01B0E808[];

extern void func_01B061F8(s32, void *, s32);
extern void func_01B079E8(s32, void *, void *);
extern s32 func_01B08B18(void *, void *, s32, s32, s32, void *, float);
extern void func_01B0C758(void *, s32);
extern s32 func_002EFD78(void);
extern void func_01B07468(s32, s32);
extern void func_01B07F38(void *, s32);
extern void func_01B07000(s32);

extern void func_01B06840(void *);
extern s32 *func_01B090A8(void *, s32);
extern void func_01B09EE0(void *, s32);
extern void func_002DD128(void *);
extern float func_002B3DB0(float);
extern float func_002B3DF8(float);
extern void func_002DD318(void *, void *, float);
extern void func_002DCE08(void *, void *, void *);
extern Part5948 *func_01B0CD08(void);

void ovl_09351_01b056f0(void)
{
    QWord sp00;
    Sub56F0B *s3;
    Sub56F0A *s1;
    Sub56F0C *s2;
    s32 count;
    s32 s5 = 32;
    s32 i;

    s1 = (Sub56F0A *)(D_01B0E828 + 0x1000);
    s3 = (Sub56F0B *)D_01B0E828;
    s2 = (Sub56F0C *)((u8 *)s3 + 0x2414);
    count = D_01B011F4;

    for (i = 0; i < count; i++) {
        s32 s0;
        s1->w14 = 1;
        func_01B061F8(i, &sp00, 3);
        s0 = s5 + 16;
        s1->f90 = sp00.f[0];
        s1->f94 -= 200.0f;
        s1->f98 = sp00.f[2];
        s1->f80 = 0.0f;
        s1->f84 = 0.0f;
        s1->f88 = 0.0f;
        s1->fA0 = 1.0f;
        s1->fA4 = 1.0f;
        s1->fA8 = 1.0f;
        func_01B079E8(i, s1->f20, &s1->f80);

        s1->f50 = s1->f90;
        s1->f54 = s1->f94;
        s1->f58 = s1->f98;
        s1->wB8 = 0;
        s1->wBC = 0;
        s1->f60 = 0.0f;
        s1->f64 = -((s1->f94 - sp00.f[1]) * 0.0625f);
        s1->f68 = 0.0f;
        s1->f6C = 0.0f;
        s1->f70 = 0.0f;
        s1->f74 = 0.0f;
        s1->f78 = 0.0f;
        s1->f7C = 0.0f;
        s1->wC0 = 16;
        s1->wC4 = s5;
        s1->wCC = 0;
        s1->wD0 = 0;
        func_01B08B18(D_01B0D6B8, s3, 13, s0, 0, D_01B05658, 0.1f);

        {
            void *dst = &s3->qD0;
            MMI_COPY_LQ_A3(dst, &sp00);
            MMI_COPY_SQ_A3(dst);
        }
        s3->qD0.f[1] -= 2.0f;
        s3->w120 = i;
        func_01B0C758(s2, 10);

        s2->f04 = 2.0f;
        s2->f08 = 1.0f;
        s2->w0C = 0;
        s2->f10 = 2.0f;
        s2->f14 = 1.0f;
        s2->w18 = 0;
        s2->w24 = s0;
        s2->h2C |= 3;

        s5 += 1 + func_002EFD78() % 10;
        s1++;
        s3++;
        s2++;
    }

    func_01B07468(-1, 0);
    func_01B07F38(D_01B0E808, 0);
    func_01B07000(1);
}

void ovl_09351_01b05948(void)
{
    float mtx[16];
    QWord sp40;
    QWord sp50;
    QWord sp60;
    u8 *s4 = D_01B0E828;
    s32 i;

    sp60.f[0] = 0.0f;
    sp60.f[1] = 0.0f;
    sp60.f[3] = 1.0f;
    func_01B06840(&sp40);
    sp40.f[1] = 0.0f;

    for (i = 0; i < 3; i++) {
        Part5948 *p;
        s32 *tex;
        float r;

        p = func_01B0CD08();
        if (p == 0) {
            break;
        }
        tex = func_01B090A8(D_01B0D6B8, 0);
        func_01B09EE0(p->f30, *tex);
        func_002DD128(mtx);
        func_002DD318(mtx, mtx, func_002B3DB0(3.1415927f));
        r = func_002B3DB0(100.0f);
        r += func_002B3DB0(50.0f);
        sp60.f[2] = r;
        func_002DCE08(&sp50, mtx, &sp60);

        MMI_COPY_LQ_A3(p, &sp40);
        MMI_COPY_SQ_A3(p);
        p->q00.f[0] += func_002B3DB0(50.0f);
        p->q00.f[1] = *(float *)(s4 + 0xC64) - func_002B3DF8(10.0f) + 30.0f - 50.0f;
        p->q00.f[2] += func_002B3DB0(50.0f);
        p->f10 = sp50.f[0] * 0.005f + func_002B3DB0(0.1f);
        p->f14 = func_002B3DF8(1.0f);
        p->f18 = sp50.f[2] * 0.005f + func_002B3DB0(0.1f);
        p->f1C = func_002B3DB0(3.1415927f);
        p->w20 = 0;
        p->f24 = 0.01f;
        p->w28 = 0;
        p->f2C = 1.0f;
        p->f3C = (func_002B3DB0(0.2f) + 1.0f) * 0.1f;
        p->w40 = 0;
        p->w58 = 98;
        p->w5C = 0;
        p->w4C = 98;
        p->w50 = 0;
        p->w60 = 0;

        p = func_01B0CD08();
        if (p == 0) {
            break;
        }
        tex = func_01B090A8(D_01B0D6B8, 1);
        func_01B09EE0(p->f30, *tex);
        func_002DD128(mtx);
        func_002DD318(mtx, mtx, func_002B3DB0(3.1415927f));
        r = func_002B3DB0(100.0f);
        r += func_002B3DB0(50.0f);
        sp60.f[2] = r;
        func_002DCE08(&sp50, mtx, &sp60);

        MMI_COPY_LQ_A3(p, &sp40);
        MMI_COPY_SQ_A3(p);
        p->q00.f[0] += func_002B3DB0(50.0f);
        p->q00.f[1] = *(float *)(s4 + 0xC64) - func_002B3DF8(10.0f) + 30.0f - 50.0f;
        p->q00.f[2] += func_002B3DB0(50.0f);
        p->f10 = sp50.f[0] * 0.01f + func_002B3DB0(0.3f);
        p->f14 = func_002B3DB0(0.15f);
        p->f18 = sp50.f[2] * 0.01f + func_002B3DB0(0.3f);
        p->f1C = func_002B3DB0(3.1415927f);
        p->w20 = 0;
        p->f24 = 0.035f;
        p->w28 = 0;
        p->f2C = 1.0f;
        p->f3C = (func_002B3DB0(0.4f) + 1.0f) * 0.02f;
        p->w4C = 80;
        p->w50 = 0;
        p->w60 = 0;
        p->b68 = 40;
        p->b69 = 40;
        p->b6A = 40;
        p->f48 = func_002B3DB0(0.62831855f);
    }
}
