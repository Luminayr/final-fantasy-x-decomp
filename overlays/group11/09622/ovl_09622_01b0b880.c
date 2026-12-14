#include "common.h"
#include "p6_messages.h"

typedef struct {
    u8 raw[0x50];
} Entry4F0;

extern Entry4F0 D_01B004F0[];
extern s32 D_01B00590[];
extern u8 D_01B006C0[];
extern u8 D_01B006F0[];
extern u8 D_01B00720[];
extern u8 D_01B00750[];
extern u8 D_01B00960[];
extern u8 D_01B00978[];
extern u8 D_01B00998[];
extern u8 D_01B18A40[];
extern void *D_01B18A6C;

extern void func_00282060(void *, unsigned char, unsigned char);
extern void func_01B0B518(void *);
extern void func_01B0D3F8(void *);
extern void func_01B0D6F8(void *);
extern void func_01B0EF20(void *);
extern void func_01B11D30(void *);
extern void func_01B12200(void *);
extern void func_01B12898(void *);
extern void func_01B13550(void *);
extern void func_01B14E08(void *);
extern void func_01B16528(void *);
extern void func_01B174D8(void *);
extern void func_01B178E0(void *);

void func_01B0B880(u8 *s0, u8 *a1, s32 a2, s32 fp, void *t0) {
    P6Messages5 args;
    u8 *pE0 = s0 + 0xE0;
    u8 *p140 = s0 + 0x140;
    u8 *p1A0 = s0 + 0x1A0;
    u8 *p40;
    u8 *p300;
    u8 *p90;
    u8 *p170;
    u8 *p110;
    u8 *p450;
    u8 *p860;
    u8 *p8B0;
    u8 *p2160;
    u8 *s1;
    s32 s2;
    float fs1;

    args[0] = s0;
    args[1] = (void *)func_01B0B518;
    args[2] = s0;
    func_01B174D8(args);

    p40 = s0 + 0x40;
    args[0] = D_01B00960;
    args[1] = s0;
    func_01B178E0(args);

    s1 = D_01B00978;
    p300 = s0 + 0x300;
    {
        void **p = &args[P6_SECOND];
        *(volatile void **)&args[P6_SECOND] = p1A0;
        *(volatile void **)&p[2] = D_01B006C0;
        *(volatile void **)&p[1] = s1;
        *(volatile void **)&p[3] = D_01B00720;
        *(volatile void **)&p[4] = D_01B006F0;
        func_01B14E08(p);
    }

    *(s32 *)(s0 + 0x2F0) = *(s32 *)(a1 + 0x58);
    *(s32 *)(s0 + 0x2F4) = 6;

    p90 = s0 + 0x90;
    p170 = s0 + 0x170;
    args[0] = p40;
    args[1] = s1;
    args[2] = p1A0;
    func_01B12200(args);

    p110 = s0 + 0x110;
    p450 = s0 + 0x450;
    p860 = s0 + 0x860;
    p8B0 = s0 + 0x8B0;
    p2160 = s0 + 0x2160;
    fs1 = (float)fp * 2.0f + -1.0f;
    *(float *)(s0 + 0x70) = 12.0f;
    *(float *)(s0 + 0x74) = 0.5f;
    *(float *)(s0 + 0x78) = fs1 * 5.0f;

    args[0] = p140;
    args[1] = s1;
    func_01B12898(args);

    args[0] = a1;
    args[1] = s0 + 0x160;
    func_01B0EF20(args);

    s2 = fp * 2 - 1;
    *(s32 *)(s0 + 0x164) += s2 * 0x4000;

    args[0] = pE0;
    args[1] = s1;
    func_01B11D30(args);

    *(float *)(s0 + 0x100) = 1.0f;
    *(float *)(s0 + 0x104) = 1.0f;
    *(float *)(s0 + 0x108) = 1.0f;
    *(float *)(s0 + 0x10C) = 0.5f;

    {
        void **p = args;
        p[0] = p300;
        p[1] = s1;
        p[2] = D_01B00750;
        p[3] = p40;
        p[4] = p140;
        p[5] = pE0;
        func_01B13550(p);
    }

    *(u8 *)(s0 + 0x44C) = 1;

    {
        void **p = args;
        p[0] = s0 + 0x5A0;
        p[1] = D_01B00998;
        p[2] = p300;
        p[3] = D_01B18A6C;
        p[4] = D_01B18A40;
        p[5] = (void *)D_01B00590[fp];
        func_01B16528(p);
    }

    args[0] = p90;
    args[1] = s1;
    args[2] = p1A0;
    func_01B12200(args);

    {
        float f = 1.0f - (float)fp;
        *(float *)(s0 + 0xC0) = f * -0.4f + 7.0f;
        *(float *)(s0 + 0xC4) = 1.5f - f * -0.5f;
        *(float *)(s0 + 0xC8) = fs1 * 7.5f;
    }

    args[0] = p170;
    args[1] = s1;
    func_01B12898(args);

    args[0] = a1;
    args[1] = s0 + 0x190;
    func_01B0EF20(args);

    *(s32 *)(s0 + 0x194) += s2 * 0x6000;

    args[0] = p110;
    args[1] = s1;
    func_01B11D30(args);

    *(float *)(s0 + 0x130) = 1.0f;
    *(float *)(s0 + 0x134) = 1.0f;
    *(float *)(s0 + 0x138) = 1.0f;
    *(float *)(s0 + 0x13C) = 0.5f;

    {
        void **p = args;
        p[0] = p450;
        p[1] = s1;
        p[2] = D_01B00750;
        p[3] = p90;
        p[4] = p170;
        p[5] = p110;
        func_01B13550(p);
    }

    *(u8 *)(s0 + 0x59C) = 1;

    {
        void **p = args;
        p[0] = s0 + 0x6A0;
        p[1] = D_01B00998;
        p[2] = p450;
        p[3] = D_01B18A6C;
        p[4] = D_01B18A40;
        p[5] = (void *)D_01B00590[fp];
        func_01B16528(p);
    }

    args[0] = p860;
    args[1] = s1;
    args[2] = t0;
    args[3] = 0;
    func_01B0D3F8(args);

    *(float *)(s0 + 0x894) = 1.0f;
    *(float *)(s0 + 0x890) = 100.0f;
    *(float *)(s0 + 0x898) = 5.0f;
    func_00282060(p8B0, 2, 0x40);

    {
        void **p = args;
        p[0] = s0 + 0x7A0;
        p[1] = D_01B00998;
        p[2] = p860;
        p[3] = p40;
        p[4] = p8B0;
        p[5] = &D_01B004F0[fp];
        p[6] = p300;
        func_01B0D6F8(p);
    }

    *(u8 *)(s0 + 0x7D4) |= 0x18;
    *(u8 *)(s0 + 0x7F4) |= 1;
    func_00282060(p2160, 2, 0x40);

    {
        void **p = args;
        s32 idx = fp ^ (s32)s0;
        idx ^= (s32)s0;
        p[0] = s0 + 0x800;
        p[1] = D_01B00998;
        p[2] = p860;
        p[3] = p90;
        p[4] = p2160;
        p[5] = &D_01B004F0[idx];
        p[6] = p450;
        func_01B0D6F8(p);
    }

    *(u8 *)(s0 + 0x834) |= 0x18;
    *(u8 *)(s0 + 0x854) |= 1;
    *(s32 *)(s0 + 0x28) = fp;
    *(void **)(s0 + 0x30) = a1;
    *(s32 *)(s0 + 0x2C) = a2;
    *(s32 *)(s0 + 0x18) = 0;
}
