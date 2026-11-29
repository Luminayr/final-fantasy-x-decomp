#include "common.h"

typedef struct {
    void *p0;
    void *p4;
} Msg2F60;

typedef struct {
    void *p00;
    void *p04;
    void *p08;
    union {
        float f;
        s32 w;
    } u0C;
    union {
        float f;
        void *p;
    } u10;
    union {
        float f;
        s32 w;
    } u14;
    void *p18;
    float f1C;
    void *p20;
    u8 pad24[0xC];
} Args30;

typedef struct {
    void *p00;
    void *p04;
    void *p08;
    void *p0C;
    void *p10;
    s32 w14;
} MsgE198;

extern u8 D_01B00A48[];
extern u8 D_01B00A68[];
extern s32 D_01B00640;
extern u8 D_01B10530[];
extern void *D_01B1055C;

extern void func_01B04328(void *);
extern void func_01B0E198(void *);
extern s32 func_002B49A0(s32, s32, s32);
extern void func_0014D3F0(s32, s32, s32);
extern void func_01B0F1F0(void *);

void func_01B02F60(Msg2F60 *a0) {
    u8 pad00[0x10];
    Args30 a10;
    void *a40[4];
    u8 *s1 = (u8 *)a0->p4;
    (void)pad00;

loop:
    switch (*(u32 *)(s1 + 0x18)) {
    case 0:
        *(s32 *)(s1 + 0x1C) = 38;
        *(s32 *)(s1 + 0x18) += 1;
        /* fallthrough */
    case 1:
        if (*(s32 *)(s1 + 0x1C) > 0) {
            break;
        }
        {
            Args30 *p;
            register float f3 __asm__("$f0") = 3.0f;
            register float f1 __asm__("$f1");
            register Args30 *a0_arg __asm__("$4");
            void *p00;
            __asm__ volatile("" : "+f"(f3));
            p = &a10;
            a10.p04 = 0;
            __asm__ volatile("" : : "m"(a10.p04));
            p00 = D_01B00A68;
            a10.p08 = 0;
            f1 = 1.0f;
            __asm__ volatile("" : "+f"(f1), "+r"(p00));
            a0_arg = p;
            __asm__ volatile("" : "+r"(a0_arg));
            *(volatile float *)&p->u10.f = f3;
            *(volatile float *)&p->u14.f = f1;
            *(volatile float *)&p->u0C.f = f1;
            {
                register float f15 __asm__("$f0") = 15.0f;
                __asm__ volatile("" : "+f"(f15));
                *(void *volatile *)&a10.p18 = 0;
                *(void *volatile *)&a10.p00 = p00;
                *(volatile float *)&p->f1C = f15;
            }
            a10.p20 = 0;
            func_01B04328(a0_arg);
        }
        {
            MsgE198 *p = (MsgE198 *)&a10;
            a10.p00 = s1 + 0x200;
            *(volatile void **)&p->p04 = D_01B00A48;
            a10.p08 = s1 + 0x20;
            *(void **)&a10.u0C = D_01B1055C;
            *(volatile void **)&p->p10 = D_01B10530;
            p->w14 = 3;
            func_01B0E198(p);
        }
        func_0014D3F0(7, 0, func_002B49A0(D_01B00640, 5, 0));
        *(s32 *)(s1 + 0x18) += 1;
        break;
    case 2:
        if (*(u32 *)(s1 + 0x2E8) & 4) {
            *(s32 *)(s1 + 0x18) = 10000;
            goto loop;
        }
        break;
    case 10000:
        a40[0] = a0->p0;
        func_01B0F1F0(a40);
        *(s32 *)(s1 + 0x18) = 20000;
        break;
    }
    *(s32 *)(s1 + 0x1C) -= 1;
}
