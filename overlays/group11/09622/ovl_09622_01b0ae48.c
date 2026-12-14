#include "common.h"
#include "p6_messages.h"

typedef struct {
    void *task;
    u8 *work;
} TaskArgAE48;

typedef struct {
    s32 a;
    s32 b;
} Pair4E0;

extern Pair4E0 D_01B004E0[];
extern u8 D_01B00720[];
extern u8 D_01B00750[];
extern u8 D_01B00978[];
extern u8 D_01B00998[];
extern u8 D_01B18A40[];
extern void *D_01B18A6C;

extern int func_001CE050(int id, int b);
extern s32 func_001CE1A8(void *);
extern void func_001CE2F0(void *, s32);
extern void func_01B0EBD8(void *);
extern void func_01B11D30(void *);
extern void func_01B13550(void *);
extern void func_01B16528(void *);
extern void func_01B17580(void *);

void func_01B0AE48(TaskArgAE48 *s0) {
    P6Messages6 args;
    void *m30[1];
    u8 *s4 = s0->work;

loop:
    switch (*(u32 *)(s4 + 0x18)) {
    case 0: {
        u8 *chr = *(u8 **)(s4 + 0x24);
        func_001CE050((int)(*(void **)(chr + 0x54)), 178);
        *(s32 *)(s4 + 0x18) += 1;
        break;
    }
    case 1: {
        u8 *chr = *(u8 **)(s4 + 0x24);
        if (func_001CE1A8(*(void **)(chr + 0x54)) != 0) {
            u8 *s2 = s4 + 0x30;
            u8 *s1 = s4 + 0x60;
            u8 *s3 = s4 + 0xD0;
            chr = *(u8 **)(s4 + 0x24);
            func_001CE050((int)(*(void **)(chr + 0x54)), 179);

            args[0] = s2;
            args[1] = D_01B00978;
            func_01B11D30(args);

            args[0] = *(void **)(s4 + 0x24);
            args[1] = s4 + 0x50;
            func_01B0EBD8(args);

            *(float *)(s4 + 0x50) -= ((float)*(s32 *)(s4 + 0x20) * 2.0f + -1.0f) * 12.0f;
            *(float *)(s4 + 0x54) += 25.0f;
            *(float *)(s4 + 0x58) -= 4.0f;
            *(float *)(s4 + 0x5C) = 1.0f;

            args[0] = s1;
            args[1] = D_01B00978;
            func_01B11D30(args);

            {
                void **p = &args[P6_SECOND];
                *(volatile void **)&args[P6_SECOND] = s3;
                *(float *)(s4 + 0x80) = 1.0f;
                *(float *)(s4 + 0x84) = 1.0f;
                *(float *)(s4 + 0x88) = 1.0f;
                *(float *)(s4 + 0x8C) = 0.13f;
                *(volatile void **)&p[1] = D_01B00978;
                *(volatile void **)&p[2] = D_01B00750;
                args[P6_SECOND + 3] = s2;
                *(volatile void **)&p[4] = D_01B00720;
                args[P6_SECOND + 5] = s1;
                func_01B13550(p);
            }

            {
                void **p = args;
                p[0] = s4 + 0x370;
                p[1] = D_01B00998;
                p[2] = s3;
                p[3] = D_01B18A6C;
                p[4] = D_01B18A40;
                p[5] = (void *)D_01B004E0[*(s32 *)(s4 + 0x20)].a;
                func_01B16528(p);
            }

            *(s32 *)(s4 + 0x1C) = 40;
            *(s32 *)(s4 + 0x18) += 1;
        }
        break;
    }
    case 2:
        if (*(s32 *)(s4 + 0x1C) <= 0) {
            *(s32 *)(s4 + 0x18) = 10;
            goto loop;
        }
        break;
    case 10: {
        u8 *s1 = s4 + 0xA0;
        u8 *s2 = s4 + 0x220;
        args[0] = s1;
        args[1] = D_01B00978;
        func_01B11D30(args);

        *(float *)(s4 + 0xC0) = 1.0f;
        *(float *)(s4 + 0xC4) = 1.0f;
        *(float *)(s4 + 0xC8) = 1.0f;
        *(float *)(s4 + 0xCC) = 0.6f;

        {
            void **p = args;
            *(volatile void **)&p[1] = D_01B00978;
            *(volatile void **)&p[2] = D_01B00750;
            p[3] = *(void **)(s4 + 0x90);
            p[4] = D_01B00720;
            p[5] = s1;
            p[0] = s2;
            func_01B13550(p);
        }

        {
            void **p = args;
            p[0] = s4 + 0x470;
            p[1] = D_01B00998;
            p[2] = s2;
            p[3] = D_01B18A6C;
            p[4] = D_01B18A40;
            p[5] = (void *)D_01B004E0[*(s32 *)(s4 + 0x20)].b;
            func_01B16528(p);
        }

        *(s32 *)(s4 + 0x1C) = 110;
        *(s32 *)(s4 + 0x18) += 1;
        break;
    }
    case 11:
        if (*(s32 *)(s4 + 0x1C) <= 0) {
            *(s32 *)(s4 + 0x18) = 20;
            goto loop;
        }
        break;
    case 20: {
        u8 *chr = *(u8 **)(s4 + 0x24);
        func_001CE050((int)(*(void **)(chr + 0x54)), 180);
        *(s32 *)(s4 + 0x20) = 0;
        *(s32 *)(s4 + 0x18) += 1;
        break;
    }
    case 21: {
        u8 *chr = *(u8 **)(s4 + 0x24);
        if (func_001CE1A8(*(void **)(chr + 0x54)) != 0) {
            chr = *(u8 **)(s4 + 0x24);
            func_001CE2F0(*(void **)(chr + 0x54), 0);
            m30[0] = s0->task;
            func_01B17580(m30);
            *(s32 *)(s4 + 0x18) = 20000;
        }
        break;
    }
    }
    *(s32 *)(s4 + 0x1C) -= 1;
}
