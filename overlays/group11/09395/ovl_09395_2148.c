#include "common.h"

typedef struct {
    u8 pad00[0x10];
    int *w10;
} TtCfg;

typedef struct {
    u8 pad00[0x40];
    float pos[4];
    s32 rot[4];
    float scale[4];
    u8 pad70[0x6];
    u16 h76;
    u8 pad78[0x8];
} Obj2148;

typedef struct {
    float v[4];
} Vec4_2148;

typedef struct {
    float v[16];
} Mat4_2148;

extern void *D_006A3924;
extern u8 D_006A3930[];
extern u8 D_006A3970[];
extern u8 D_006A39B0[];
extern u8 D_006A3A70[];
extern u8 D_006A3AB0[];
extern float D_01B00958;
extern void *D_01B009C8;
extern TtCfg *D_01B009D0;
extern u8 D_01B009D8[];
extern Obj2148 D_01B00C90[];
extern s32 D_01B00F58;
extern s32 D_01B00F60[];
extern Vec4_2148 D_01B01020[];
extern Mat4_2148 D_01B01050[];
extern Mat4_2148 D_01B01110[];
extern float D_01B011D0[];
extern float D_01B011E0[];
extern const s32 D_01B011EC;

extern void func_002B5FE8(void *, void *, void *, s32, float);
extern void func_002DD0B0(void *, void *);
extern void func_002675B0(void *);
extern void func_002DCE38(void *, void *, void *);
extern s32 func_00267FA0(void *, s32);
extern void func_00267530(void *);
extern void func_00267658(void *, int, int, int);
extern void func_00294A88(void *, void *, s32);

s32 func_01B02148(Obj2148 *s3)
{
    s32 idx;
    s32 i;
    float f;

    idx = s3 - D_01B00C90;
    if (idx > D_01B00F58 - 1) {
        return 0;
    }
    if (D_01B00F60[idx] == 0) {
        return 0;
    }
    {
        register float *p11d0 __asm__("$6") = &D_01B011D0[idx];
        *p11d0 += D_01B011E0[idx];
        if (*p11d0 > 1.0f) {
            *p11d0 = 1.0f;
        }
        func_002B5FE8(&D_01B01020[idx], &D_01B01110[idx], &D_01B01050[idx], 4, *p11d0);
    }
    D_01B01020[idx].v[3] = 1.0f;
    func_002DD0B0(s3->pos, &D_01B01020[idx]);
    f = D_01B00958;
    s3->scale[2] = s3->scale[1] = s3->scale[0] = f;
    s3->scale[3] = 1.0f;
    if (D_01B011EC != 0) {
        s3->h76 = (u16)(s3->h76 * 0.80000002f);
    }
    func_002675B0(s3);
    func_002DCE38(D_006A39B0, D_006A3970, D_006A3930);
    func_002DCE38(D_006A3AB0, D_006A3A70, D_006A39B0);
    {
        void *p9d8 = D_01B009D8;
        void **p6a = &D_006A3924;
        *p6a = p9d8;
        if (func_00267FA0(s3, 0x30) != 0) {
            *p6a = p9d8;
            func_00267530(s3);
            *p6a = p9d8;
            func_00267658(s3, 0x1000, D_01B009D0->w10[3], 1);
        }
    }
    for (i = 0; i < 3; i++) {
        if (i > D_01B00F58 - 1) {
            break;
        }
        if (D_01B00F60[i] != 0 && D_01B011D0[i] != 1.0f) {
            return 1;
        }
    }
    func_00294A88(D_01B009C8, &D_01B01020[i], 0x100);
    return 0;
}
