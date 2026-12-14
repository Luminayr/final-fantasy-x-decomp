#include "p8_types.h"
#include "vu0.h"

#define COPY_VEC(dst, src) { MMI_COPY_LQ_A3(dst, src); MMI_COPY_SQ_A3(dst); }

typedef struct Part3008 {
    float pos[4];             /* 0x00 */
    float vel[4];             /* 0x10 */
    float acc[4];             /* 0x20 */
    u8 sub30[0x0C];           /* 0x30 */
    float f3C;                /* 0x3C */
    u8 pad40[0x0C];           /* 0x40 */
    s32 w4C;                  /* 0x4C */
    s32 w50;                  /* 0x50 */
} Part3008;

typedef struct Sub6040 {
    u8 pad00[0x210];
    u8 b210, b211, b212, b213;
    u8 pad214[0x08];
    s32 w21C;
    float f220;
    u8 pad224[0x04];
    s32 w228;
} Sub6040;

typedef struct Global3008 {
    u8 pad00[0x6040];
    Sub6040 sub6040;          /* 0x6040..0x626C */
    u8 pad626C[0x30];
    s32 w629C;                /* 0x629C */
    s32 w62A0;                /* 0x62A0 */
} Global3008;

extern Global3008 *D_01B0BD58;
extern u8 D_01B0BC30[];

extern void func_01B07368(void);
extern void func_002DD128(float (*)[4]);
extern void func_01B02FF0(float *);
extern void func_01B08C70(void *, float (*)[4], float *);
extern Part3008 *func_01B0B288(void);
extern void **func_01B07BD8(void *, s32);
extern void func_01B08A10(void *, void *);
extern float func_002B3DB0(float);
extern void func_01B08BF0(void *, void *, float *);
extern P8Task *func_01B072E8(P8TaskFn);
extern void func_01B074B0(P8Task *);

void ovl_09209_01b03008(P8Task *task)
{
    float mtx[4][4];          /* sp+0x00 */
    float pos[4];             /* sp+0x40 */
    Global3008 *g = D_01B0BD58;

    if (g->w629C > 0) {
        g->w629C--;
        if (g->w629C > 0) {
            goto active;
        }
    }
    if (g->sub6040.w228 >= 2) {
        g->sub6040.w228 -= 2;
    } else {
        func_01B07368();
        return;
    }

active:
    func_002DD128(mtx);
    mtx[2][2] = 0.03f;
    mtx[1][1] = 0.03f;
    mtx[0][0] = 0.03f;
    func_01B02FF0(pos);
    func_01B08C70(&g->sub6040, mtx, pos);

    if (g->w62A0 > 0) {
        Part3008 *p;
        g->w62A0--;
        p = func_01B0B288();
        if (p != 0) {
            func_01B08A10(p->sub30, *func_01B07BD8(D_01B0BC30, 1));
            COPY_VEC(p->pos, pos);
            p->pos[0] += func_002B3DB0(1.0f);
            p->pos[1] += func_002B3DB0(1.0f);
            p->pos[2] += func_002B3DB0(1.0f);
            p->vel[0] = func_002B3DB0(0.1f);
            p->vel[1] = func_002B3DB0(0.1f);
            p->vel[2] = func_002B3DB0(0.1f);
            p->vel[3] = func_002B3DB0(3.1415927f);
            p->acc[0] = p->vel[0] * 0.01f;
            p->acc[1] = p->vel[1] * 0.01f;
            p->acc[2] = p->vel[2] * 0.01f;
            p->acc[3] = 1.0f;
            p->f3C = (func_002B3DB0(0.2f) + 1.0f) * 0.01f;
            p->w4C = 19;
            p->w50 = 0;
        }
    }
}

void ovl_09209_01b031f8(void)
{
    float pos[4];             /* sp+0x00 */
    Global3008 *g = D_01B0BD58;
    Sub6040 *s0 = &g->sub6040;
    void *tex;

    tex = *func_01B07BD8(D_01B0BC30, 2);
    func_01B02FF0(pos);
    func_01B08BF0(s0, tex, pos);
    s0->b213 = 64;
    s0->b212 = 64;
    s0->b211 = 64;
    s0->b210 = 64;
    s0->w228 = 160;
    s0->w21C = 0;
    g->w629C = 500;
    g->w62A0 = 544;
    s0->f220 = 0.15f;
    func_01B074B0(func_01B072E8(ovl_09209_01b03008));
}
