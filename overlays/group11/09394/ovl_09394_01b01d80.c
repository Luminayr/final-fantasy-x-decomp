#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad000[0xEB4];
    s32 timer;    /* 0xEB4 */
    s32 maxTimer; /* 0xEB8 */
} Work1D80;

typedef struct {
    float pos[4];  /* 0x00 */
    float vel[4];  /* 0x10 */
    float acc[4];  /* 0x20 */
    u8 unk30[0x0C]; /* 0x30 */
    float scale;   /* 0x3C */
    u8 pad40[0x0C];
    s32 life;      /* 0x4C */
    s32 delay;     /* 0x50 */
    u8 pad54[0x10];
    u8 rgba0[4];   /* 0x64..0x67 */
    u8 rgba1[4];   /* 0x68..0x6B */
} Part1D80;

extern Work1D80 *D_01B097A8;
extern s32 D_01B006A8[5];
extern u8 D_01B096E0[];

extern void func_01B02B18(s32, s32, s32, float *);
extern Part1D80 *func_01B08BF8(void);
extern void **func_01B05528(void *, s32);
extern void func_01B06360(void *, void *);
extern float func_002B3DB0(float);
extern float func_002B3DF8(float);

void ovl_09394_01b01d80(void)
{
    float pos[4];
    Work1D80 *w = D_01B097A8;
    s32 alpha;
    s32 count;
    s32 i;
    s32 j;

    if (w->timer <= 0) {
        return;
    }

    w->timer--;
    alpha = (w->timer * 128) / w->maxTimer;
    count = (w->timer * 4) / w->maxTimer;

    for (i = 0; i < 5; i++) {
        func_01B02B18(-1, D_01B006A8[i], 0, pos);
        for (j = 0; j < count; j++) {
            Part1D80 *p = func_01B08BF8();
            if (p == 0) {
                return;
            }
            func_01B06360(p->unk30, *func_01B05528(D_01B096E0, 3));
            MMI_COPY_LQ_A3(p->pos, pos);
            MMI_COPY_SQ_A3(p->pos);
            p->pos[0] += func_002B3DB0(2.0f);
            p->pos[1] += func_002B3DB0(2.0f);
            p->pos[2] += func_002B3DB0(2.0f);
            p->pos[3] = 1.0f;
            p->vel[0] = func_002B3DB0(0.2f);
            p->vel[1] = -(func_002B3DF8(1.0f) + 0.2f);
            p->vel[2] = func_002B3DB0(0.2f);
            p->vel[3] = func_002B3DB0(3.1415927f);
            p->acc[0] = p->vel[0] * -0.001f;
            p->acc[1] = p->vel[1] * -0.001f;
            p->acc[2] = p->vel[2] * -0.001f;
            p->acc[3] = 1.0f;
            p->scale = (func_002B3DB0(0.7f) + 0.8f) * 0.1f;
            p->life = 32;
            p->delay = 0;
            p->rgba1[3] = alpha;

            p = func_01B08BF8();
            if (p == 0) {
                return;
            }
            func_01B06360(p->unk30, *func_01B05528(D_01B096E0, 2));
            MMI_COPY_LQ_A3(p->pos, pos);
            MMI_COPY_SQ_A3(p->pos);
            p->pos[0] += func_002B3DB0(2.0f);
            p->pos[1] += func_002B3DB0(2.0f);
            p->pos[2] += func_002B3DB0(2.0f);
            p->pos[3] = 1.0f;
            p->vel[0] = func_002B3DB0(0.2f);
            p->vel[1] = -(func_002B3DF8(1.0f) + 0.2f);
            p->vel[2] = func_002B3DB0(0.2f);
            p->vel[3] = func_002B3DB0(3.1415927f);
            p->acc[0] = p->vel[0] * -0.001f;
            p->acc[1] = p->vel[1] * -0.001f;
            p->acc[2] = p->vel[2] * -0.001f;
            p->acc[3] = 1.0f;
            p->scale = (func_002B3DB0(0.7f) + 0.8f) * 0.1f;
            p->life = 32;
            p->delay = 32;
            p->rgba0[0] = 128;
            p->rgba0[1] = 96;
            p->rgba0[2] = 128;
            p->rgba0[3] = alpha;
            p->rgba1[0] = 128;
            p->rgba1[1] = 96;
            p->rgba1[2] = 128;
            p->rgba1[3] = 0;
        }
    }
}
