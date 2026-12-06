#include "common.h"
#include "vu0.h"

typedef struct {
    float pos[4];   /* 0x00 */
    float vel[4];   /* 0x10 */
    float acc[4];   /* 0x20 */
    u8 sub30[0x0C]; /* 0x30 */
    float f3C;      /* 0x3C */
    u8 pad40[0x0C];
    s32 w4C;        /* 0x4C */
    s32 w50;        /* 0x50 */
    u8 pad54[0x13];
    u8 b67;         /* 0x67 */
    u8 pad68[0x03];
    u8 b6B;         /* 0x6B */
} Part1330;

extern u8 D_01B0DBB0[];

extern float func_01B01880(s32);
extern void func_01B019A8(s32, float *, s32);
extern void func_01B05690(void *, void *);
extern Part1330 *func_01B07E00(void);

extern void func_002DD128(float *);
extern void func_002DD318(float *, float *, float);
extern void func_002DCE08(float *, float *, float *);
extern void func_002DCE38(float *, float *, float *);
extern float func_002B3DB0(float);
extern float func_002B3DF8(float);
extern void *func_002B49A0(void *, s32, s32);

void ovl_09360_01b01330(void)
{
    float m0[4][4];
    float m1[4][4];
    float base[4];
    float off[4];
    float ang;
    Part1330 *p;
    s32 i;

    ang = func_01B01880(-1);
    func_01B019A8(-1, base, 3);

    func_002DD128(&m1[0][0]);
    func_002DD318(&m1[0][0], &m1[0][0], ang);
    off[0] = 8.0f;
    off[2] = 20.0f;
    off[1] = 0.0f;
    off[3] = 0.0f;
    func_002DCE08(off, &m1[0][0], off);
    {
        VU0_LQC2(1, 0, base);
        VU0_LQC2(2, 0, off);
        VU0_OP("vadd.xyz $vf1, $vf1, $vf2");
        VU0_SQC2(1, 0, base);
    }

    func_002DD128(&m0[0][0]);
    m0[2][2] = 1.2f;
    func_002DD318(&m0[0][0], &m0[0][0], ang);

    for (i = 0; i < 28; ) {
        float sc;
        float f;
        p = func_01B07E00();
        if (p == 0) {
            break;
        }
        i++;
        off[0] = 0.0f;
        off[1] = 0.0f;
        off[2] = func_002B3DF8(30.0f) + 15.0f;
        off[3] = 0.0f;
        func_002DD128(&m1[0][0]);
        func_002DD318(&m1[0][0], &m1[0][0], func_002B3DB0(3.14159274f));
        func_002DCE38(&m1[0][0], &m0[0][0], &m1[0][0]);
        func_002DCE08(off, &m1[0][0], off);
        sc = func_002B3DF8(0.02f);
        func_01B05690(p->sub30, func_002B49A0(D_01B0DBB0, 9, 1));
        p->pos[0] = base[0] + off[0];
        p->pos[1] = base[1] - 8.0f;
        p->pos[2] = base[2] + off[2];
        p->pos[3] = 1.0f;
        p->acc[0] = 0.0f;
        p->acc[1] = -func_002B3DF8(0.02f);
        p->acc[2] = 0.0f;
        p->acc[3] = 1.0f;
        p->vel[0] = off[0] * sc;
        p->vel[1] = 0.0f;
        p->vel[2] = off[2] * sc;
        p->vel[3] = func_002B3DB0(3.14159274f);
        f = func_002B3DF8(0.5f) + 1.0f;
        p->b67 = 96;
        p->b6B = 0;
        p->w4C = 32;
        p->w50 = 32;
        p->f3C = f * 0.5f;
    }
}
