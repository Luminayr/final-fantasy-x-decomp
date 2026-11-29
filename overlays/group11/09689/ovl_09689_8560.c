#include "common.h"

extern void func_01B08488(void *);
extern void func_01B11900(void *);
extern void func_01B11D08(void *);
extern void func_01B0D668(void *);
extern void func_002DD0B0(void *, void *);
extern void func_01B0E7F0(void *);
extern void func_01B10950(void *);

extern u8 D_01B009E0[];
extern u8 D_01B009F8[];
extern u8 D_01B007D0[];
extern u8 D_01B007A0[];
extern u8 D_01B00A18[];
extern u8 D_01B12CF8[];
extern void *D_01B12D24;

typedef struct {
    void *a;
    void *b;
    void *c;
    void *d;
    void *e;
    void *f;
} Args6;

void func_01B08560(u8 *a0, void *a1) {
    union {
        Args6 p;
        struct {
            u8 pad[0x10];
            Args6 q;
        } u;
    } arg;
    u8 *s3 = a0 + 0x170;
    u8 *s4 = a0 + 0x1A0;
    u8 *s5 = a0 + 0x20;
    float f20;

    arg.p.a = a0;
    arg.p.b = (void *)func_01B08488;
    arg.p.c = a0;
    func_01B11900(&arg.p);

    f20 = 1.0f;
    arg.p.a = D_01B009E0;
    arg.p.b = a0;
    func_01B11D08(&arg.p);

    arg.p.a = s3;
    arg.p.b = D_01B009F8;
    func_01B0D668(&arg.p);

    func_002DD0B0(a0 + 0x190, a1);
    *(float *)(a0 + 0x19C) = f20;

    arg.p.a = s4;
    arg.p.b = D_01B009F8;
    func_01B0D668(&arg.p);

    *(volatile float *)(a0 + 0x1C8) = f20;
    {
        register u8 *c __asm__("$3") = (u8 *)0x01B00000;
        register float f0 __asm__("$f0") = 0.2f;
        register Args6 *q __asm__("$2") = &arg.u.q;
        __asm__("" : "+r"(c) : "m"(*(float *)(a0 + 0x1C8)));
        __asm__("" : "+f"(f0) : "r"(c));
        __asm__("" : "+r"(q) : "f"(f0));
        *(void * volatile *)&arg.u.q.a = s5;
        __asm__("" : "+r"(c) : "r"(q), "m"(arg.u.q.a));
        c += 0x7D0;
        __asm__("" : "+f"(f20) : "r"(c));
        *(volatile float *)(a0 + 0x1C0) = f20;
        __asm__("" : "+f"(f20) : "m"(*(float *)(a0 + 0x1C0)) : "$5");
        {
            register u8 *e __asm__("$5") = (u8 *)0x01B00000;
            __asm__("" : "+r"(e) : "f"(f20));
            *(volatile float *)(a0 + 0x1C4) = f20;
            __asm__("" : "+r"(e) : "m"(*(float *)(a0 + 0x1C4)));
            e += 0x7A0;
            __asm__("" : "+f"(f0) : "r"(e));
            *(volatile float *)(a0 + 0x1CC) = f0;
            __asm__("" : "+r"(q) : "m"(*(float *)(a0 + 0x1CC)));
            {
                register Args6 *a0q __asm__("$4") = q;
                __asm__("" : "+r"(q) : "r"(a0q));
                *(void * volatile *)&q->b = D_01B009F8;
                *(void * volatile *)&q->c = c;
                *(void * volatile *)&arg.u.q.d = s3;
                *(void * volatile *)&q->e = e;
                arg.u.q.f = s4;
                func_01B0E7F0(a0q);
            }
        }
    }

    arg.p.a = a0 + 0x1D0;
    arg.p.b = D_01B00A18;
    arg.p.c = s5;
    arg.p.d = D_01B12D24;
    arg.p.e = D_01B12CF8;
    arg.p.f = (void *)1;
    func_01B10950(&arg.p);

    *(s32 *)(a0 + 0x18) = 0;
}
