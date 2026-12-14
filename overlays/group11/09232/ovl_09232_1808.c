#include "ffx/particle_step.h"
#include "common.h"

extern void *D_006A3924;
extern u8 D_006A3930[];
extern u8 D_006A3970[];
extern u8 D_006A39B0[];
extern u8 D_006A3A70[];
extern u8 D_006A3AB0[];
extern float D_01B00798;
extern float D_01B007A0;
extern float D_01B007A4;
extern u8 D_01B00808[];
extern float D_01B009D0[4];
extern float D_01B00A50[4];

extern void func_002DD0B0(void *, void *);
extern void func_002DD128(void *);
extern void func_01B02610(void *, float);
extern void func_002DD038(void *, void *, void *);
extern void func_01B026A0(void *, void *);
extern void func_002DD080(void *, void *, void *);
extern void func_002DCE38(void *, void *, void *);
extern s32 func_00267FA0(void *, s32);

s32 func_01B01808(void *s4) {
    float m1[16];
    float m2[16];
    float v1[4];
    float v2[4];

    func_002DD0B0(v1, D_01B009D0);
    v1[1] = D_01B009D0[1] + D_01B007A4 * D_01B00798;
    func_002DD128(m1);
    func_01B02610(m2, D_01B007A0 * D_01B00798);
    func_002DD038(v2, D_01B00A50, D_01B009D0);
    v2[1] = 0.0f;
    func_01B026A0(m1, v2);
    func_002DD080(m1, m1, v1);
    func_002DCE38(D_006A3930, m1, m2);
    func_002DCE38(D_006A39B0, D_006A3970, D_006A3930);
    func_002DCE38(D_006A3AB0, D_006A3A70, D_006A39B0);
    {
        void *h = D_01B00808;
        *(volatile void **)&D_006A3924 = h;
    }
    return func_00267FA0(s4, PARTICLE_STEP_CALLBACKS) == 0;
}
