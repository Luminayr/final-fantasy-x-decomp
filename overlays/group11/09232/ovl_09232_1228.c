#include "common.h"

extern float D_01B009D0[4];
extern float D_01B009F0[4];
extern s32 D_01B00A40;
extern s32 D_01B00A48;
extern float D_01B00A80[4];

extern void func_002DD128(void *);
extern s32 func_01B00F80(s32);
extern void func_002DD0B0(void *, void *);
extern void func_01B02798(void *, void *, void *);
extern void func_001B6790(s32, void *);
extern void func_002DCE38(void *, void *, void *);
extern void func_002DD080(void *, void *, void *);

void func_01B01228(void *s1) {
    float m0[16];
    float m1[16];
    float v80[4];
    float v90[4];
    s32 team[2];

    func_002DD128(s1);
    func_002DD128(m1);
    func_002DD128(m0);
    team[0] = func_01B00F80(D_01B00A40);
    team[1] = func_01B00F80(D_01B00A48);
    if (team[0] == 1 && team[1] == 1) {
        float vB0[4];
        func_002DD0B0(vB0, D_01B00A80);
        vB0[1] = D_01B009D0[1];
        func_01B02798(m1, vB0, D_01B009D0);
    } else if (team[0] == 0 && team[1] == 0) {
        float vC0[4];
        func_002DD0B0(vC0, D_01B00A80);
        vC0[1] = D_01B009D0[1];
        func_01B02798(m1, vC0, D_01B009D0);
    } else {
        func_001B6790(D_01B00A48, v80);
        func_001B6790(D_01B00A40, v90);
        func_01B02798(m1, v80, v90);
    }
    func_002DCE38(s1, m1, s1);
    func_002DD080(s1, s1, D_01B009D0);
    m0[0] = D_01B009F0[0] * 0.00100000005f;
    m0[5] = D_01B009F0[1] * 0.00100000005f;
    m0[10] = D_01B009F0[2] * 0.00100000005f;
    func_002DCE38(s1, s1, m0);
}
