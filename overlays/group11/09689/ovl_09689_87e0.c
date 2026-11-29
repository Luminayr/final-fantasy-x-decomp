#include "common.h"

extern void func_01B086C8(void *);
extern void func_01B11900(void *);
extern void func_01B11D08(void *);
extern void func_01B0A708(void *);
extern void func_002DCE08(void *, void *, void *);

extern u8 D_01B009E0[];
extern float D_01B12CF0;

typedef struct {
    void *a;
    void *b;
    void *c;
} Args3;

void func_01B087E0(u8 *a0, void *a1) {
    float mat[16];
    float vec[4];
    Args3 arg;
    s32 i;
    register u8 *sp_ __asm__("$29");

    {
        Args3 *p = &arg;
        p->b = (void *)func_01B086C8;
        arg.a = a0 + 0x10;
        arg.c = a0;
        func_01B11900(p);

        arg.a = D_01B009E0;
        arg.b = a0 + 0x10;
        func_01B11D08(p);
    }

    for (i = 1; i >= 0; i--) {
        *(s32 *)(a0 + 0x58 + i * 0x2D0) = 20000;
    }

    __asm__("" : "+r"(sp_) : "r"(i));
    {
        register u8 *v0 __asm__("$2") = (u8 *)0x01B10000;
        register float f0 __asm__("$f0");
        register float f1 __asm__("$f1");
        register void *a0p __asm__("$4");
        __asm__ volatile("" : "+r"(v0));
        f0 = 1.0f;
        __asm__ volatile("" : "+f"(f0));
        f1 = *(float *)(v0 + 0x2CF0);
        __asm__ volatile("" : "+f"(f1));
        a0p = sp_ + 80;
        __asm__ volatile("" : "+r"(a0p));
        *(void * volatile *)(sp_ + 80) = a1;
        *(volatile float *)&vec[2] = f1;
        *(volatile float *)&vec[3] = f0;
        *(volatile float *)&vec[0] = 0.0f;
        *(volatile float *)&vec[1] = 0.0f;
        *(void **)(sp_ + 84) = mat;
        func_01B0A708(a0p);
    }

    func_002DCE08(a0, mat, vec);
    *(void * volatile *)(a0 + 0x34) = a1;
    *(volatile s32 *)(a0 + 0x28) = 0;
    *(volatile s32 *)(a0 + 0x30) = 0;
    *(volatile s32 *)(a0 + 0x2C) = 0;
}
