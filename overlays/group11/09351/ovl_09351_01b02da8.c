#include "common.h"
#include "vu0.h"

#define COPY_VEC(dst, src) { MMI_COPY_LQ_A3(dst, src); MMI_COPY_SQ_A3(dst); }

typedef struct {
    u8 pad00[0xC4];
    float fC4;
    u8 padC8[0x8];
    float vD0[4];
    u8 padE0[0x50];
} Item2DA8; /* size 0x130 */

typedef struct {
    u8 pad00[0x80];
    u8 b80;
    u8 b81;
    u8 b82;
    u8 b83;
    u8 b84;
    u8 b85;
    u8 b86;
    u8 b87;
    s32 s88;
    u8 pad8C[0xC];
    u8 b98;
    u8 b99;
    u8 pad9A[6];
} Sub2280;

typedef struct {
    u8 pad00[0x4];
    float f04;
    float f08;
    s32 s0C;
    float f10;
    float f14;
    s32 s18;
    u8 pad1C[0x10];
    u16 h2C;
    u8 pad2E[2];
} Sub2414;

typedef struct {
    u8 pad00[0xC50];
    float vC50[4];
    u8 padC60[0x1620];
    Sub2280 sub2280;
    u8 pad2320[0xA0];
    s32 a23C0[4];
    u8 pad23D0[0x44];
    Sub2414 sub2414;
    u8 pad2444[0x4F4];
    float f2938;
} Global2DA8;

extern u8 D_01B0D6B8[];
extern Item2DA8 D_01B0DE20[];
extern Global2DA8 *D_01B0E828;

extern void func_01B0C4E0(void *, s32);
extern void func_01B0C650(void *, s32);
extern void func_01B0C758(void *, s32);
extern void func_01B08B18(void *, void *, s32, s32, s32, s32, float);

void func_01B02DA8(void)
{
    Global2DA8 *s3 = D_01B0E828;
    Sub2280 *v0 = &s3->sub2280;
    Sub2414 *s1 = &s3->sub2414;
    float *s4 = s3->vC50;
    s32 *a23c0;
    Item2DA8 *s0;

    v0->b82 = 0xFF;
    v0->b81 = 0xFF;
    v0->b80 = 0xFF;
    v0->b83 = 0x80;
    v0->b84 = 0xFF;
    v0->b85 = 0xFF;
    v0->b86 = 0xFF;
    v0->b87 = 0;
    v0->s88 = 0;
    v0->b98 = 0x48;
    v0->b99 = 0;
    func_01B0C4E0(v0, 0x18);

    a23c0 = s3->a23C0;
    {
        register s32 r5 __asm__("$5") = 3;
        register s32 r3 __asm__("$3") = 0x64;
        __asm__("" : "+r"(r5) : "r"(a23c0));
        __asm__("" : "+r"(r3) : "r"(r5));
        *(volatile s32 *)&a23c0[3] = r5;
        *(volatile s32 *)&s3->a23C0[0] = 0;
        {
            register void *a0 __asm__("$4") = a23c0;
            register s32 arg1 __asm__("$5") = 0x64;
            __asm__("" : "+r"(a0));
            *(volatile s32 *)&a23c0[1] = r3;
            __asm__("" : "+r"(a23c0) : "r"(arg1));
            a23c0[2] = 0;
            func_01B0C650(a0, arg1);
        }
    }

    func_01B0C758(s1, 0x30);
    s1->f04 = 4.0f;
    s1->f08 = 2.0f;
    s1->s0C = 0;
    s1->f10 = 4.0f;
    s1->f14 = 2.0f;
    s1->s18 = 0;
    s1->h2C |= 3;

    s0 = &D_01B0DE20[0];
    func_01B08B18(D_01B0D6B8, s0, 6, 0, 0, 0, 0.2f);
    {
        register float *v1 __asm__("$3") = s0->vD0;
        COPY_VEC(v1, s4);
    }
    s0->fC4 = s3->f2938;
    s0->vD0[1] -= 10.0f;

    s0 = &D_01B0DE20[6];
    func_01B08B18(D_01B0D6B8, s0, 12, 1, 0, 0, 0.11f);
    {
        register float *v1 __asm__("$3") = s0->vD0;
        COPY_VEC(v1, s4);
    }
    s0->fC4 = s3->f2938;
    s0->vD0[1] -= 1.0f;
}
