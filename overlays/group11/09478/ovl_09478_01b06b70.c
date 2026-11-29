#include "common.h"
#include "vu0.h"

typedef unsigned long u64;

#define COPY_VEC(dst, src) { MMI_COPY_LQ_A3(dst, src); MMI_COPY_SQ_A3(dst); }

typedef struct Emitter6B70 {
    u8 pad00[0x2C];
    s32 timer;                /* 0x2C */
} Emitter6B70;

typedef struct Part6B70 {
    float pos[4];             /* 0x00 */
    float vel[4];             /* 0x10 */
    float acc[4];             /* 0x20 */
    u8 sub30[0x0C];           /* 0x30 */
    float f3C;                /* 0x3C */
    u8 pad40[0x0C];           /* 0x40 */
    s32 w4C;                  /* 0x4C */
    s32 w50;                  /* 0x50 */
    u8 pad54[0x17];           /* 0x54 */
    u8 b6B;                   /* 0x6B */
} Part6B70;

typedef struct Sub5F0 {
    u8 pad00[0xC4];
    float fC4;                /* 0xC4 */
    u8 padC8[0x08];
    float vD0[4];             /* 0xD0 */
} Sub5F0;

typedef struct Sub1490 {
    u8 pad00[0x80];
    u8 b80;
    u8 b81;
    u8 b82;
    u8 b83;
    u8 b84;
    u8 b85;
    u8 b86;
    u8 b87;
    s32 w88;
    u8 pad8C[0x0C];
    u8 b98;
    u8 b99;
} Sub1490;

typedef struct Global6B70 {
    u8 pad00[0x5F0];
    Sub5F0 sub5F0;            /* 0x05F0 */
    u8 pad6D0[0x3E0];
    Sub5F0 subAB0;            /* 0x0AB0 */
    u8 padB90[0x90];
    float mC20[4][4];         /* 0x0C20 */
    float vC60[4];            /* 0x0C60 */
    u8 padC70[0x10];
    float vC80[4];            /* 0x0C80 */
    float vC90[4];            /* 0x0C90 */
    float vCA0[4];            /* 0x0CA0 */
    u8 padCB0[0x7E0];
    Sub1490 sub1490;          /* 0x1490 */
    u8 pad152A[0x2C4];
    u8 sub17F0[0x310];        /* 0x17F0 */
    void *p1B00;              /* 0x1B00 */
    u8 pad1B04[0x04];
    float f1B08;              /* 0x1B08 */
    float f1B0C;              /* 0x1B0C */
    float f1B10;              /* 0x1B10 */
    float f1B14;              /* 0x1B14 */
    s32 w1B18;                /* 0x1B18 */
    s32 w1B1C;                /* 0x1B1C */
} Global6B70;

typedef struct Res300 {
    u8 pad00[0x10];
    u8 sub10[0x10];
    u8 sub20[0x10];
    u8 sub30[0x10];
} Res300;

extern Global6B70 *D_01B102F0;
extern Res300 *D_01B10300;
extern u8 D_01B101A8[];
extern u8 D_01B167A0[];

extern void func_01B06B60(float *out);
extern Part6B70 *func_01B0F728(void);
extern void *func_002B49A0(void *a0, s32 a1, s32 a2);
extern void func_01B0CFB8(void *a0, void *a1);
extern float func_002B3DB0(float f);
extern void func_01B0B690(void *a0, void *a1, s32 a2, s32 a3, s32 t0, s32 t1, float f);
extern void func_01B09210(s32 a0, s32 a1, s32 a2, void *a3);
extern void func_01B0F2A0(void *a0, s32 a1);
extern void func_01B0F458(void *a0, s32 a1, s32 a2, float f12, float f13);

