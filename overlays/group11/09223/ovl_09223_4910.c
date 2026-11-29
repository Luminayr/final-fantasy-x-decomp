#include "common.h"

extern void func_01B04768(void *);
extern void func_01B0BDC0(void *);
extern void func_01B0C1C8(void *);
extern void func_01B05C60(void *);
extern void func_002DCE08(void *, void *, void *);
extern void func_01B08CB0(void *);
extern void func_01B0A5A0(void *);
extern void func_01B0A568(void *);
extern void func_002DD0B0(void *, void *);

extern u8 D_01B008B0[];
extern u8 D_01B008C8[];
extern u8 D_01B00A80[];
extern u8 D_01B006A0[];
extern u8 D_01B00950[];
extern u8 D_01B00E18[];
extern u8 D_01B00C00[];
extern u8 D_01B00610[];
extern u8 D_01B00B50[];
extern void *D_01B004D8;
extern float D_01B00BD4;

typedef struct {
    void *a;
    void *b;
    void *c;
    void *d;
    void *e;
    void *f;
} Args6;

typedef struct {
    u8 pad00[0x18];
    float unk18;
    float unk1C;
    s16 unk20;
    u8 pad22[0x80E];
    u8 unk830[0x20];
    u8 unk850[0x10];
    u8 unk860[0x20];
    float unk880;
    float unk884;
    float unk888;
    float unk88C;
    u8 unk890[0x150];
    float unk9E0;
    float unk9E4;
} Sub4910;

void func_01B04910(Sub4910 *a0) {
    float vec[4];
    union {
        Args6 p;
        struct {
            u8 pad[0x10];
            Args6 q;
        } u;
    } arg;
    Args6 *p = &arg.p;
    register u8 *s1 __asm__("$17") = a0->unk830;
    register u8 *s4 __asm__("$20") = a0->unk860;

    p->b = (void *)func_01B04768;
    arg.p.a = a0;
    arg.p.c = a0;
    func_01B0BDC0(p);

    {
        register float f20 __asm__("$f20") = 1.0f;
        __asm__ volatile("" : "+f"(f20));

        arg.p.a = D_01B008B0;
        arg.p.b = a0;
        func_01B0C1C8(p);

        *(volatile s16 *)&a0->unk20 = 0;
        {
            register u8 *s3 __asm__("$19") = D_01B008C8;
            *(volatile float *)&a0->unk18 = 0.0f;
            *(volatile float *)&a0->unk1C = 0.0f;

            *(void * volatile *)&arg.p.a = s1;
            p->b = s3;
            func_01B05C60(p);

        {
            register float f0 __asm__("$f0") = -7.5f;
            register u8 *a1 __asm__("$5") = (u8 *)0x01B00000;
            register float f1 __asm__("$f1") = -10.0f;
            register void *a0_ __asm__("$4");
            register void *a2_ __asm__("$6");
            __asm__ volatile("" : "+r"(a1) : "f"(f0));
            __asm__ volatile("" : "+f"(f1) : "r"(a1));
            a0_ = a0->unk850;
            __asm__ volatile("" : "+r"(a0_));
            *(volatile float *)&vec[3] = f20;
            a2_ = vec;
            __asm__ volatile("" : "+r"(a2_) : "m"(vec[3]));
            *(volatile float *)&vec[1] = f0;
            a1 += 0xA80;
            __asm__ volatile("" : "+r"(a1));
            *(volatile float *)&vec[2] = f1;
            vec[0] = 0.0f;
            func_002DCE08(a0_, a1, a2_);
        }

        arg.p.a = s4;
        p->b = s3;
        func_01B05C60(p);

        {
            register void *t __asm__("$4") = a0->unk890;
            register float f0 __asm__("$f0") = 0.35999998f;
            __asm__ volatile("" : "+f"(f0), "+r"(t));
            {
                register u8 *c __asm__("$3") = (u8 *)0x01B00000;
                register Args6 *q __asm__("$2");
                __asm__ volatile("" : "+r"(c));
                *(void * volatile *)&arg.u.q.a = t;
                q = &arg.u.q;
                __asm__ volatile("" : "+r"(q));
                c += 0x6A0;
                __asm__ volatile("" : "+r"(c));
                *(volatile float *)&a0->unk888 = f20;
                {
                    register void *e __asm__("$5") = D_01B00950;
                    *(volatile float *)&a0->unk880 = f20;
                    *(volatile float *)&a0->unk884 = f20;
                    {
                        register Args6 *a0q __asm__("$4") = q;
                        __asm__ volatile("" : "+r"(a0q));
                        *(volatile float *)&a0->unk88C = f0;
                        *(void * volatile *)&q->c = c;
                        *(void * volatile *)&arg.u.q.d = s1;
                        *(void * volatile *)&q->e = e;
                        *(void * volatile *)&arg.u.q.f = s4;
                        q->b = s3;
                        func_01B08CB0(a0q);
                    }
                }
            }
        }

        {
            register void *e __asm__("$5") = D_01B004D8;
            register void *c __asm__("$2") = D_01B00C00;
            __asm__ volatile("" : "+r"(e), "+r"(c));
            {
                register void *d __asm__("$3") = D_01B00610;
                s1 = D_01B00E18;
                p->b = s3;
                p->c = c;
                p->d = d;
                arg.p.a = s1;
                arg.p.e = e;
                arg.p.f = 0;
                func_01B0A5A0(p);
            }
        }

        arg.p.a = s1;
        arg.p.b = 0;
        func_01B0A568(p);
        }
    }

    func_002DD0B0(&a0->unk9E0, D_01B00B50);
    a0->unk9E4 -= D_01B00BD4 * 10.0f;
}
