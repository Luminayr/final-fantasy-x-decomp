#include "common.h"

#include "ovl_resident.h"
extern float D_01B0079C;
extern float D_01B007A8;
extern float D_01B007B4;
extern float D_01B009C0[4];
extern float D_01B009E0[4];
extern s32 D_01B00A30;
extern s32 D_01B00A38;
extern float D_01B00A70[4];

extern void *func_00107378(void *, void *);
extern s32 func_01B00F48(s32);
extern float func_01B00E10(s32);
extern float func_001109B0(void *);
extern void func_00108910(void *, s32, void *);
extern void func_001AF2E8(void *);
extern void func_001E4C30(s32, float);
extern void func_01B026A0(void *, void *, void *);
extern void func_002DD080(void *, void *, void *);

#define SHARED_FN func_01B00FF0
#define SHARED_S1 func_01B00F48
#define SHARED_S2 D_01B00A30
#define SHARED_S3 D_01B00A38
#define SHARED_S4 func_01B00E10
#include "shared/func_01B01038_09232.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3
#undef SHARED_S4

void func_01B011D8(void *s3) {
    float m0[16];
    float m1[16];
    float v80[4];
    float v90[4];
    s32 r[2];
    float vB0[4];
    float vC0[4];

    func_002DD128(s3);
    func_002DD128(m1);
    func_002DD128(m0);
    r[0] = func_01B00F48(D_01B00A30);
    r[1] = func_01B00F48(D_01B00A38);
    if (r[0] == 1 && r[1] == 1) {
        func_002DD0B0(vB0, D_01B00A70);
        vB0[1] = D_01B009C0[1];
        func_01B026A0(m1, vB0, D_01B009C0);
    } else if (r[0] == 0 && r[1] == 0) {
        func_002DD0B0(vC0, D_01B00A70);
        vC0[1] = D_01B009C0[1];
        func_01B026A0(m1, vC0, D_01B009C0);
    } else {
        func_001B6790(D_01B00A38, v80);
        func_001B6790(D_01B00A30, v90);
        func_01B026A0(m1, v80, v90);
    }
    func_002DCE38(s3, m1, s3);
    func_002DD080(s3, s3, D_01B009C0);
    m0[0] = D_01B009E0[0] * 0.001f;
    m0[5] = D_01B009E0[1] * 0.001f;
    m0[10] = D_01B009E0[2] * 0.001f;
    func_002DCE38(s3, s3, m0);
}
