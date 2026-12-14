#include "common.h"
#include "p6_messages.h"

extern u8 D_01B004F0[];
extern s32 D_01B00590[];
extern u8 D_01B00750[];
extern u8 D_01B00960[];
extern u8 D_01B00978[];
extern u8 D_01B00998[];
extern u8 D_01B181A0[];
extern s32 D_01B181CC;

extern void func_01B0B768(void *);
extern void func_01B16C58(void *);
extern void func_01B17060(void *);
extern void func_01B12238(void *);
extern void func_01B12E90(void *);
extern void func_01B0EF58(void *);
extern void func_01B11D68(void *);
extern float func_001B6410(void *);
extern void func_01B13B48(void *);
extern void func_01B15CA8(void *);
extern void func_01B127C8(void *);
extern void func_01B0D430(void *);
extern void func_00282060(void *, unsigned char, unsigned char);
extern void func_01B0D730(void *);

void func_01B0BAA8(u8 *s3, u8 *s6, s32 a2, s32 s4, void *s2, void *t1) {
    P6Messages6 args;
    u8 *p40 = s3 + 0x40;
    u8 *p1c0 = s3 + 0x1C0;
    u8 *p150 = s3 + 0x150;
    u8 *pC0 = s3 + 0xC0;
    u8 *s5;

    args[0] = s3;
    args[1] = (void *)func_01B0B768;
    args[2] = s3;
    func_01B16C58(args);

    args[0] = D_01B00960;
    args[1] = s3;
    func_01B17060(args);

    s5 = D_01B00978;
    args[0] = p40;
    args[1] = s5;
    args[2] = *(void **)(s6 + 0x58);
    args[3] = (void *)0x11;
    func_01B12238(args);

    args[0] = p150;
    args[1] = s5;
    func_01B12E90(args);

    args[0] = s6;
    args[1] = s3 + 0x170;
    func_01B0EF58(args);

    *(s32 *)(s3 + 0x174) += (s4 * 2 - 1) * 0x3000;

    args[0] = pC0;
    args[1] = s5;
    func_01B11D68(args);

    *(float *)(s3 + 0xE0) = 1.0f;
    *(float *)(s3 + 0xE4) = 1.0f;
    *(float *)(s3 + 0xE8) = 1.0f;
    *(float *)(s3 + 0xEC) = func_001B6410(*(void **)(s6 + 0x54)) * 0.1f * 0.4f;

    {
        void **p = &args[P6_SECOND];
        args[P6_SECOND] = p1c0;
        *(volatile void **)&p[1] = s5;
        p[2] = D_01B00750;
        args[P6_SECOND + 3] = p40;
        args[P6_SECOND + 4] = p150;
        args[P6_SECOND + 5] = pC0;
        func_01B13B48(p);
    }

    *(u8 *)(s3 + 0x30C) = 1;
    if (s4 != 0) {
        void **p = args;
        p[0] = s3 + 0x460;
        p[1] = D_01B00998;
        p[2] = p1c0;
        p[3] = (void *)D_01B181CC;
        p[4] = D_01B181A0;
        p[5] = (void *)D_01B00590[s4];
        func_01B15CA8(p);
    }

    {
        u8 *p180 = s3 + 0x180;
        u8 *p720 = s3 + 0x720;
        u8 *p770 = s3 + 0x770;
        args[0] = p180;
        args[1] = s5;
        args[2] = s2;
        args[3] = t1;
        func_01B127C8(args);

        args[0] = p720;
        args[1] = s5;
        args[2] = p180;
        args[3] = 0;
        func_01B0D430(args);

        *(float *)(s3 + 0x754) = 1.0f;
        *(float *)(s3 + 0x750) = 100.0f;
        *(float *)(s3 + 0x758) = 5.0f;
        func_00282060(p770, 2, 0x40);

        {
            void **p = args;
            p[0] = s3 + 0x660;
            p[1] = D_01B00998;
            p[2] = p720;
            p[3] = p40;
            p[4] = p770;
            p[5] = D_01B004F0 + s4 * 0x50;
            p[6] = p1c0;
            func_01B0D730(p);
        }
    }

    *(u8 *)(s3 + 0x694) |= 0x18;
    *(u8 *)(s3 + 0x6B4) |= 1;
    *(s32 *)(s3 + 0x28) = s4;
    *(void **)(s3 + 0x30) = s6;
    *(s32 *)(s3 + 0x2C) = a2;
    *(s32 *)(s3 + 0x18) = 0;
}
