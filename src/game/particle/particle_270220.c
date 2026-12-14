/* tu_297 0x270220-0x270bb8: low; unk_270220 (config/tu_map.tsv) */
#include "common.h"
#include "vu0.h"
#include "ffx/w8.h"
#include "ffx/q6.h"
#include "ffx/t6.h"
#include "ffx/w9.h"
#include "ffx/u4.h"

#define KEY_WORK(T, base, ofs) ((T *)((char *)(base) + ((ofs) + 0xA0)))
extern u8 _part_scratch_u8[] __asm__("D_006EA450");
extern u16 _part_scratch_u16[] __asm__("D_006EA450");

s8 func_00270220(s8 a, float s) {
    return a * s;
}

float func_00270248(u8 range) {
    float a;
    float b;
    register int t __asm__("$8");

    MIPS_ADDI0(t, -1);
    VU0_QMTC2_NI(2, t);
    VU0_OP("vrxor R, $vf2x");
    VU0_OP("vitof0.x $vf2, $vf2");
    VU0_OP("vrnext.x $vf1, R");
    VU0_OP("vadd.x $vf1, $vf1, $vf2");
    VU0_QMFC2_NI(a, 1);
    a = -a;
    if (range != 0) {
        MIPS_ADDI0(t, -1);
        VU0_QMTC2_NI(2, t);
        VU0_OP("vrxor R, $vf2x");
        VU0_OP("vitof0.x $vf2, $vf2");
        VU0_OP("vrnext.x $vf1, R");
        VU0_OP("vadd.x $vf1, $vf1, $vf2");
        VU0_QMFC2_NI(b, 1);
        a = (a - b) * 0.5f;
    }
    return a;
}

void func_002702B0(ScriptWork *base, T6_FxKeyB *k, T6_PrEnt *ctx)
{
    float *v;
    u8 *dst;

    if (D_006A3BC4 == 0) {
        if (k->key == base->frameTime) {
            v = SLOT_WORK(float, base, ctx, 0);
            v[0] = func_00270248(k->range);
            v[1] = func_00270248(k->range);
            v[2] = func_00270248(k->range);
            v[3] = func_00270248(k->range);
            if (k->dst != -1) {
                dst = KEY_WORK(u8, base, k->dst);
            } else {
                dst = _part_scratch_u8;
            }
            dst[0] += func_00270220(k->d[0], v[0]);
            dst[1] += func_00270220(k->d[1], v[1]);
            dst[2] += func_00270220(k->d[2], v[2]);
            dst[3] += func_00270220(k->d[3], v[3]);
        }
    }
}

s8 func_002703C0(s16 a, float s) {
    return a * s - a;
}

float func_002703F0(u8 range) {
    float a;
    float b;
    register int t __asm__("$8");

    MIPS_ADDI0(t, -1);
    VU0_QMTC2_NI(2, t);
    VU0_OP("vrxor R, $vf2x");
    VU0_OP("vitof0.x $vf2, $vf2");
    VU0_OP("vrnext.x $vf1, R");
    VU0_OP("vadd.x $vf1, $vf1, $vf2");
    VU0_QMFC2_NI(a, 1);
    if (range != 0) {
        MIPS_ADDI0(t, -1);
        VU0_QMTC2_NI(2, t);
        VU0_OP("vrxor R, $vf2x");
        VU0_OP("vitof0.x $vf2, $vf2");
        VU0_OP("vrnext.x $vf1, R");
        VU0_OP("vadd.x $vf1, $vf1, $vf2");
        VU0_QMFC2_NI(b, 1);
        a += b;
    } else {
        a += a;
    }
    return a;
}

void func_00270448(ScriptWork *base, T6_FxKeyH *k, T6_PrEnt *ctx)
{
    float *v;
    u16 *dst;

    if (D_006A3BC4 == 0) {
        if (k->key == base->frameTime) {
            v = SLOT_WORK(float, base, ctx, 0);
            v[0] = func_002703F0(k->range);
            v[1] = func_002703F0(k->range);
            v[2] = func_002703F0(k->range);
            v[3] = func_002703F0(k->range);
            if (k->dst != -1) {
                dst = KEY_WORK(u16, base, k->dst);
            } else {
                dst = _part_scratch_u16;
            }
            dst[0] += func_002703C0(k->d[0], v[0]);
            dst[1] += func_002703C0(k->d[1], v[1]);
            dst[2] += func_002703C0(k->d[2], v[2]);
            dst[3] += func_002703C0(k->d[3], v[3]);
        }
    }
}

