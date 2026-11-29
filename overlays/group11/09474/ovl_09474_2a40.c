#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad000[0xC4];
    float fC4;
    u8 pad0C8[0x8];
    float vD0[4];
    u8 pad0E0[0x2C];
    void *p10C;
    u8 pad110[0x20];
} Sub9474;

typedef struct {
    Sub9474 sub0;          /* 0x000 */
    Sub9474 sub1;          /* 0x130 */
    u8 pad260[0x5F0];
    Sub9474 sub2;          /* 0x850 */
    u8 pad980[0x130];
    void *arrAB0[5];       /* 0xAB0 */
    u8 padAC4[0x20C];
    float vCD0[4];         /* 0xCD0 */
    u8 padCE0[0x1E8];
    float fEC8;            /* 0xEC8 */
} State9474;

extern u8 D_01B0A2F8[];
extern State9474 *D_01B0A480;
extern void func_01B02928(void);
extern void func_01B060D0(void *, void *, int, int, int, int, float);

static inline void copy_vec(void *dst, void *src)
{
    MMI_COPY_LQ_A3(dst, src);
    MMI_COPY_SQ_A3(dst);
}

static inline void copy_vec_v1(void *dst, void *src)
{
    register void *d __asm__("$3") = dst;
    MMI_COPY_LQ_A3(d, src);
    MMI_COPY_SQ_A3(d);
}

void func_01B02A40(void)
{
    register State9474 *s __asm__("$19") = D_01B0A480;
    register u8 *pA2F8 __asm__("$16") = D_01B0A2F8;
    Sub9474 *sub;
    register float *vCD0 __asm__("$17") = s->vCD0;
    int i;

    sub = &s->sub1;
    func_01B060D0(pA2F8, sub, 1, 0, 0, 0, 0.01f);
    copy_vec(sub->vD0, vCD0);
    {
        register float f0 __asm__("$f0") = sub->vD0[1];
        register float f1 __asm__("$f1") = s->fEC8;
        f0 -= 3000.0f;
        *(volatile float *)&sub->fC4 = f1;
        *(volatile float *)&sub->vD0[1] = f0;
    }

    sub = &s->sub0;
    __asm__("" : "+r"(sub));
    func_01B060D0(pA2F8, sub, 0, 0, 0, 0, 0.02f);
    copy_vec_v1(sub->vD0, vCD0);
    {
        register float f0 __asm__("$f0") = sub->vD0[1];
        register float f1 __asm__("$f1") = ((State9474 *)sub)->fEC8;
        f0 -= 3000.0f;
        *(volatile float *)&sub->fC4 = f1;
        *(volatile float *)&sub->vD0[1] = f0;
    }

    sub = &((State9474 *)sub)->sub2;
    __asm__("" : "+r"(sub));
    func_01B060D0(pA2F8, sub, 7, 80, 0, 0, 0.005f);
    copy_vec_v1(sub->vD0, vCD0);
    {
        register float f0 __asm__("$f0") = sub->vD0[1];
        register float f1 __asm__("$f1") = 10.0f;
        f0 += f1;
        *(volatile float *)&sub->vD0[1] = f0;
        f0 -= 3000.0f;
        f1 = s->fEC8;
        *(volatile float *)&sub->vD0[1] = f0;
        sub->fC4 = f1;
    }

    for (i = 4; i >= 0; i--) {
        s->arrAB0[i] = 0;
    }

    sub->p10C = s->arrAB0;
    *(void * volatile *)&s->arrAB0[0] = func_01B02928;
    *(void * volatile *)&s->arrAB0[2] = func_01B02928;
    *(void * volatile *)&s->arrAB0[1] = func_01B02928;
}