extern void *func_01B08BB8(s32 a0);
extern void func_0010D380(void *a0, s32 a1, s32 a2);
extern void func_0010D3A8(void *a0, s32 a1, s32 a2);
extern void func_0010D4A0(void *a0, s32 a1);
extern void func_0010D4D8(void *a0, s32 a1);
extern void func_002DA610(s32 a0, s32 a1);
extern void func_01B04F78(void);
extern void func_002DD128(float (*)[4]);
extern void func_01B0C5E8(float (*)[4], float *);
extern void func_002DCE08(float *, float (*)[4], float *);
extern void func_002DD0C0(float (*)[4], float (*)[4]);
extern void func_01B0A620(void *);
extern void func_01B05138(void *, void *, float (*)[4], float (*)[4], void *, s32);
extern void func_01B05050(void);
extern void func_01B04190(void);
extern void func_002DD270(float (*)[4], float (*)[4], float);
extern void func_002DD318(float (*)[4], float (*)[4], float);
extern void func_01B04360(void *, void *, float (*)[4], float (*)[4], float (*)[4], float (*)[4], u64, s32, float);
extern void func_01B04270(void);
extern void func_01B0A560(s32, float (*)[4]);
extern void *func_01B0B330(void *);
extern void func_01B0B4F8(void *);

static inline void wrap_angle(float *dst, float delta)
{
    float a = *dst + delta;
    if (a > 3.1415927f) {
        a -= 6.2831855f;
    } else if (a < -3.1415927f) {
        a += 6.2831855f;
    }
    *dst = a;
}

void ovl_09478_01b06b70(Emitter6B70 *em)
{
    float base[4];
    s32 alpha;
    s32 i;

    func_01B06B60(base);
    if (em->timer > 0) {
        em->timer--;
    }
    alpha = (em->timer << 7) / 80;

    i = 0;
    do {
        Part6B70 *p = func_01B0F728();
        if (p == 0) {
            break;
        }
        func_01B0CFB8(p->sub30, func_002B49A0(D_01B167A0, 9, 0));
        COPY_VEC(p->pos, base);
        p->pos[0] += func_002B3DB0(2.0f);
        p->pos[2] += func_002B3DB0(2.0f);
        p->vel[0] = func_002B3DB0(0.03f);
        p->vel[1] = func_002B3DB0(0.04f) + 0.1f;
        p->vel[2] = func_002B3DB0(0.03f);
        p->vel[3] = func_002B3DB0(3.1415927f);
        p->acc[0] = p->vel[0] * -0.01f;
        p->acc[1] = 0.003f;
        p->acc[2] = p->vel[2] * -0.01f;
        p->acc[3] = 1.0f;
        p->f3C = func_002B3DB0(0.025f) + 0.1f;
        p->w4C = 32;
        p->w50 = 0;
        p->b6B = alpha;
        i++;
    } while (i < 2);
}

void ovl_09478_01b06d48(void)
{
    Global6B70 *g = D_01B102F0;
    Sub5F0 *s2 = &g->sub5F0;
    Sub1490 *v0;

    func_01B0B690(D_01B101A8, s2, 5, 0, 0, 0, 0.006f);
    s2->fC4 = g->f1B08;
    func_01B09210(-1, 76, 0, s2->vD0);

    s2 = &g->subAB0;
    func_01B0B690(D_01B101A8, s2, 9, 60, 0, 0, 0.03f);
    COPY_VEC(s2->vD0, g->vCA0);
    s2->vD0[1] -= 0.5f;
    s2->fC4 = g->f1B08;

    v0 = &g->sub1490;
    v0->b83 = 128;
    v0->b82 = 128;
    v0->b81 = 128;
    v0->b80 = 128;
    v0->b84 = 128;
    v0->b85 = 128;
    v0->b86 = 128;
    v0->b87 = 0;
    v0->w88 = 0;
    v0->b98 = 72;
    v0->b99 = 0;
    func_01B0F2A0(v0, 20);
    func_01B0F458(g->sub17F0, 30, 0, 0.7f, 0.5f);
}

