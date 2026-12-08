/* tu_175 0x1a5358-0x1a55a8: medium; rcfxGravity (config/tu_map.tsv) */
#include "common.h"
#include "ffx/r2.h"
#include "ffx/q3.h"
#include "ffx/s2.h"
#include "ffx/v2.h"
#include "ffx/g2.h"
#include "vu0.h"

typedef struct {
    float x, y, z, w;
} GravVec;

float func_0018F0E8(void *, void *);

void func_001A5358(void *arg0, void *arg1)
{
    u8 *a = (u8 *)arg0;
    u8 *b = (u8 *)arg1;
    GravVec t0;
    GravVec t1;
    float t = *(float *)b;
    GravVec *nrm = *(GravVec **)(b + 0x1C);
    s32 cnt = *(s32 *)(b + 0x10);
    GravVec *dst = *(GravVec **)(b + 0x24);
    float s;
    s32 i;

    if (*(float *)(a + 0x48) < t) {
        *(float *)(a + 0x44) = *(float *)(a + 0x48);
        *(float *)(a + 0x4C) = *(float *)(a + 0x50);
        *(float *)(a + 0x48) = *(float *)(a + 0x48) + *(float *)(a + 0x40);
        *(float *)(a + 0x50) = 1.0f - (func_002EFD78() * 4.656613e-10f) * 2.0f;
    }
    t = (t - *(float *)(a + 0x44)) / *(float *)(a + 0x40);
    t = t * t * (3.0f - (t + t));
    s = *(float *)(a + 0x4C) + (*(float *)(a + 0x50) - *(float *)(a + 0x4C)) * t;
    {
        GravVec *tp = &t1;
        u8 *src = a + 0x30;
        u32 bits;

        MIPS_MFC1(bits, s);
        VU0_LQC2(31, 0, src);
        VU0_QMTC2_NI(30, bits);
        VU0_OP("vmulx.xyz $vf31, $vf31, $vf30x");
        VU0_SQC2(31, 0, tp);
    }

    VU0_LQC2(31, 0, a + 0x20);
    VU0_LQC2(30, 0, &t1);
    VU0_OP("vadd.xyz $vf31, $vf31, $vf30");
    VU0_SQC2_NR(31, 0, &t0);

    if (nrm != 0) {
        for (i = 0; i < cnt; i++) {
            float f = func_0018F0E8(&t0, &nrm[i]);
            VU0_LQC2_INPUTS(31, &nrm[i], f, &t1);
            VU0_QMTC2_NI(30, f);
            VU0_OP("vmulx.xyz $vf31, $vf31, $vf30x");
            VU0_SQC2(31, 0, &t1);

            VU0_LQC2(31, 0, &dst[i]);
            VU0_LQC2(30, 0, &t1);
            VU0_OP("vadd.xyz $vf31, $vf31, $vf30");
            VU0_SQC2(31, 0, &dst[i]);
        }
    } else if (cnt > 0) {
        GravVec *p = dst;
        GravVec *q = &t0;
        i = cnt;
        do {
            VU0_LQC2(31, 0, p);
            VU0_LQC2(30, 0, q);
            VU0_OP("vadd.xyz $vf31, $vf31, $vf30");
            VU0_SQC2(31, 0, p);
            p++;
            i--;
            VU0_OP("nop");
            VU0_OP_NR("nop");
        } while (i != 0);
    }
}

void *rcfxGravityNew(void) {
    void *p = _rcAlloc(0x30, D_0056DE60, 0x12);

    func_001A5558(p);
    return p;
}

void func_001A5550(void *p) {
    func_0018FC10(p);
}

void _m2c_func_001A5558_func_001A55A8() __asm__("func_001A55A8");
/* DEBT(CAST) */
void func_001A5558(void *p) {
    (*(s32 *)((u8 *)(p) + (0))) = 0x30002;
    (*(s32 **)((u8 *)(p) + (4))) = &func_001A5550;
    (*(s32 **)((u8 *)(p) + (0x14))) = &_m2c_func_001A5558_func_001A55A8;
    (*(s32 *)((u8 *)(p) + (8))) = 0;
    (*(s32 *)((u8 *)(p) + (0xC))) = 0;
    (*(s32 *)((u8 *)(p) + (0x10))) = 0;
    (*(s32 *)((u8 *)(p) + (0x18))) = 0;
    (*(float *)((u8 *)(p) + (0x28))) = (*(float *)((u8 *)(p) + (0x2C))) = 0.0f;
    (*(float *)((u8 *)(p) + (0x24))) = 0.0f;
    (*(float *)((u8 *)(p) + (0x20))) = 0.0f;
}
