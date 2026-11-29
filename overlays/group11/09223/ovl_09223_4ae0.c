#include "common.h"

extern void func_001DC7A0(s32, s32);
extern s32 func_001DC7C0(s32);
extern void func_01B04910(void *);
extern void func_001CE2F0(s32, s32);
extern void func_01B0BE68(void *);

extern u16 D_01B03D58;
extern float D_01B03D5C;
extern s32 D_01B004EC;
extern u8 D_01B00E50[];

void func_01B04AE0(void **a0) {
    register u16 next __asm__("$3");

    switch (D_01B03D58) {
        case 0:
            func_001DC7A0(D_01B004EC, 0xBA);
            next = 1;
            D_01B03D58 = next;
            D_01B03D5C = 0.0f;
            break;
        case 1:
            D_01B03D5C += 1.0f / 30.0f;
            if (D_01B03D5C < 0.75f) {
                break;
            }
            func_01B04910(D_01B00E50);
            D_01B03D58 = 2;
        case 2:
            if (func_001DC7C0(D_01B004EC) != 0) {
                func_001DC7A0(D_01B004EC, 0xBB);
                next = 3;
                D_01B03D58 = next;
                D_01B03D5C = 0.0f;
            }
            break;
        case 3:
            D_01B03D5C += 1.0f / 30.0f;
            if (D_01B03D5C >= 1.4f) {
                func_001DC7A0(D_01B004EC, 0xBC);
                next = 4;
                D_01B03D58 = next;
            }
            break;
        case 4:
            if (func_001DC7C0(D_01B004EC) != 0) {
                void *p;
                func_001CE2F0(D_01B004EC, 0);
                p = *a0;
                func_01B0BE68(&p);
            }
            break;
    }
}