void ovl_09478_01b06e90(void)
{
    float m00[4][4];          /* sp+0x00 */
    float m40[4][4];          /* sp+0x40 */
    float m80[4][4];          /* sp+0x80 */
    float mC0[4][4];          /* sp+0xC0 */
    float m100[4][4];         /* sp+0x100 */
    u8 st140[0x40];           /* sp+0x140 */
    float v180[4];            /* sp+0x180 */
    Global6B70 *g = D_01B102F0;
    void *s8 = func_01B08BB8(0);
    Res300 *res;
    u64 *tex;

    func_0010D380(s8, -1, 15360);
    func_0010D3A8(s8, -1, 12000);
    func_0010D4A0(s8, -1);
    func_0010D4D8(s8, -1);
    func_002DA610(0, 0);
    func_01B04F78();

    g->f1B0C -= 0.08f;
    g->f1B10 -= 0.004f;
    if (g->w1B18 > 0) {
        g->w1B18--;
    } else if (g->w1B1C > 0) {
        g->w1B1C--;
        wrap_angle(&g->f1B14, 0.031415928f);
    }

    v180[0] = 0.0f;
    v180[1] = -g->f1B0C;
    v180[2] = -g->f1B10;
    v180[3] = 1.0f;
    func_002DD128(m00);
    func_01B0C5E8(m00, g->vC80);
    func_002DCE08(v180, m00, v180);
    {
        float half = 0.5f;
        u32 bits;
        MIPS_MFC1(bits, half);
        VU0_LQC2(1, 0, v180);
        VU0_QMTC2(2, bits);
        VU0_OP("vmulx.xyzw $vf1xyzw, $vf1xyzw, $vf2x");
        VU0_SQC2(1, 0, v180);
    }
    VU0_LQC2(1, 0, g->mC20[3]);
    VU0_LQC2(2, 0, v180);
    VU0_OP("vadd.xyz $vf1xyz, $vf1xyz, $vf2xyz");
    VU0_SQC2(1, 0, g->mC20[3]);

    v180[0] = 0.0f;
    v180[1] = g->f1B0C;
    v180[2] = g->f1B10;
    v180[3] = 1.0f;
    func_002DD128(m00);
    func_01B0C5E8(m00, g->vC80);
    func_002DCE08(v180, m00, v180);
    func_002DD0C0(m00, g->mC20);
    VU0_LQC2(1, 0, m00[3]);
    VU0_LQC2(2, 0, v180);
    VU0_OP("vadd.xyz $vf1xyz, $vf1xyz, $vf2xyz");
    VU0_SQC2(1, 0, m00[3]);

    res = D_01B10300;
    func_01B0A620(st140);
    {
        void *sub10 = res->sub10;
        func_002DD128(m100);
        func_01B0C5E8(m100, g->vC60);

        func_01B05138(s8, sub10, g->mC20, m100, st140, 128);
        func_01B05138(s8, res->sub20, m00, m100, st140, 128);
        func_01B05138(s8, res->sub30, m00, m100, st140, 128);
    }
    func_01B05050();
    func_01B04190();

    func_002DD128(m40);
    func_002DD270(m40, m40, -1.5707964f);
    func_002DD318(m40, m40, 1.5707964f);
    m40[3][0] = 1400.0f;
    m40[3][1] = -900.0f - g->f1B0C * 80.0f;
    m40[3][2] = -420.0f;

    func_002DD128(m80);
    func_01B0C5E8(m80, g->vC80);
    func_002DD128(mC0);
    func_002DD318(mC0, mC0, g->f1B14);

    {
        Res300 *res2 = D_01B10300;
        tex = (u64 *)func_002B49A0(D_01B167A0, 2, 11);
        func_01B04360(s8, res2->sub30, m00, m40, m80, mC0, *tex, 96, 80.0f);
    }
    func_01B04270();

    func_0010D380(s8, -1, -1);
    func_0010D3A8(s8, -1, -1);
}
