#include "common.h"

extern void func_01B04698(void *);
extern void func_01B047E8(void *);
extern void func_002DD0B0(void *, void *);
extern void func_01B05CD8(void *);
extern void func_002DD038(void *, void *, void *);
extern void func_002DD068(void *, void *, float);
extern void func_002DD020(void *, void *, void *);
extern void func_001CE050(void *, s32);
extern void func_01B05A70(void *);
extern void func_01B08CA8(void *);
extern void func_01B0AA58(void *);
extern void func_01B0DA30(void *);
extern void func_01B0D1C0(void *);
extern void func_01B0D188(void *);
extern void func_001C5E90(void *, u32, s32);
extern void func_001CE2F0(void *, s32);
extern void func_01B0EA88(void *);

extern u8 D_01B008F0[];
extern u8 D_01B00B14;
extern u8 D_01B00B18[];
extern u8 D_01B008C0[];
extern u8 D_01B00B38[];
extern void *D_01B0FDFC;
extern u8 D_01B0FDD0[];
extern void *D_01B00708;
extern void *D_01B0073C;
extern u8 D_01B00748;

typedef struct {
    void *p00;
    u8 *p04;
} Ctx3310;

typedef struct {
    void *a;
    void *b;
    void *c;
    void *d;
    void *e;
    void *f;
} Args6;

typedef struct {
    void *a;
    void *b;
    float c;
} Args3F;

typedef struct {
    void *a;
    u8 pad04;
    u8 b;
} Args2B;

