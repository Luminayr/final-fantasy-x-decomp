#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad00[0x2B40];
    float v2B40[4];
} Work4300;

typedef struct {
    float pos[4];   /* 0x00 */
    float vel[4];   /* 0x10 */
    float acc[4];   /* 0x20 */
    u8 sub30[0x0C]; /* 0x30 */
    float f3C;      /* 0x3C */
    s32 w40;        /* 0x40 */
    u8 pad44[0x08];
    s32 w4C;        /* 0x4C */
    s32 w50;        /* 0x50 */
    s32 w54;        /* 0x54 */
    s32 w58;        /* 0x58 */
    s32 w5C;        /* 0x5C */
    u8 pad60[0x0B];
    u8 b6B;         /* 0x6B */
} Part4300;

extern Work4300 *D_01B0BC98;
extern u8 D_01B0BB70[];

extern Part4300 *func_01B0B1C8(void);
extern void **func_01B07880(void *, s32);
extern void func_01B086B8(void *, void *);

extern void func_002DD128(float *);
extern void func_002DD318(float *, float *, float);
extern void func_002DCE08(float *, float *, float *);
extern float func_002B3DB0(float);
extern float func_002B3DF8(float);

void ovl_09607_01b04300(void)
{
    float mat[4][4];
    float out[4];
    float vec[4];
    float *base = D_01B0BC98->v2B40;
    Part4300 *p;
    s32 i;

    vec[0] = 0.0f;
    vec[1] = 0.0f;
    vec[3] = 1.0f;

    i = 0;
    while (i < 3) {
        p = func_01B0B1C8();
        if (p == 0) {
            break;
        }
        func_01B086B8(p->sub30, *func_01B07880(D_01B0BB70, 5));
        func_002DD128(&mat[0][0]);
        func_002DD318(&mat[0][0], &mat[0][0], func_002B3DB0(3.14159274f));
        vec[2] = func_002B3DB0(100.0f);
        func_002DCE08(out, &mat[0][0], vec);
        {
            VU0_LQC2(1, 0, base);
            VU0_LQC2(2, 0, out);
            VU0_OP("vadd.xyz $vf1, $vf1, $vf2");
            VU0_SQC2(1, 0, p->pos);
        }
        i++;
        p->pos[1] += func_002B3DB0(30.0f) + 10.0f;
        p->vel[0] = func_002B3DB0(0.1f);
        p->vel[1] = -func_002B3DF8(0.1f);
        p->vel[2] = func_002B3DB0(0.1f);
        p->vel[3] = func_002B3DB0(3.14159274f);
        p->acc[0] = 0.0f;
        p->acc[1] = p->vel[1] * -0.01f;
        p->acc[2] = 0.0f;
        p->acc[3] = 1.0f;
        p->f3C = (func_002B3DB0(0.2f) + 1.0f) * 0.1f;
        p->w50 = 16;
        p->w54 = -16;
        p->b6B = 0;
        p->w40 = 0;
        p->w58 = 32;
        p->w5C = 0;
        __asm__ volatile("" : : "m"(p->w5C));
        p->w4C = 32;
    }
}
