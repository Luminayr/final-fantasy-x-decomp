#include "common.h"

extern void func_01B05F08(void *);
extern void func_01B04490(void *);
extern void func_01B0C310(void *);
extern void func_01B09178(void *);
extern void func_01B03168(void *, void *);
extern void func_01B03740(void *, void *, void *, void *);
extern void func_01B0D1C0(void *);
extern void func_01B0D188(void *);
extern void func_01B05728(void *);
extern void func_01B09708(void *);
extern void func_01B08CA8(void *);
extern void func_01B0AA58(void *);
extern void func_01B0DA30(void *);
extern void func_01B02DB0(void *, void *, void *);
extern void func_01B0D9C0(void *);
extern void func_001C5E90(void *, u32, s32);
extern void func_01B0DB88(void *);
extern void func_01B0DA80(void *);
extern void func_01B04478(void *);
extern void func_01B060B0(void *);
extern void func_01B05FA8(void *);
extern void func_01B0EA88(void *);

extern u8 D_01B00B18[];
extern u8 D_01B00B38[];
extern u8 D_01B00860[];
extern u8 D_01B00890[];
extern u8 D_01B008C0[];
extern u8 D_01B008F0[];
extern void *D_01B00708;
extern void *D_01B0073C;
extern u8 D_01B00748;
extern void *D_01B0FDFC;
extern u8 D_01B0FDD0[];

typedef struct {
    void *p00;
    u8 *p04;
} Ctx3900;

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
    void *c;
    u8 d;
} Args4B;

typedef struct {
    void *a;
    u8 b;
} Args2B;

typedef struct {
    void *a;
    void *b;
    s16 c;
} Args3H;

