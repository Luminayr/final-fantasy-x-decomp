#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad00[0x10];
    float pos[4];  /* 0x10 (16) */
    float vel[4];  /* 0x20 (32) */
    float acc[4];  /* 0x30 (48) */
    u8 pad40[2];
    u8 b42;        /* 0x42 (66) */
    u8 b43;        /* 0x43 (67) */
    u8 pad44[3];
    u8 b47;        /* 0x47 (71) */
    float f48;     /* 0x48 (72) */
    u8 pad4C[4];
    float f50;     /* 0x50 (80) */
    float f54;     /* 0x54 (84) */
    float f58;     /* 0x58 (88) */
    s32 i5C;       /* 0x5C (92) */
    s32 i60;       /* 0x60 (96) */
    u8 pad64[4];
    s32 i68;       /* 0x68 (104) */
} Part0DB8;

extern s32 D_01B06D14;
extern s32 D_01B06D18;
extern s32 D_01B06D1C;
extern s32 D_01B06D20;
extern u8 D_01B0C730[];
extern u8 D_01B06D38[];

extern float func_002B3DB0(float);
extern float func_002B3DF8(float);
extern s32 func_002EFD78(void);
extern void *func_002B49A0(void *, s32, s32);
extern void func_002DD128(float *);
extern void func_002DD270(float *, float *, float);
extern void func_002DD318(float *, float *, float);
extern void func_002DCE38(float *, float *, float *);
extern void func_002DD0C0(float *, float *);
extern void func_002DCE08(float *, float *, float *);

extern void func_01B022B8(s32, s32, float *);
extern Part0DB8 *func_01B013B8(void);
extern void func_01B059E0(Part0DB8 *, void *);
extern void **func_01B04BA8(void *, s32);

static inline float wrap_angle(float a)
{
    if (a > 3.1415927f) {
        a -= 6.2831855f;
    } else if (a < -3.1415927f) {
        a += 6.2831855f;
    }
    return a;
}

void ovl_09116_01b00db8(void)
{
    float mat0[4][4]; /* 0x00 (0..63) */
    float mat1[4][4]; /* 0x40 (64..127), row 3 at 112 */
    float pos[4];     /* 0x80 (128..143) */
    float off[4];     /* 0x90 (144..159) */
    float ax;
    float ay;
    s32 val;
    s32 i;
    Part0DB8 *p;
    void *tex;

    if (D_01B06D18 > 0) {
        D_01B06D18--;
        return;
    }
    if (D_01B06D1C == 0) {
        if (D_01B06D20 > 0) {
            D_01B06D20--;
        }
        return;
    }
    D_01B06D1C--;

    ax = -2.26892805f;
    ax += func_002B3DB0(0.15707964f);
    ay = -1.5707964f;
    ay += func_002B3DB0(1.5707964f);

    {
        register float pi __asm__("$f21") = 3.1415927f;
        float a;
        func_002DD128(&mat0[0][0]);
        a = ax;
        if (a > pi) {
            a -= 6.2831855f;
        } else if (a < -3.1415927f) {
            a += 6.2831855f;
        }
        func_002DD270(&mat0[0][0], &mat0[0][0], a);
    }
    func_002DD318(&mat0[0][0], &mat0[0][0], wrap_angle(ay));

    func_01B022B8(-1, 16, &mat1[0][0]);
    func_002DCE38(&mat1[0][0], &mat1[0][0], &mat0[0][0]);

    off[0] = 0.0f;
    off[1] = 0.0f;
    off[2] = 7.0f;
    off[3] = 1.0f;
    func_002DD0C0(&mat0[0][0], &mat1[0][0]);
    mat0[3][0] = mat0[3][1] = mat0[3][2] = 0.0f;
    func_002DCE08(off, &mat0[0][0], off);

    MMI_COPY_LQ_A3(pos, mat1[3]);
    MMI_COPY_SQ_A3(pos);
    VU0_LQC2(1, 0, pos);
    VU0_LQC2(2, 0, off);
    VU0_OP("vadd.xyz $vf1, $vf1, $vf2");
    VU0_SQC2(1, 0, pos);

    val = D_01B06D14;
    for (i = 0; i < 2; i++) {
        p = func_01B013B8();
        if (p == 0) {
            return;
        }
        tex = func_002B49A0(D_01B0C730, 9, 0);
        MMI_COPY_LQ_A3(p->pos, pos);
        MMI_COPY_SQ_A3(p->pos);

        p->vel[0] = 0.0f;
        p->vel[1] = 0.0f;
        p->vel[2] = func_002B3DB0(1.5f) + 2.5f;
        p->vel[3] = 0.0f;
        func_002DCE08(p->vel, &mat1[0][0], p->vel);
        p->vel[3] = func_002B3DB0(3.1415927f);

        p->acc[0] = 0.0f;
        p->acc[1] = 0.0f;
        p->acc[2] = 0.0f;
        p->acc[3] = 1.0f;
        p->f48 = (float)val;
        func_01B059E0(p, tex);

        p->b42 = 96;
        p->b43 = func_002EFD78() % 65 + 32;
        p->b47 = 0;
        p->i60 = 8;
        p->f50 = (func_002B3DF8(1.0f) + 1.0f) * 0.3f;
        p->f54 = -20.0f;
        p->f58 = -6.0f;
        p->i5C = 0;

        p = func_01B013B8();
        if (p == 0) {
            return;
        }
        tex = *func_01B04BA8(D_01B06D38, 1);
        MMI_COPY_LQ_A3(p->pos, pos);
        MMI_COPY_SQ_A3(p->pos);

        p->vel[0] = 0.0f;
        p->vel[1] = 0.0f;
        p->vel[2] = func_002B3DB0(1.0f) + 2.0f;
        p->vel[3] = 0.0f;
        func_002DCE08(p->vel, &mat1[0][0], p->vel);
        p->vel[3] = func_002B3DB0(3.1415927f);

        p->acc[0] = 0.0f;
        p->acc[1] = 0.0f;
        p->acc[2] = 0.0f;
        p->acc[3] = 1.0f;
        p->f48 = (float)val;
        func_01B059E0(p, tex);

        p->b47 = 0;
        p->i60 = 8;
        p->f50 = (func_002B3DF8(1.0f) + 1.0f) * 0.5f;
        p->f54 = -20.0f;
        p->f58 = -6.0f;
        p->i5C = 0;
    }

    p = func_01B013B8();
    if (p == 0) {
        return;
    }
    tex = *func_01B04BA8(D_01B06D38, 2);
    MMI_COPY_LQ_A3(p->pos, pos);
    MMI_COPY_SQ_A3(p->pos);

    p->vel[0] = 0.0f;
    p->vel[1] = 0.0f;
    p->vel[2] = func_002B3DB0(1.0f) + 7.0f;
    p->vel[3] = 0.0f;
    func_002DCE08(p->vel, &mat1[0][0], p->vel);
    p->vel[3] = func_002B3DB0(3.1415927f);

    p->acc[0] = 0.0f;
    p->acc[1] = 0.2f;
    p->acc[2] = 0.0f;
    p->acc[3] = 1.0f;
    p->f48 = (float)val;
    func_01B059E0(p, tex);

    p->i60 = 8;
    p->b47 = 0;
    p->f50 = (func_002B3DF8(0.5f) + 1.0f) * 0.01f;
    p->f54 = 0.0f;
    p->f58 = 1000.0f;
    p->i5C = 0;
    p->i68 = 1;
}