void func_01B03310(Ctx3310 *a0) {
    float vec[4];
    union {
        Args6 p;
        Args3F pf;
        Args2B pb;
        struct {
            u8 pad[0x10];
            Args6 q;
        } u;
    } arg;
    void *tmp0;
    void *tmp1;
    u8 *s = a0->p04;

retry:
    switch (*(u32 *)(s + 0x18)) {
        case 0:
            *(s32 *)(s + 0x20) = 0x1B;
            (*(u32 *)(s + 0x18))++;
            /* fallthrough */
        case 1:
            if (*(s32 *)(s + 0x20) <= 0) {
                *(u32 *)(s + 0x18) = 10;
                goto retry;
            }
            break;
        case 10: {
            register void *b __asm__("$5") = *(void **)(s + 0x38);
            register void *a __asm__("$2") = s + 0x120;
            register Args3F *pf __asm__("$3") = &arg.pf;
            arg.pf.a = a;
            arg.pf.b = b;
            pf->c = 0.25f;
            func_01B04698(pf);

            *(s32 *)(s + 0x110) -= 0x1800;
            *(s32 *)(s + 0x20) = 0x11A;
            (*(u32 *)(s + 0x18))++;
            /* fallthrough */
        }
        case 11:
            if (*(s32 *)(s + 0x20) <= 0) {
                *(u32 *)(s + 0x18) = 20;
                goto retry;
            }
            break;
        case 20: {
            Args3F *pf = &arg.pf;
            u8 *s1;
            pf->b = D_01B008F0;
            s1 = s + 0x120;
            pf->c = 1.0f;
            arg.pf.a = s1;
            func_01B04698(pf);

            arg.pb.a = s1;
            arg.pb.b = D_01B00B14;
            func_01B047E8(&arg.pb);

            func_002DD0B0(s + 0x40, s + 0x2C0);

            arg.p.a = *(void **)(s + 0x30);
            arg.p.b = vec;
            func_01B05CD8(&arg.p);

            func_002DD038(s + 0x50, vec, s + 0x40);
            *(s32 *)(s + 0x20) = 4;
            *(float *)(s + 0x2C) = 0.0f;
            (*(u32 *)(s + 0x18))++;
            /* fallthrough */
        }
        case 21:
            *(float *)(s + 0x2C) += 0.2f;
            func_002DD068(vec, s + 0x50, *(float *)(s + 0x2C));
            func_002DD020(s + 0x2C0, s + 0x40, vec);
            *(float *)(s + 0x2CC) = 1.0f;
            if (*(s32 *)(s + 0x20) == 0) {
                func_001CE050(*(void **)(*(u8 **)(s + 0x30) + 0x54), 0x49);
            }
            if (*(float *)(s + 0x2C) >= 1.0f) {
                func_002DD020(s + 0x2C0, s + 0x40, s + 0x50);
                *(float *)(s + 0x2CC) = 1.0f;
                *(u32 *)(s + 0x18) = 30;
                goto retry;
            }
            break;
        case 30: {
            Args6 *p;
            u8 *s3 = s + 0x90;
            u8 *s4 = s + 0xC0;
            u8 *s5 = s + 0x2E0;
            u8 *s6 = s + 0x530;
            tmp0 = *(void **)(s + 0x30);
            func_01B05A70(&tmp0);

            p = &arg.p;
            arg.p.a = s3;
            p->b = D_01B00B18;
            func_01B08CA8(p);

            func_002DD0B0(s + 0xB0, s + 0x2C0);

            {
                float y = *(volatile float *)(s + 0xB4);
                arg.p.a = s4;
                y -= 0.2f;
                p->b = D_01B00B18;
                *(float *)(s + 0xB4) = y;
                func_01B08CA8(p);
            }

            {
                void *c8f0;
                {
                    register float f0 __asm__("$f0") = 1.0f;
                    __asm__ volatile("" : "+f"(f0));
                    {
                        register void *e __asm__("$2") = D_01B008C0;
                        register float f1 __asm__("$f1") = 0.8f;
                        {
                            register Args6 *q __asm__("$3") = &arg.u.q;
                            __asm__("" : "+r"(q) : "f"(f1));
                            *(void * volatile *)&arg.u.q.a = s5;
                            *(volatile float *)(s + 0xE8) = f0;
                            __asm__ volatile("" : "+f"(f1));
                            c8f0 = D_01B008F0;
                            *(float *)(s + 0xEC) = f1;
                            *(void * volatile *)&q->e = e;
                            __asm__ volatile("" : "+r"(q) : "m"(*(float *)(s + 0xEC)));
                            {
                                register Args6 *a0q __asm__("$4") = q;
                                __asm__ volatile("" : "+r"(a0q));
                                *(void * volatile *)&arg.u.q.f = s4;
                                *(volatile float *)(s + 0xE0) = f0;
                                *(volatile float *)(s + 0xE4) = f0;
                                *(void * volatile *)&q->b = D_01B00B18;
                                *(void * volatile *)&q->c = c8f0;
                                arg.u.q.d = s3;
                                func_01B0AA58(a0q);
                            }
                        }
                    }
                }

                {
                    register void *d __asm__("$7") = D_01B0FDFC;
                    register void *b __asm__("$3") = D_01B00B38;
                    register void *a __asm__("$2") = s + 0x430;
                    __asm__ volatile("" : "+r"(d), "+r"(b), "+r"(a));
                    {
                        register void *e __asm__("$5") = D_01B0FDD0;
                        *(void * volatile *)&arg.p.a = a;
                        __asm__ volatile("" : "+r"(e));
                        *(void * volatile *)&p->b = b;
                        {
                            register void *f __asm__("$6") = (void *)2;
                            __asm__ volatile("" : "+r"(f));
                            *(void * volatile *)&arg.p.c = s5;
                            {
                                register Args6 *a0p __asm__("$4") = p;
                                __asm__ volatile("" : "+r"(a0p));
                                *(void * volatile *)&arg.p.d = d;
                                *(void * volatile *)&p->e = e;
                                p->f = f;
                                func_01B0DA30(a0p);
                            }
                        }
                    }
                }

                {
                    register void *e __asm__("$3") = D_01B00708;
                    register void *f __asm__("$5") = (void *)1;
                    __asm__ volatile("" : "+r"(f), "+r"(e));
                    {
                        register Args6 *a0p __asm__("$4") = p;
                        __asm__ volatile("" : "+r"(a0p));
                        *(void * volatile *)&p->b = D_01B00B18;
                        *(void * volatile *)&p->c = c8f0;
                        *(void * volatile *)&arg.p.d = s3;
                        *(void * volatile *)&arg.p.e = e;
                        *(void * volatile *)&p->f = f;
                        arg.p.a = s6;
                        func_01B0D1C0(a0p);
                    }
                }
            }

            arg.p.a = s6;
            arg.p.b = 0;
            func_01B0D188(p);

            func_001C5E90(D_01B0073C, D_01B00748, 2);
            {
                register u8 *v1 __asm__("$3") = *(u8 **)(s + 0x30);
                func_001CE2F0(*(void **)(v1 + 0x54), 5);
            }
            *(u32 *)(s + 0x18) = 10000;
            break;
        }
        case 10000:
            tmp1 = a0->p00;
            func_01B0EA88(&tmp1);
            *(u32 *)(s + 0x18) = 20000;
            break;
    }
    (*(s32 *)(s + 0x20))--;
}