void func_01B03900(Ctx3900 *a0) {
    float vec[4];
    union {
        Args6 p;
        Args4B pb;
        Args2B p2b;
        Args3H ph;
        struct {
            u8 pad[0x10];
            Args6 q;
        } u;
    } arg;
    void *tmp0;
    void *tmp1;
    void *tmp2;
    void *tmp3;
    void *tmp4;
    void *tmp5;
    u8 *s = a0->p04;

retry:
    switch (*(u32 *)(s + 0x18)) {
        case 0: {
            register Args6 *p __asm__("$16");
            register u8 *s3 __asm__("$19");
            register u8 *s2 __asm__("$18");
            register u8 *s4 __asm__("$20");
            register u8 *s6 __asm__("$22");
            u8 *pf50;
            register u8 *s1 __asm__("$17");
            {
                register u8 *v0 __asm__("$2") = (u8 *)0x01B00000;
                register void *c73c __asm__("$3");
                __asm__ volatile("" : "+r"(v0));
                s1 = (u8 *)0x01B00000;
                __asm__ volatile("" : "+r"(s1));
                p = &arg.p;
                __asm__ volatile("" : "+r"(p));
                s1 += 0xB18;
                __asm__ volatile("" : "+r"(s1));
                c73c = *(void **)(v0 + 0x73C);
                __asm__ volatile("" : "+r"(c73c));
                s3 = s + 0x30;
                __asm__ volatile("" : "+r"(s3));
                *(void * volatile *)&p->b = s1;
                {
                    register u8 *v0_ __asm__("$2") = s + 0xF50;
                    register Args6 *a0p __asm__("$4") = p;
                    __asm__ volatile("" : "+r"(v0_));
                    __asm__ volatile("" : "+r"(a0p));
                    *(void * volatile *)&arg.pb.c = c73c;
                    *(void * volatile *)&arg.pb.a = s3;
                    __asm__ volatile("" : : "m"(arg.pb.a));
                    s2 = s + 0xD0;
                    __asm__ volatile("" : "+r"(s2));
                    *(volatile u8 *)&arg.pb.d = 0;
                    s4 = s + 0x3E0;
                    __asm__ volatile("" : "+r"(s4));
                    pf50 = v0_;
                    __asm__ volatile("" : : "r"(pf50));
                    s6 = s + 0xF90;
                    func_01B05F08(a0p);
                }
            }

            {
                register u8 *v0 __asm__("$2");
                register Args6 *a0p __asm__("$4");
                *(void * volatile *)&p->b = s1;
                __asm__ volatile("" : : "m"(p->b));
                v0 = (u8 *)0x01B00000;
                __asm__ volatile("" : "+r"(v0));
                a0p = p;
                __asm__ volatile("" : "+r"(a0p));
                *(void * volatile *)&arg.pb.a = s2;
                {
                    register void *c __asm__("$3") = (void *)(u32)*(u8 *)(v0 + 0x748);
                    __asm__ volatile("" : "+r"(c));
                    *(volatile u8 *)&arg.pb.d = 0;
                    __asm__("" : "+r"(c) : "m"(arg.pb.d));
                    arg.pb.c = c;
                    func_01B05F08(a0p);
                }
            }

            arg.p.a = s + 0xF20;
            p->b = D_01B00B38;
            {
                register void *d __asm__("$5") = (void *)0xFF;
                p->d = d;
            }
            arg.p.c = s2;
            func_01B04490(p);

            {
                Args6 *q = &arg.u.q;
                arg.u.q.a = s4;
                q->c = D_01B00860;
                q->d = D_01B008C0;
                q->e = D_01B00890;
                q->b = s1;
                func_01B0C310(q);
            }

            __asm__("" : : : "$21", "$23");
            {
                register u32 v0 __asm__("$2") = *(u32 *)(s + 0x88);
                register u32 v1 __asm__("$3") = 0x46;
                register void *c __asm__("$5") = *(void **)(s + 0x128);
                register void *d __asm__("$6") = (void *)0x11;
                __asm__ volatile("" : "+r"(v0));
                __asm__ volatile("" : "+r"(v1));
                __asm__ volatile("" : "+r"(c));
                __asm__ volatile("" : "+r"(d));
                *(volatile u32 *)(s + 0x530) = v0;
                {
                    register Args6 *a0p __asm__("$4") = p;
                    __asm__ volatile("" : "+r"(a0p) : "m"(*(u32 *)(s + 0x530)));
                    *(volatile u32 *)(s + 0x534) = v1;
                    *(void * volatile *)&arg.p.c = c;
                    *(void * volatile *)&p->d = d;
                    {
                        register void *t __asm__("$3");
                        __asm__ volatile("" : : "m"(p->d));
                        t = pf50;
                        __asm__ volatile("" : "+r"(t));
                        *(void * volatile *)&arg.p.a = t;
                        p->b = s1;
                        func_01B09178(a0p);
                    }
                }
            }

            func_01B03168(s + 0xFD0, s3);
            {
                register void *a3 __asm__("$7") = s4;
                __asm__("" : "+r"(a3));
                func_01B03740(s + 0x11E0, s2, s3, a3);
            }

            p->b = s1;
            p->c = D_01B008F0;
            arg.p.d = pf50;
            arg.p.e = D_01B00708;
            arg.p.a = s6;
            arg.p.f = 0;
            func_01B0D1C0(p);

            arg.p.a = s6;
            arg.p.b = 0;
            func_01B0D188(p);

            *(u32 *)(s + 0x18) = 10;
            break;
        }
        case 10:
            arg.p2b.a = s + 0xD0;
            arg.p2b.b = 0xFF;
            func_01B05728(&arg.p2b);
            *(s32 *)(s + 0x20) = 50;
            (*(u32 *)(s + 0x18))++;
            /* fallthrough */
        case 11:
            if (*(s32 *)(s + 0x20) <= 0) {
                register Args6 *p __asm__("$16");
                register u8 *s1 __asm__("$17");
                register u8 *s2 __asm__("$18");
                register u8 *s6 __asm__("$22");
                register u8 *s7 __asm__("$23");
                u8 *p590;
                register u8 *s5 __asm__("$21");
                register u8 *s3 __asm__("$19");

                {
                    register u8 *v0 __asm__("$2") = (u8 *)0x01B00000;
                    register u8 *v1 __asm__("$3");
                    __asm__ volatile("" : "+r"(v0));
                    v1 = (u8 *)0x01B00000;
                    __asm__ volatile("" : "+r"(v1));
                    p = &arg.p;
                    __asm__ volatile("" : "+r"(p));
                    v0 += 0x860;
                    __asm__ volatile("" : "+r"(v0));
                    v1 += 0x890;
                    __asm__ volatile("" : "+r"(v1));
                    *(void * volatile *)&p->c = v0;
                    *(void * volatile *)&p->e = v1;
                    __asm__ volatile("" : : "m"(p->e));
                    s1 = s + 0x280;
                    __asm__ volatile("" : "+r"(s1));
                    v1 = s + 0x590;
                    __asm__ volatile("" : "+r"(v1));
                    s3 = (u8 *)0x01B00000;
                    __asm__ volatile("" : "+r"(s3));
                    v0 = (u8 *)0x01B00000;
                    __asm__ volatile("" : "+r"(v0));
                    s3 += 0xB18;
                    __asm__ volatile("" : "+r"(s3));
                    *(void * volatile *)&arg.p.a = s1;
                    v0 += 0x8C0;
                    __asm__ volatile("" : "+r"(v0));
                    p590 = v1;
                    __asm__ volatile("" : : "r"(p590));
                    {
                        register Args6 *a0p __asm__("$4") = p;
                        __asm__ volatile("" : "+r"(a0p));
                        *(void * volatile *)&p->b = s3;
                        s2 = s + 0x540;
                        __asm__ volatile("" : "+r"(s2));
                        *(void * volatile *)&p->d = v0;
                        s6 = s + 0x1D0;
                        func_01B0C310(a0p);
                    }
                }

                {
                    register float f21 __asm__("$f21") = 1.65f;
                    __asm__ volatile("" : "+f"(f21));
                    *(u32 *)(s + 0x3D4) = 12;
                    *(u32 *)(s + 0x3D0) = *(u32 *)(s + 0x88);
                    s7 = s + 0x9E0;
                    s5 = s + 0xB30;

                    arg.p.a = s2;
                    p->b = s3;
                    arg.p.c = s1;
                    func_01B09708(p);

                    {
                        register float f20 __asm__("$f20") = -0.14f;
                        register float f0 __asm__("$f0") = -0.4f;
                        register Args6 *a0p __asm__("$4") = p;
                        __asm__("" : "+f"(f0) : "f"(f20));
                        __asm__ volatile("" : "+r"(a0p) : "f"(f0));
                        *(volatile float *)(s + 0x570) = f21;
                        *(volatile float *)(s + 0x574) = f20;
                        *(volatile float *)(s + 0x578) = f0;
                        *(void * volatile *)&arg.p.c = s1;
                        {
                            register void *t __asm__("$3");
                            __asm__ volatile("" : : "m"(arg.p.c));
                            t = p590;
                            __asm__("" : "+r"(t));
                            arg.p.a = t;
                        }
                        p->b = s3;
                        func_01B09708(a0p);

                        *(float *)(s + 0x5C0) = f21;
                        *(float *)(s + 0x5C4) = f20;
                        *(float *)(s + 0x5C8) = 0.4f;
                    }
                }

                arg.p.a = s6;
                p->b = s3;
                func_01B08CA8(p);

                {
                    register float f0 __asm__("$f0") = 1.0f;
                    register u8 *c8f0 __asm__("$20");
                    register float f1 __asm__("$f1");
                    __asm__ volatile("" : "+f"(f0));
                    c8f0 = (u8 *)0x01B00000;
                    __asm__ volatile("" : "+r"(c8f0));
                    f1 = 0.7f;
                    __asm__ volatile("" : "+f"(f1));
                    {
                        register u8 *e __asm__("$2") = (u8 *)0x01B00000;
                        __asm__ volatile("" : "+r"(e));
                        *(void * volatile *)&arg.p.a = s7;
                        c8f0 += 0x8F0;
                        __asm__ volatile("" : "+r"(c8f0));
                        *(volatile float *)(s + 0x1F8) = f0;
                        e += 0x8C0;
                        __asm__ volatile("" : "+r"(e));
                        *(volatile float *)(s + 0x1FC) = f1;
                        {
                            register Args6 *a0p __asm__("$4") = p;
                            __asm__ volatile("" : "+r"(a0p));
                            *(void * volatile *)&arg.p.d = s2;
                            *(volatile float *)(s + 0x1F0) = f0;
                            *(volatile float *)(s + 0x1F4) = f0;
                            *(void * volatile *)&p->b = s3;
                            *(void * volatile *)&p->c = c8f0;
                            *(void * volatile *)&p->e = e;
                            arg.p.f = s6;
                            func_01B0AA58(a0p);
                        }
                    }

                    {
                        register u8 *v0 __asm__("$2") = (u8 *)0x01B10000;
                        register u8 *b38 __asm__("$17");
                        register void *d __asm__("$3");
                        register u8 *fdd0 __asm__("$18");
                        __asm__ volatile("" : "+r"(v0));
                        b38 = (u8 *)0x01B00000;
                        __asm__ volatile("" : "+r"(b38));
                        d = *(void **)(v0 - 516);
                        __asm__ volatile("" : "+r"(d));
                        fdd0 = (u8 *)0x01B10000;
                        __asm__ volatile("" : "+r"(fdd0));
                        v0 = s + 0x5E0;
                        __asm__ volatile("" : "+r"(v0));
                        *(void * volatile *)&arg.p.c = s7;
                        *(void * volatile *)&arg.p.d = d;
                        __asm__ volatile("" : "+r"(b38) : "m"(arg.p.d));
                        b38 += 0xB38;
                        __asm__ volatile("" : "+r"(b38));
                        *(void * volatile *)&arg.p.a = v0;
                        fdd0 -= 560;
                        __asm__ volatile("" : "+r"(fdd0) : "m"(arg.p.a));
                        {
                            register void *f __asm__("$3") = (void *)1;
                            register Args6 *a0p __asm__("$4") = p;
                            __asm__ volatile("" : "+r"(f));
                            __asm__ volatile("" : "+r"(a0p));
                            *(void * volatile *)&p->b = b38;
                            *(void * volatile *)&p->e = fdd0;
                            __asm__("" : "+r"(f) : "m"(p->e));
                            p->f = f;
                            func_01B0DA30(a0p);
                        }

                        {
                            register u8 *e __asm__("$3");
                            *(void * volatile *)&arg.p.a = s5;
                            e = (u8 *)0x01B00000;
                            __asm__ volatile("" : "+r"(e) : "m"(arg.p.a));
                            *(void * volatile *)&p->b = s3;
                            e += 0x8C0;
                            __asm__ volatile("" : "+r"(e));
                            *(void * volatile *)&p->c = c8f0;
                            {
                                register Args6 *a0p __asm__("$4") = p;
                                __asm__ volatile("" : "+r"(a0p));
                                *(void * volatile *)&arg.p.d = p590;
                                *(void * volatile *)&p->e = e;
                                arg.p.f = s6;
                                func_01B0AA58(a0p);
                            }
                        }

                        {
                            register void *d2 __asm__("$3") = D_01B0FDFC;
                            register Args6 *a0p __asm__("$4") = p;
                            __asm__ volatile("" : "+r"(d2), "+r"(a0p));
                            *(void * volatile *)&arg.p.a = s + 0x6E0;
                            *(void * volatile *)&p->b = b38;
                            *(void * volatile *)&arg.p.d = d2;
                            *(void * volatile *)&arg.p.c = s5;
                            *(void * volatile *)&p->e = fdd0;
                            {
                                register void *f __asm__("$3") = (void *)1;
                                __asm__("" : "+r"(f) : "m"(p->e));
                                p->f = f;
                            }
                            func_01B0DA30(a0p);
                        }
                    }
                }

                *(u32 *)(s + 0x18) = 20;
                goto retry;
            }
            break;
        case 20:
            *(u32 *)(s + 0x18) = 21;
            *(s32 *)(s + 0x20) = 10;
            /* fallthrough */
        case 21:
            if (*(s32 *)(s + 0x20) <= 0) {
                Args6 *p = &arg.p;
                register u8 *s3 __asm__("$19") = s + 0x170;
                u8 *s2 = s + 0x1A0;
                register u8 *s4 __asm__("$20") = s + 0xC80;

                arg.p.a = s3;
                p->b = D_01B00B18;
                func_01B08CA8(p);

                {
                    register float f1 __asm__("$f1") = -3.0f;
                    register float f0 __asm__("$f0") = 12.0f;
                    __asm__("" : "+f"(f1), "+f"(f0));
                    *(volatile float *)(s + 0x19C) = 1.0f;
                    *(volatile float *)(s + 0x190) = f0;
                    *(volatile float *)(s + 0x198) = f1;
                    *(volatile float *)(s + 0x194) = f1;
                }

                arg.p.a = s2;
                p->b = D_01B00B18;
                func_01B08CA8(p);

                {
                    register float f0 __asm__("$f0") = 0.08f;
                    __asm__ volatile("" : "+f"(f0));
                    {
                        register void *c __asm__("$3") = s + 0x3E0;
                        __asm__ volatile("" : "+r"(c));
                        *(volatile float *)(s + 0x1C8) = 1.0f;
                        {
                            register void *e __asm__("$2") = D_01B008C0;
                            *(volatile float *)(s + 0x1C0) = 1.0f;
                            *(volatile float *)(s + 0x1C4) = 1.0f;
                            {
                                register Args6 *a0p __asm__("$4") = p;
                                __asm__ volatile("" : "+r"(a0p));
                                *(volatile float *)(s + 0x1CC) = f0;
                                *(void * volatile *)&p->b = D_01B00B18;
                                *(void * volatile *)&arg.p.c = c;
                                *(void * volatile *)&arg.p.d = s3;
                                *(void * volatile *)&p->e = e;
                                *(void * volatile *)&arg.p.f = s2;
                                arg.p.a = s4;
                                func_01B0AA58(a0p);
                            }
                        }
                    }
                }

                {
                    register void *d __asm__("$7") = D_01B0FDFC;
                    register void *b __asm__("$3") = D_01B00B38;
                    register void *a __asm__("$2") = s + 0x7E0;
                    __asm__ volatile("" : "+r"(d), "+r"(b), "+r"(a));
                    {
                        register void *e __asm__("$5") = D_01B0FDD0;
                        *(void * volatile *)&arg.p.a = a;
                        __asm__ volatile("" : "+r"(e));
                        *(void * volatile *)&p->b = b;
                        {
                            register void *f __asm__("$6") = (void *)3;
                            __asm__ volatile("" : "+r"(f));
                            *(void * volatile *)&arg.p.c = s4;
                            {
                                register Args6 *a0p __asm__("$4") = p;
                                __asm__ volatile("" : "+r"(a0p));
                                *(void * volatile *)&arg.p.d = d;
                                *(void * volatile *)&p->e = e;
                                __asm__("" : "+r"(f) : "m"(p->e));
                                p->f = f;
                                func_01B0DA30(a0p);
                            }
                        }
                    }
                }

                *(u32 *)(s + 0x18) = 30;
                goto retry;
            }
            break;
        case 30:
            *(u32 *)(s + 0x18) = 31;
            *(s32 *)(s + 0x20) = 14;
            /* fallthrough */
        case 31:
            if (*(s32 *)(s + 0x20) <= 0) {
                func_01B02DB0(s + 0x1750, s + 0x3E0, s + 0x170);
                *(u32 *)(s + 0x18) = 50;
                goto retry;
            }
            break;
        case 50:
            *(s32 *)(s + 0x20) = 0x93;
            *(u32 *)(s + 0x18) = 51;
            /* fallthrough */
        case 51:
            if (*(s32 *)(s + 0x20) <= 0) {
                Args6 *p = &arg.p;
                u8 *s2 = s + 0x200;
                u8 *s3 = s + 0xDD0;

                arg.p.a = s2;
                p->b = D_01B00B18;
                func_01B08CA8(p);

                {
                    register void *c __asm__("$3") = s + 0x3E0;
                    register void *d __asm__("$5") = s + 0x170;
                    *(volatile float *)(s + 0x228) = 1.0f;
                    *(volatile float *)(s + 0x22C) = 0.17f;
                    p->b = D_01B00B18;
                    arg.p.c = c;
                    arg.p.d = d;
                    p->e = D_01B008C0;
                    arg.p.f = s2;
                    *(volatile float *)(s + 0x220) = 1.0f;
                    *(volatile float *)(s + 0x224) = 1.0f;
                    arg.p.a = s3;
                    func_01B0AA58(p);
                }

                {
                    register void *d __asm__("$7") = D_01B0FDFC;
                    register void *b __asm__("$3") = D_01B00B38;
                    register void *a __asm__("$2") = s + 0x8E0;
                    __asm__ volatile("" : "+r"(d), "+r"(b), "+r"(a));
                    {
                        register void *e __asm__("$5") = D_01B0FDD0;
                        *(void * volatile *)&arg.p.a = a;
                        __asm__ volatile("" : "+r"(e));
                        *(void * volatile *)&p->b = b;
                        {
                            register void *f __asm__("$6") = (void *)4;
                            __asm__ volatile("" : "+r"(f));
                            *(void * volatile *)&arg.p.c = s3;
                            {
                                register Args6 *a0p __asm__("$4") = p;
                                __asm__ volatile("" : "+r"(a0p));
                                *(void * volatile *)&arg.p.d = d;
                                *(void * volatile *)&p->e = e;
                                __asm__("" : "+r"(f) : "m"(p->e));
                                p->f = f;
                                func_01B0DA30(a0p);
                            }
                        }
                    }
                }

                vec[0] = 0.0f;
                vec[1] = 0.0f;
                vec[2] = 0.0f;
                vec[3] = 0.0f;
                arg.ph.a = s + 0x7E0;
                arg.ph.b = vec;
                arg.ph.c = 20;
                func_01B0D9C0(&arg.ph);

                *(s32 *)(s + 0x20) = 10;
                {
                    register u32 st __asm__("$3") = *(u32 *)(s + 0x18);
                    *(u32 *)(s + 0x18) = st + 1;
                }
            }
            break;
        case 52:
            if (*(s32 *)(s + 0x20) <= 0) {
                func_001C5E90(D_01B0073C, D_01B00748, 4);
                {
                    register u32 st __asm__("$3") = *(u32 *)(s + 0x18);
                    *(u32 *)(s + 0x18) = st + 1;
                }
            }
            break;
        case 53:
            if ((*(u32 *)(s + 0x8C8) & 1) == 0) {
                u8 *s0 = s + 0x7E0;
                tmp0 = s0;
                func_01B0DB88(&tmp0);
                tmp1 = s0;
                func_01B0DA80(&tmp1);
                *(u32 *)(s + 0x18) = 10000;
                goto retry;
            }
            break;
        case 10000:
            if (*(u32 *)(s + 0x11F8) == 20000) {
                tmp2 = s + 0xF20;
                func_01B04478(&tmp2);
                (*(u32 *)(s + 0x18))++;
            }
            break;
        case 10001:
            if (*(u32 *)(s + 0xFE8) == 20000) {
                u8 *s0 = s + 0x30;
                tmp3 = s0;
                func_01B060B0(&tmp3);
                tmp4 = s0;
                func_01B05FA8(&tmp4);
                tmp5 = a0->p00;
                func_01B0EA88(&tmp5);
            }
            break;
    }
    (*(s32 *)(s + 0x20))--;
    (*(s32 *)(s + 0x1C))++;
}
