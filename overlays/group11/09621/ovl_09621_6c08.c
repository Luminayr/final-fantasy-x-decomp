#include "common.h"

#include "ovl_msg_types.h"
extern void func_01B069D8(void *);
extern void func_01B16A98(void *);
extern void func_01B16EA0(void *);
extern void func_01B10B58(void *);
extern void func_01B12B10(void *);
extern void func_01B15AE8(void *);
extern void func_01B0A6C8(void *);

extern u8 D_01B00B80[];
extern u8 D_01B00BB0[];
extern u8 D_01B00940[];
extern u8 D_01B00BF0[];
extern u8 D_01B00C60[];
extern u8 D_01B008E0[];
extern void *D_01B17EB4;
extern u8 D_01B17E88[];

typedef struct {
    void *a;
    s32 b;
    float c;
    float d;
} Args4F;

void func_01B06C08(u8 *a0, void *a1, void *a2) {
    union {
        Args6 p;
        Args4F pf;
        struct {
            u8 pad[0x10];
            Args6 q;
        } u;
    } arg;
    u8 *s3 = a0 + 0x20;
    u8 *s2 = a0 + 0x80;
    float f20;

    arg.p.a = a0;
    arg.p.b = (void *)func_01B069D8;
    arg.p.c = a0;
    func_01B16A98(&arg.p);

    f20 = 1.0f;
    arg.p.a = D_01B00B80;
    arg.p.b = a0;
    func_01B16EA0(&arg.p);

    {
        u8 *bb0 = D_01B00BB0;
        arg.p.a = s3;
        arg.p.b = bb0;
        func_01B10B58(&arg.p);

        {
            float f0 = 10.5f;
            Args6 *q = &arg.u.q;
            __asm__("" : "+r"(q), "+f"(f20) : "f"(f0), "m"(*(float *)(a0 + 0x40)) : "$3"); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            *(volatile float *)(a0 + 0x40) = f20;
            {
                register u8 *e __asm__("$3") = (u8 *)0x01B00000; /* DEBT(REG): pin to match ee-gcc register allocation */
                __asm__("" : "+r"(e), "+f"(f20)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                *(volatile float *)(a0 + 0x44) = f20;
                e += 0x940;
                *(volatile float *)(a0 + 0x48) = f20;
                __asm__("" : "+r"(q) : "m"(*(float *)(a0 + 0x48))); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                {
                    Args6 *a0q = q;
                    __asm__("" : "+f"(f0), "+r"(q) : "r"(a0q)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                    *(volatile float *)(a0 + 0x4C) = f0;
                    q->b = bb0;
                    arg.u.q.c = a1;
                    arg.u.q.d = a2;
                    *(void * volatile *)&q->e = e;
                    arg.u.q.f = s3;
                    arg.u.q.a = s2;
                    func_01B12B10(a0q);
                }
            }
        }
    }

    arg.p.a = a0 + 0x320;
    arg.p.b = D_01B00BF0;
    arg.p.c = s2;
    arg.p.d = D_01B17EB4;
    arg.p.e = D_01B17E88;
    arg.p.f = (void *)5;
    func_01B15AE8(&arg.p);

    {
        float f2 = 0.95f;
        u8 *v0 = (u8 *)0x01B00000;
        float f0 = 40.0f;
        u8 *v1 = (u8 *)0x01B00000;
        register float f1 __asm__("$f1") = 1.0f / 30.0f; /* DEBT(REG): pin to match ee-gcc register allocation */
        __asm__("" : "+r"(v0) : "f"(f2)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        __asm__("" : "+f"(f0) : "r"(v0)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        v0 += 0xC60;
        __asm__("" : "+r"(v0) : "r"(v1)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        __asm__("" : "+r"(v1) : "f"(f1)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        v1 += 0x8E0;
        __asm__("" : "+r"(v0), "+f"(f0), "+f"(f2) : "r"(v1), "m"(*(void **)(v0 + 0x74)), "m"(*(float *)(v0 + 0x3C)) : "$4"); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        *(void * volatile *)(v0 + 0x74) = s2;
        *(volatile float *)(v0 + 0x3C) = f0;
        {
            void *a0p = &arg.pf;
            __asm__("" : "+f"(f2) : "r"(a0p)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            *(volatile float *)(v0 + 0x64) = f2;
            *(void * volatile *)(v0 + 0x70) = v1;
            *(volatile float *)&arg.pf.d = f20;
            *(void * volatile *)&arg.pf.a = v0;
            *(volatile float *)&arg.pf.c = f1;
            *(volatile s32 *)(v0 + 0x2C) = 0;
            *(volatile float *)(v0 + 0x60) = f2;
            arg.pf.b = 0;
            func_01B0A6C8(a0p);
        }
    }

    *(s32 *)(a0 + 0x1C) = 0;
}
