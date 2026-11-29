#include "common.h"

extern float D_01B0079C;
extern float D_01B007A8;
extern float D_01B007B4;
extern s32 D_01B00A40;
extern s32 D_01B00A48;

extern void func_00107378(void *, void *);
extern void func_002DD0B0(void *, void *);
extern s32 func_01B00F80(s32);
extern void func_002DCEC8(void *, void *);
extern void func_002DD998(void *, void *, float);
extern void func_001B6790(s32, void *);
extern void func_002DD038(void *, void *, void *);
extern float func_01B00E40(s32);
extern float func_001109B0(void *);
extern void func_00108910(void *, s32, void *);
extern void func_002DD020(void *, void *, void *);
extern void func_001AF2E8(void *);
extern void func_001E4C30(s32, float);

void func_01B01038(float *s3, void *s4) {
    float m[16];
    float v40[4];
    float v50[4];
    float v60[4];
    float v70[4];
    float v80[4];
    float v90[4];
    float vA0[4];
    s32 r[2];
    float f20;

    func_00107378(s4, m);
    func_002DD0B0(v40, &m[12]);
    r[0] = func_01B00F80(D_01B00A40);
    r[1] = func_01B00F80(D_01B00A48);
    if (r[0] == 1 && r[1] == 1) {
        func_002DD0B0(v50, &m[8]);
        func_002DCEC8(v50, v50);
        func_002DD998(v50, v50, -1.0f);
    } else if (r[0] == 0 && r[1] == 0) {
        func_002DD0B0(v50, &m[8]);
        func_002DCEC8(v50, v50);
        func_002DD998(v50, v50, -1.0f);
    } else {
        func_001B6790(D_01B00A48, v90);
        func_001B6790(D_01B00A40, vA0);
        func_002DD038(v50, vA0, v90);
        func_002DCEC8(v50, v50);
    }
    f20 = func_01B00E40(D_01B00A48) + D_01B007B4;
    func_001109B0(s4);
    func_00108910(s4, 16, v60);
    func_002DD998(v70, v50, f20 + D_01B0079C);
    func_002DD020(s3, v40, v70);
    func_001AF2E8(v80);
    s3[1] += D_01B007A8;
    func_001E4C30(0, D_01B0079C);
    func_001E4C30(1, f20);
    func_001E4C30(2, s3[0]);
    func_001E4C30(3, s3[1]);
    func_001E4C30(4, s3[2]);
}
