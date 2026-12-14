#include "common.h"

typedef struct {
    u8 pad00[0x980];
    float mtx980[16];       /* 0x980 (2432) */
    u8 pad9C0[0x58E8];
    s32 w62A8;              /* 0x62A8 (25256) */
} Mgr2D20;

typedef struct {
    s32 w00;                /* 0x00 (0) */
    void *w04;              /* 0x04 (4) */
    u8 b08;                 /* 0x08 (8) */
    u8 b09;                 /* 0x09 (9) */
    u8 b0A;                 /* 0x0A (10) */
    u8 pad0B;
    s16 h0C;                /* 0x0C (12) */
    s16 h0E;                /* 0x0E (14) */
    s32 w10;                /* 0x10 (16) */
    s32 w14;                /* 0x14 (20) */
    u8 b18;                 /* 0x18 (24) */
    u8 b19;                 /* 0x19 (25) */
    u8 b1A;                 /* 0x1A (26) */
    u8 b1B;                 /* 0x1B (27) */
    u8 b1C;                 /* 0x1C (28) */
    u8 b1D;                 /* 0x1D (29) */
    u8 b1E;                 /* 0x1E (30) */
    u8 b1F;                 /* 0x1F (31) */
    void *p20;              /* 0x20 (32) */
    void *p24;              /* 0x24 (36) */
    void *p28;              /* 0x28 (40) */
    void *p2C;              /* 0x2C (44) */
    u32 pad30;
    float w34;              /* 0x34 (52) */
    float w38;              /* 0x38 (56) */
    float w3C;              /* 0x3C (60) */
    s16 h40;                /* 0x40 (64) */
    s16 h42;                /* 0x42 (66) */
    float w44;              /* 0x44 (68) */
    float w48;              /* 0x48 (72) */
    u8 b4C;                 /* 0x4C (76) */
    u8 b4D;                 /* 0x4D (77) */
    u8 pad4E[0x22];         /* 0x4E..0x6F -> total 0x70 (112) */
} Param2D20;

extern Mgr2D20 *g_ptr_bd58;
extern s32 g_val_bd5c;

extern void func_01B066B8(s32 a0, s32 a1, s32 a2);
extern s32 func_01B04B70(s32 a0);
extern void func_0010D4A0(s32 a0, s32 a1);
struct Chr;
extern void func_0010D4D8(struct Chr *chr, int v);
extern void *func_001038F8(void);
extern void func_01B063F8(float *a0, float *a1);
extern void func_002DD0C0(float *dst, float *src);
extern void func_002DCE38(float *dst, float *a, float *b);
extern void func_01B02FF0(float *out);
extern void func_002B7BE8(s32 a0, Param2D20 *a1, float *a2, float *a3, float *a4);

static inline s32 lerp_i(s32 a, s32 b, s32 t, s32 max_t)
{
    return (a * t + b * (max_t - t)) / max_t;
}

void ovl_09209_01b02d20(void)
{
    Param2D20 param;        /* sp+0x00 (0) */
    float mtx70[16];        /* sp+0x70 (112) */
    float mtxB0[16];        /* sp+0xB0 (176) */
    float mtxF0[16];        /* sp+0xF0 (240) */
    float mtx130[16];       /* sp+0x130 (304) */
    float mtx170[16];       /* sp+0x170 (368) */
    float mtx1B0[16];       /* sp+0x1B0 (432) */
    float vec1F0[4];        /* sp+0x1F0 (496) */
    Mgr2D20 *mgr = g_ptr_bd58;
    s32 id;

    if (mgr->w62A8 > 0) {
        mgr->w62A8--;
    }

    func_01B066B8(-1, 15360, 12000);
    id = func_01B04B70(-1);
    func_0010D4A0(id, -1);
    func_0010D4D8((struct Chr *)id, -1);

    param.w00 = 92;
    param.w04 = func_001038F8();
    param.b08 = 68;
    param.b09 = 128;
    param.b0A = 0;
    param.w10 = 0;
    param.w14 = 0;
    param.b18 = 128;
    param.b19 = 128;
    param.b1A = 128;
    param.b1B = 128;
    param.b1C = 0;
    param.b1D = 0;
    param.b1E = 0;
    param.b1F = 0;
    param.h0C = 0;
    param.h0E = 0;
    param.w34 = 0.0f;
    param.w38 = 0.0f;
    param.w3C = 0.0f;
    param.h40 = 0;
    param.h42 = 0;
    param.w44 = 0.0f;
    param.w48 = 0.0f;
    param.b4C = lerp_i(128, 64, mgr->w62A8, 20);
    param.b4D = lerp_i(0, 64, mgr->w62A8, 20);

    func_01B063F8(mtxF0, mtx130);
    func_002DD0C0(mtx70, mgr->mtx980);
    func_002DCE38(mtxB0, mtx130, mtx70);
    func_002DCE38(mtxB0, mtxF0, mtxB0);

    mtx170[0] = 0.5f;
    mtx170[1] = 0.5f;
    mtx170[2] = 0.5f;
    mtx170[3] = 1.0f;
    mtx170[4] = 0.0f;
    mtx170[5] = 0.0f;
    mtx170[6] = 0.0f;
    mtx170[7] = 1.0f;
    mtx170[8] = 0.0f;
    mtx170[9] = 0.0f;
    mtx170[10] = 0.0f;
    mtx170[11] = 1.0f;
    mtx170[12] = 0.0f;
    mtx170[13] = 0.0f;
    mtx170[14] = 0.0f;
    mtx170[15] = 1.0f;

    func_01B02FF0(vec1F0);

    mtx1B0[0] = vec1F0[0];
    mtx1B0[1] = vec1F0[1];
    mtx1B0[2] = vec1F0[2];
    mtx1B0[3] = 20.0f;
    mtx1B0[4] = 0.0f;
    mtx1B0[5] = 0.0f;
    mtx1B0[6] = 0.0f;
    mtx1B0[7] = 1.0f;
    mtx1B0[8] = 0.0f;
    mtx1B0[9] = 0.0f;
    mtx1B0[10] = 0.0f;
    mtx1B0[11] = 1.0f;
    mtx1B0[12] = 0.0f;
    mtx1B0[13] = 0.0f;
    mtx1B0[14] = 0.0f;
    mtx1B0[15] = 1.0f;

    param.p20 = mtxB0;
    param.p24 = mtx170;
    param.p28 = mtx1B0;
    param.p2C = mtx70;
    func_002B7BE8(g_val_bd5c, &param, mtx70, mtx130, mtxF0);
    func_01B066B8(-1, -1, -1);
}
