#include "color_track.h"
#include "common.h"

static inline void copy_vec_from_sp(void *dst, void *src) {
    __asm__ volatile("lq $7, %0" : : "m"(*(u_long128 *)src), "r"(dst) : "$7", "memory");
    __asm__ volatile("sq $7, 0(%0)" : : "r"(dst) : "memory");
}

typedef struct {
    u8 pad00[0xC4];
    float fC4;
    u8 padC8[0x8];
    float fD0[4];
} Sub390;

typedef struct {
    u8 pad00[0x130];
    u8 f130[0x260];
    Sub390 f390;
    u8 pad470[0x1790];
    float f1C00[4];
    u8 pad1C10[0x20];
    float f1C30[4];
    float f1C40[4];
    u8 pad1C50[0x10];
    ColorTrack f1C60;
    u8 pad1D00[0x210];
    float f1F10;
    u8 pad1F14[0xC];
    int w1F20;
} ObjA310_09494_2fd8;

extern u8 D_01B066A8[];
extern u8 D_01B0A228[];
extern ObjA310_09494_2fd8 *D_01B0A310;

extern void func_01B02D40(void);
extern void func_01B06578(void *, void *);
extern void func_01B06108(void *, void *, int, int, int, void *, float);
extern void func_01B097B8(ColorTrack *, int);
extern void func_01B044B0(int, int);

void func_01B02FD8(void)
{
    float tmp[4];
    ObjA310_09494_2fd8 *s2 = D_01B0A310;
    float f1;
    float f2;
    float *s3;
    int i;

    if (s2->w1F20 > 0) {
        func_01B02D40();
        s2->w1F20--;
        f1 = (float)s2->w1F20 / 12.0f;
    } else {
        f1 = 1.0f;
    }
    f2 = 1.0f - f1;
    s3 = s2->f1C40;
    {
        float *dst = s2->f1C00;
        float *p0 = s3;
        for (i = 0; i < 3; i++) {
            tmp[i] = p0[i] * f2 + s2->f1C30[i] * f1;
        }
        tmp[3] = 1.0f;
        copy_vec_from_sp(dst, tmp);
    }

    if (s2->w1F20 == 0) {
        Sub390 *f390 = &s2->f390;
        u8 *a228 = D_01B0A228;
        func_01B06578(a228, s2->f130);
        {
            /* DEBT(REG): Pass the scale in f12. */
            register float f12 __asm__("$f12") = 0.02f;
            /* DEBT(REG): Keep the callback address in t1. */
            register void *t1 __asm__("$9") = D_01B066A8;
            /* DEBT(REG): Use a0 for the effect manager. */
            register void *a0 __asm__("$4");
            void *a1;
            /* DEBT(REG): Use a2 for the model index. */
            register int a2 __asm__("$6");
            /* DEBT(REG): Pass zero in t0 before the setup call. */
            register int t0 __asm__("$8");
            /* DEBT(ORDER): Load the scale before forming the callback address. */
            __asm__("" : "+f"(f12));
            /* DEBT(ORDER): Form the callback address before the manager argument. */
            __asm__("" : "+r"(t1) : "f"(f12));
            a0 = a228;
            /* DEBT(ORDER): Set the manager argument before the object. */
            __asm__("" : "+r"(a0) : "r"(t1));
            a1 = f390;
            /* DEBT(ORDER): Set the object argument before the model index. */
            __asm__("" : "+r"(a1) : "r"(a0));
            a2 = 3;
            /* DEBT(ORDER): Load the model index before the zero argument. */
            __asm__("" : "+r"(a2) : "r"(a1));
            t0 = 0;
            /* DEBT(ORDER): Keep the last integer argument live until setup. */
            __asm__("" : "+r"(t0) : "r"(a2));
            func_01B06108(a0, a1, a2, 0, t0, t1, f12);
        }
        {
            /* DEBT(REG): Use v1 for the quadword destination. */
            register float *f460 __asm__("$3") = s2->f390.fD0;
            __asm__ volatile("lq $7, 0(%0)" : : "r"(s3), "r"(f460) : "$7", "memory");
            __asm__ volatile("sq $7, 0(%0)" : : "r"(f460) : "memory");
        }
        {
            ColorTrack *p = &s2->f1C60;
            u8 b83 = 0x80;
            u8 ff = 0xFF;
            u8 b98 = 0x48;
            int a1;
            float f1f10 = s2->f1F10;
            /* DEBT(ORDER): Load the angle before preparing the color channels. */
            __asm__("" : "+r"(p), "+r"(b83), "+r"(ff) : "f"(f1f10));
            f390->fC4 = f1f10;
            /* DEBT(ORDER): Keep the blend setup after the angle store. */
            __asm__("" : "+r"(b98) : : "memory");
            p->start[3] = b83;
            a1 = 0x14;
            /* DEBT(ORDER): Set the duration after the initial alpha store. */
            __asm__("" : "+r"(a1) : : "memory");
            *(volatile u8 *)&p->end[2] = ff;
            *(volatile u8 *)&p->blend = b98;
            *(volatile u8 *)&p->start[2] = ff;
            *(volatile u8 *)&p->start[1] = ff;
            *(volatile u8 *)&p->start[0] = ff;
            *(volatile u8 *)&p->end[0] = ff;
            *(volatile u8 *)&p->end[1] = ff;
            p->end[3] = 0;
            p->delay = 0;
            p->fix = 0;
            func_01B097B8(p, a1);
        }
        func_01B044B0(1, 0);
        s2->w1F20--;
    }
}
