#include "common.h"

extern void func_002D02E8(void *, s32, s32, s32);
extern s32 func_002D0570(s32);
extern void func_01B10B58(void *);
extern void func_01B12B10(void *);
extern void func_01B15AE8(void *);
extern void func_01B16B40(void *);

extern void *D_01B0070C;
extern u8 D_01B00BB0[];
extern u8 D_01B00940[];
extern u8 D_01B00BF0[];
extern void *D_01B17EB4;
extern u8 D_01B17E88[];

typedef struct {
    void *p00;
    u8 *p04;
} Ctx69D8;

typedef struct {
    void *a;
    void *b;
    void *c;
    void *d;
    void *e;
    void *f;
} Args6;

void func_01B069D8(Ctx69D8 *a0) {
    union {
        Args6 p;
        struct {
            u8 pad[0x10];
            Args6 q;
        } u;
    } arg;
    void *tmp;
    u8 *s = a0->p04;

retry:
    switch (*(u32 *)(s + 0x1C)) {
        case 0:
            *(s32 *)(s + 0x18) = 0xB0;
            (*(u32 *)(s + 0x1C))++;
            /* fallthrough */
        case 1:
            if (*(s32 *)(s + 0x18) <= 0) {
                (*(u32 *)(s + 0x1C))++;
            }
            break;
        case 2:
            *(float *)(s + 0x4C) *= 0.5f;
            if (*(float *)(s + 0x4C) <= 1.0f) {
                *(u32 *)(s + 0x1C) = 10;
            }
            break;
        case 10:
            func_002D02E8(D_01B0070C, 11, 20, 2);
            {
                register u32 st __asm__("$3") = *(u32 *)(s + 0x1C);
                *(u32 *)(s + 0x1C) = st + 1;
            }
            /* fallthrough */
        case 11:
            if (func_002D0570(2) == 0) {
                u8 *s1 = s + 0x50;
                u8 *s2 = s + 0x1D0;
                arg.p.a = s1;
                arg.p.b = D_01B00BB0;
                func_01B10B58(&arg.p);

                {
                    register float f1 __asm__("$f1") = 1.0f;
                    register Args6 *q __asm__("$2") = &arg.u.q;
                    register float f0 __asm__("$f0") = 15.75f;
                    __asm__ volatile("" : "+f"(f1), "+r"(q), "+f"(f0));
                    {
                        register void *e __asm__("$3") = D_01B00940;
                        register void *c __asm__("$6") = *(void **)(s + 0x1AC);
                        register void *d __asm__("$5") = *(void **)(s + 0x1C0);
                        register Args6 *a0q __asm__("$4") = q;
                        __asm__ volatile("" : "+r"(e), "+r"(c), "+r"(d), "+r"(a0q));
                        *(volatile float *)(s + 0x78) = f1;
                        *(volatile float *)(s + 0x7C) = f0;
                        *(void * volatile *)&q->b = D_01B00BB0;
                        *(void * volatile *)&arg.u.q.c = c;
                        *(void * volatile *)&arg.u.q.d = d;
                        *(void * volatile *)&q->e = e;
                        *(void * volatile *)&arg.u.q.f = s1;
                        *(volatile float *)(s + 0x70) = f1;
                        *(volatile float *)(s + 0x74) = f1;
                        arg.u.q.a = s2;
                        func_01B12B10(a0q);
                    }
                }

                arg.p.a = s + 0x420;
                arg.p.b = D_01B00BF0;
                arg.p.c = s2;
                arg.p.d = D_01B17EB4;
                arg.p.e = D_01B17E88;
                arg.p.f = (void *)4;
                func_01B15AE8(&arg.p);

                (*(u32 *)(s + 0x1C))++;
            }
            break;
        case 12:
            *(u32 *)(s + 0x1C) = 10000;
            goto retry;
        case 10000: {
            u32 f = *(u32 *)(s + 0x408) & 4;
            __asm__("" : "+r"(f));
            if (f & *(u32 *)(s + 0x508)) {
                tmp = a0->p00;
                func_01B16B40(&tmp);
                *(u32 *)(s + 0x1C) = 20000;
            }
            break;
        }
    }
    (*(s32 *)(s + 0x18))--;
}