s8 func_00270558(s16 a, float s) {
    return a * s;
}

float func_00270580(u8 range) {
    float a;
    float b;
    register int t __asm__("$8");

    MIPS_ADDI0(t, -1);
    VU0_QMTC2_NI(2, t);
    VU0_OP("vrxor R, $vf2x");
    VU0_OP("vitof0.x $vf2, $vf2");
    VU0_OP("vrnext.x $vf1, R");
    VU0_OP("vadd.x $vf1, $vf1, $vf2");
    VU0_QMFC2_NI(a, 1);
    if (range != 0) {
        MIPS_ADDI0(t, -1);
        VU0_QMTC2_NI(2, t);
        VU0_OP("vrxor R, $vf2x");
        VU0_OP("vitof0.x $vf2, $vf2");
        VU0_OP("vrnext.x $vf1, R");
        VU0_OP("vadd.x $vf1, $vf1, $vf2");
        VU0_QMFC2_NI(b, 1);
        a = (a + b) * 0.5f;
    }
    return a;
}

void func_002705E8(ScriptWork *base, T6_FxKeyH *k, T6_PrEnt *ctx)
{
    float *v;
    u16 *dst;

    if (D_006A3BC4 == 0) {
        if (k->key == base->frameTime) {
            v = SLOT_WORK(float, base, ctx, 0);
            v[0] = func_00270580(k->range);
            v[1] = func_00270580(k->range);
            v[2] = func_00270580(k->range);
            v[3] = func_00270580(k->range);
            if (k->dst != -1) {
                dst = KEY_WORK(u16, base, k->dst);
            } else {
                dst = _part_scratch_u16;
            }
            dst[0] += func_00270558(k->d[0], v[0]);
            dst[1] += func_00270558(k->d[1], v[1]);
            dst[2] += func_00270558(k->d[2], v[2]);
            dst[3] += func_00270558(k->d[3], v[3]);
        }
    }
}

s8 func_002706F8(s16 a, float s) {
    return a * s;
}

float func_00270720(u8 range) {
    float a;
    float b;
    register int t __asm__("$8");

    MIPS_ADDI0(t, -1);
    VU0_QMTC2_NI(2, t);
    VU0_OP("vrxor R, $vf2x");
    VU0_OP("vitof0.x $vf2, $vf2");
    VU0_OP("vrnext.x $vf1, R");
    VU0_OP("vadd.x $vf1, $vf1, $vf2");
    VU0_QMFC2_NI(a, 1);
    a = -a;
    if (range != 0) {
        MIPS_ADDI0(t, -1);
        VU0_QMTC2_NI(2, t);
        VU0_OP("vrxor R, $vf2x");
        VU0_OP("vitof0.x $vf2, $vf2");
        VU0_OP("vrnext.x $vf1, R");
        VU0_OP("vadd.x $vf1, $vf1, $vf2");
        VU0_QMFC2_NI(b, 1);
        a = (a - b) * 0.5f;
    }
    return a;
}

void func_00270788(ScriptWork *base, T6_FxKeyH *k, T6_PrEnt *ctx)
{
    float *v;
    u16 *dst;

    if (D_006A3BC4 == 0) {
        if (k->key == base->frameTime) {
            v = SLOT_WORK(float, base, ctx, 0);
            v[0] = func_00270720(k->range);
            v[1] = func_00270720(k->range);
            v[2] = func_00270720(k->range);
            v[3] = func_00270720(k->range);
            if (k->dst != -1) {
                dst = KEY_WORK(u16, base, k->dst);
            } else {
                dst = _part_scratch_u16;
            }
            dst[0] += func_002706F8(k->d[0], v[0]);
            dst[1] += func_002706F8(k->d[1], v[1]);
            dst[2] += func_002706F8(k->d[2], v[2]);
            dst[3] += func_002706F8(k->d[3], v[3]);
        }
    }
}

void func_00270898(char *base, T6_PrEnt *ctx)
{
    U4Wk10 *w = SLOT_WORK(U4Wk10, base, ctx, 0);

    w->f10 = 0.0f;
    w->f14 = 0.0f;
    w->f1C = w->f20 = w->f24 = w->f10;
}

