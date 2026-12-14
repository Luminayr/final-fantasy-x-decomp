#include "model_trail.h"
#include "vu0.h"

#define MMI_COPY_LQ_A3_V0(src, dst) __asm__ volatile("lq $7, 0(%1)" : : "r"(dst), "r"(src) : "$7", "memory")
#define MMI_COPY_SQ_A3_V1(dst) __asm__ volatile("sq $7, 0(%0)" : "=r"(dst) : "0"(dst) : "memory")

extern u8 *D_01B0A8E8;
extern u8 D_01B0A7A0[];

int func_01B06928(void *a0, void *a1);
void func_01B064B8(void *a0, void *a1, int a2, int a3, int a4, void *a5, float f0);
void func_01B04D78(int a0, int a1, float f0);
void func_01B05388(int a0, void *a1, void *a2);

void func_01B02C88(u8 *a0)
{
    u8 *s1 = D_01B0A8E8;
    int cnt = *(int *)(a0 + 0x2C);

    cnt--;
    if (cnt == 0) {
        func_01B06928(D_01B0A7A0, s1 + 0x390);
        func_01B06928(D_01B0A7A0, s1 + 0x4C0);
        a0[0x56] = 1;
    } else {
        int d = 10;
        int val;
        u8 *v1;

        *(int *)(a0 + 0x2C) = cnt;
        val = (cnt << 12) / d;
        v1 = s1 + 0x390;
        *(u16 *)(v1 + 0x74) = val;
        *(u16 *)(v1 + 0x72) = val;
        *(u16 *)(v1 + 0x70) = val;
        v1 = s1 + 0x4C0;
        *(u16 *)(v1 + 0x74) = val;
        *(u16 *)(v1 + 0x72) = val;
        *(u16 *)(v1 + 0x70) = val;
    }
}

void func_01B02D38(void)
{
    u8 *s1 = D_01B0A8E8;
    FadeScene *scene = (FadeScene *)s1;
    u8 *s0 = s1 + 0x130;
    float ang;

    func_01B064B8(D_01B0A7A0, s0, 1, 0, 0, 0, 0.25f);
    {
        u8 *dst = s1 + 0x200;
        u8 *src = s1 + 0xAC0;
        MMI_COPY_LQ_A3_V0(src, dst);
        MMI_COPY_SQ_A3_V1(dst);
        *(float *)(s0 + 0xC4) = scene->set.yaw;
        *(float *)(s0 + 0xD4) -= 200.0f;
        {
            u8 *dst2 = s1 + 0xAB0;
            MMI_COPY_LQ_A3_V0(dst, dst2);
            MMI_COPY_SQ_A3_V1(dst2);
        }
    }
    *(float *)(s1 + 0xAB4) -= 260.0f;
    func_01B04D78(-1, 1, 0.0f);
    ang = scene->set.yaw + 0.62831855f;
    if (ang > 3.1415927f) {
        ang -= 6.2831855f;
    } else if (ang < -3.1415927f) {
        ang += 6.2831855f;
    }
    *(float *)(s1 + 0xAA4) = ang;
    *(float *)(s1 + 0xAE4) = 0.15707964f;
    *(float *)(s1 + 0xAF4) = 0.0031415927f;
    scene->set.enabled = 1;
}

void func_01B02E80(void)
{
    func_01B04D78(-1, 10, 1.0f);
}

void func_01B02E98(void)
{
    u8 *s0 = D_01B0A8E8;
    float *p;
    float vel;
    float ang;
    ModelTrail *trail;
    int i;

    p = (float *)(s0 + 0xAA4);
    vel = *(float *)(s0 + 0xAE4) - *(float *)(s0 + 0xAF4);
    *(float *)(s0 + 0xAE4) = vel;
    ang = *p + vel;
    if (ang > 3.1415927f) {
        ang -= 6.2831855f;
    } else if (ang < -3.1415927f) {
        ang += 6.2831855f;
    }
    *p = ang;
    func_01B05388(-1, s0 + 0x9C0, s0 + 0xAA0);
    *(float *)(s0 + 0xAB4) += 15.0f;
    trail = ((FadeScene *)s0)->set.trails;
    for (i = 3; i >= 0; i--) {
        if (trail->startColor.rgba[3] < 0x18) {
            trail->startColor.rgba[3]++;
        }
        trail++;
    }
}
