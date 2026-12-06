#include "vu0.h"

typedef struct {
    char pad00[0xAB0];
    float mAB0[12];
    float vAE0[4];
    float rot[4];
    float pos[4];
    float vel[4];
    float acc[4];
    char padB30[0x17C];
    s32 timer;
} Work1D98;

extern Work1D98 *D_01B09058;
extern void func_01B03E68(s32, float *);
extern void func_01B03F38(s32, float *, float *);
extern void func_01B03928(s32, s32, float);
extern void func_01B034B0(s32, s32);
extern void func_01B04D88(void *);

void ovl_09438_01b01d98(void *a0)
{
    Work1D98 *s2 = D_01B09058;
    float *vel;
    float *pos;
    float *m;

    {
        float *p = &s2->rot[0];
        float a = *p + 0.0314159282f;
        if (a > 3.14159274f) {
            a -= 6.28318548f;
        } else if (a < -3.14159274f) {
            a += 6.28318548f;
        }
        *p = a;
    }

    {
        float *p = &s2->rot[1];
        float a = *p + 0.0628318563f;
        if (a > 3.14159274f) {
            a -= 6.28318548f;
        } else if (a < -3.14159274f) {
            a += 6.28318548f;
        }
        *p = a;
    }

    {
        register float *acc __asm__("$3") = s2->acc;
        vel = s2->vel;
        VU0_LQC2(1, 0, vel);
        VU0_LQC2(2, 0, acc);
        VU0_OP("vadd.xyz $vf1, $vf1, $vf2");
        VU0_SQC2(1, 0, vel);
    }

    pos = s2->pos;
    VU0_LQC2(1, 0, pos);
    VU0_LQC2(2, 0, vel);
    VU0_OP("vadd.xyz $vf1, $vf1, $vf2");
    VU0_SQC2(1, 0, pos);

    m = s2->mAB0;
    func_01B03E68(0, m);
    func_01B03F38(0, m, s2->rot);

    MMI_COPY_LQ_A3(s2->vAE0, pos);
    MMI_COPY_SQ_A3(s2->vAE0);

    s2->timer--;
    if (s2->timer == 10) {
        func_01B03928(0, 10, 0.0f);
    }
    if (s2->timer <= 0) {
        func_01B034B0(0, 0);
        func_01B04D88(a0);
    }
}