typedef struct {
    u64 a;
    u64 b;
} Copy16;

typedef struct {
    s32 key;
    u8 pad4[0xC];
    Copy16 c10;
    float f20;
    float f24;
    float f28;
    float f2C;
    float f30;
} FxKey2708C8;

typedef struct {
    Copy16 c00;
    float f10;
    float f14;
    float f18;
    float f1C;
    float f20;
    float f24;
} Wk2708C8;

void func_002708C8(ScriptWork *base, FxKey2708C8 *k, T6_PrEnt *ctx)
{
    Wk2708C8 *w = SLOT_WORK(Wk2708C8, base, ctx, 0);

    if (D_006A3BC4 == 0) {
        w->f20 += w->f24;
        w->f1C += w->f20;
    }
    if (k->key == base->frameTime) {
        float r2, r;
        int bits;

        w->c00 = k->c10;
        w->f10 = k->f20;
        w->f14 = k->f24;
        r2 = w->f10 * w->f10 + w->f14 * w->f14;
        MIPS_MFC1(bits, r2);
        VU0_QMTC2_NI(2, bits);
        VU0_OP("vsqrt Q, $vf2x");
        VU0_OP("vwaitq");
        VU0_OP("vaddq.x $vf2, $vf0, Q");
        VU0_QMFC2_NI(bits, 2);
        __asm__ volatile("mtc1 %1, %0" : "=f"(r) : "r"(bits) : "memory");
        w->f18 = w->f10 / r;
        if (D_006A3BC4 == 0) {
            w->f1C += k->f28;
            w->f20 += k->f2C;
            w->f24 += k->f30;
        }
    }
}

extern float func_002DCEA0(void *, void *);

typedef struct ConeForceEvent {
    s32 frameTime;
    ScriptWorkRef cone;
    ScriptWorkRef origin;
    float divisor;
} ConeForceEvent;

typedef struct ConeForce {
    float direction[4];
    float radius;
    u8 pad14[4];
    float minDot;
    float strength;
} ConeForce;

void func_002709B0(u8 *base, ConeForceEvent *param, T6_PrEnt *ctx)
{
    float vec[4] __attribute__((aligned(16)));
    float *p0 = SLOT_WORK(float, base, ctx, 0);
    ConeForce *cone;
    float *origin;
    int bits;
    float dist;
    float dot;

    if (param->cone.classIndex != 0xFFFFFFFF) {
        cone = scriptWorkRef(&param->cone);
    } else {
        cone = (ConeForce *)D_006EA450;
    }
    if (param->origin.classIndex != 0xFFFFFFFF) {
        origin = scriptWorkRef(&param->origin);
    } else {
        origin = (float *)D_006EA450;
    }
    vec[0] = p0[0] - origin[0];
    vec[1] = p0[1] - origin[1];
    vec[2] = p0[2] - origin[2];
    VU0_LQC2(10, 0, vec);
    VU0_OP("vadd.xyz $vf8, $vf0, $vf10");
    VU0_OP("vmul.xyz $vf10, $vf10, $vf10");
    VU0_OP("vmove.xyz $vf9, $vf10");
    VU0_OP("vaddx.y $vf9, $vf9, $vf9x");
    VU0_OP("vaddy.z $vf9, $vf9, $vf9y");
    VU0_OP("vsqrt Q, $vf9z");
    VU0_OP("vwaitq");
    VU0_OP("vaddq.x $vf10, $vf0, Q");
    VU0_QMFC2_NI(bits, 10);
    VU0_OP("vdiv Q, $vf0w, $vf10x");
    VU0_OP("vwaitq");
    VU0_OP("vmulq.xyz $vf9, $vf8, Q");
    VU0_SQC2(9, 0, vec);
    __asm__ volatile("mtc1 %1, %0" : "=f"(dist) : "r"(bits));
    if (dist < cone->radius) {
        dot = func_002DCEA0(cone->direction, vec);
        if (dot > cone->minDot) {
            float t1 = (dot - cone->minDot) / (1.0f - cone->minDot);
            float t2 = (cone->radius - dist) / cone->radius;
            float *dst = SLOT_WORK(float, base, ctx, 1);
            float f = ((cone->strength * t1) * t2) / param->divisor;
            dst[0] += vec[0] * f;
            dst[1] += vec[1] * f;
            dst[2] += vec[2] * f;
        }
    }
}
