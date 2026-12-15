/* tu_297 0x270220-0x270bb8: low; unk_270220 (config/tu_map.tsv) */
#include "common.h"
#include "vu0.h"
#include "ffx/w8.h"
#include "ffx/q6.h"
#include "ffx/t6.h"
#include "ffx/particle_key.h"
#include "ffx/w9.h"
#include "ffx/u4.h"

s8 func_00270220(s8 a, float s) {
    return a * s;
}

float func_00270248(u8 range) {
    float a;
    float b;

    a = particleKeyRandom();
    a = -a;
    if (range != 0) {
        b = particleKeyRandom();
        a = (a - b) * 0.5f;
    }
    return a;
}

void func_002702B0(ScriptWork *base, ParticleKeyByte *k, T6_PrEnt *ctx)
{
    float *v;
    u8 *dst;

    if (D_006A3BC4 == 0) {
        if (k->frameTime == base->frameTime) {
            v = SLOT_WORK(float, base, ctx, 0);
            v[0] = func_00270248(k->range);
            v[1] = func_00270248(k->range);
            v[2] = func_00270248(k->range);
            v[3] = func_00270248(k->range);
            if (k->dst != -1) {
                dst = particleKeyTarget(base, k->dst);
            } else {
                dst = D_006EA450.bytes;
            }
            dst[0] += func_00270220(k->delta[0], v[0]);
            dst[1] += func_00270220(k->delta[1], v[1]);
            dst[2] += func_00270220(k->delta[2], v[2]);
            dst[3] += func_00270220(k->delta[3], v[3]);
        }
    }
}

s8 func_002703C0(s16 a, float s) {
    return a * s - a;
}

float func_002703F0(u8 range) {
    float a;
    float b;

    a = particleKeyRandom();
    if (range != 0) {
        b = particleKeyRandom();
        a += b;
    } else {
        a += a;
    }
    return a;
}

void func_00270448(ScriptWork *base, ParticleKeyHalf *k, T6_PrEnt *ctx)
{
    float *v;
    u16 *dst;

    if (D_006A3BC4 == 0) {
        if (k->frameTime == base->frameTime) {
            v = SLOT_WORK(float, base, ctx, 0);
            v[0] = func_002703F0(k->range);
            v[1] = func_002703F0(k->range);
            v[2] = func_002703F0(k->range);
            v[3] = func_002703F0(k->range);
            if (k->dst != -1) {
                dst = particleKeyTarget(base, k->dst);
            } else {
                dst = D_006EA450.halves;
            }
            dst[0] += func_002703C0(k->delta[0], v[0]);
            dst[1] += func_002703C0(k->delta[1], v[1]);
            dst[2] += func_002703C0(k->delta[2], v[2]);
            dst[3] += func_002703C0(k->delta[3], v[3]);
        }
    }
}

s8 func_00270558(s16 a, float s) {
    return a * s;
}

float func_00270580(u8 range) {
    float a;
    float b;

    a = particleKeyRandom();
    if (range != 0) {
        b = particleKeyRandom();
        a = (a + b) * 0.5f;
    }
    return a;
}

void func_002705E8(ScriptWork *base, ParticleKeyHalf *k, T6_PrEnt *ctx)
{
    float *v;
    u16 *dst;

    if (D_006A3BC4 == 0) {
        if (k->frameTime == base->frameTime) {
            v = SLOT_WORK(float, base, ctx, 0);
            v[0] = func_00270580(k->range);
            v[1] = func_00270580(k->range);
            v[2] = func_00270580(k->range);
            v[3] = func_00270580(k->range);
            if (k->dst != -1) {
                dst = particleKeyTarget(base, k->dst);
            } else {
                dst = D_006EA450.halves;
            }
            dst[0] += func_00270558(k->delta[0], v[0]);
            dst[1] += func_00270558(k->delta[1], v[1]);
            dst[2] += func_00270558(k->delta[2], v[2]);
            dst[3] += func_00270558(k->delta[3], v[3]);
        }
    }
}

s8 func_002706F8(s16 a, float s) {
    return a * s;
}

float func_00270720(u8 range) {
    float a;
    float b;

    a = particleKeyRandom();
    a = -a;
    if (range != 0) {
        b = particleKeyRandom();
        a = (a - b) * 0.5f;
    }
    return a;
}

void func_00270788(ScriptWork *base, ParticleKeyHalf *k, T6_PrEnt *ctx)
{
    float *v;
    u16 *dst;

    if (D_006A3BC4 == 0) {
        if (k->frameTime == base->frameTime) {
            v = SLOT_WORK(float, base, ctx, 0);
            v[0] = func_00270720(k->range);
            v[1] = func_00270720(k->range);
            v[2] = func_00270720(k->range);
            v[3] = func_00270720(k->range);
            if (k->dst != -1) {
                dst = particleKeyTarget(base, k->dst);
            } else {
                dst = D_006EA450.halves;
            }
            dst[0] += func_002706F8(k->delta[0], v[0]);
            dst[1] += func_002706F8(k->delta[1], v[1]);
            dst[2] += func_002706F8(k->delta[2], v[2]);
            dst[3] += func_002706F8(k->delta[3], v[3]);
        }
    }
}

typedef struct ConeForceKey {
    s32 frameTime;
    u8 pad4[0xC];
    ConeDirection direction;
    float radius, spread;
    float strength, rate, acceleration;
} ConeForceKey;

typedef struct ConeForceWork {
    ConeForce force;
    float rate, acceleration;
} ConeForceWork;

void func_00270898(ScriptWork *base, T6_PrEnt *ctx)
{
    ConeForceWork *w = SLOT_WORK(ConeForceWork, base, ctx, 0);

    w->force.radius = 0.0f;
    w->force.spread = 0.0f;
    w->force.strength = w->rate = w->acceleration = w->force.radius;
}

void func_002708C8(ScriptWork *base, ConeForceKey *k, T6_PrEnt *ctx)
{
    ConeForceWork *w = SLOT_WORK(ConeForceWork, base, ctx, 0);

    if (D_006A3BC4 == 0) {
        w->rate += w->acceleration;
        w->force.strength += w->rate;
    }
    if (k->frameTime == base->frameTime) {
        float r2, r;
        int bits;

        w->force.direction = k->direction;
        w->force.radius = k->radius;
        w->force.spread = k->spread;
        r2 = w->force.radius * w->force.radius + w->force.spread * w->force.spread;
        __asm__ volatile("mfc1 %0, %1" : "=r"(bits) : "f"(r2));
        __asm__ volatile("qmtc2.ni %0, $vf2" : : "r"(bits));
        __asm__ volatile("vsqrt Q, $vf2x");
        __asm__ volatile("vwaitq");
        __asm__ volatile("vaddq.x $vf2, $vf0, Q");
        __asm__ volatile("qmfc2.ni %0, $vf2" : "=r"(bits));
        __asm__ volatile("mtc1 %1, %0" : "=f"(r) : "r"(bits) : "memory");
        w->force.minDot = w->force.radius / r;
        if (D_006A3BC4 == 0) {
            w->force.strength += k->strength;
            w->rate += k->rate;
            w->acceleration += k->acceleration;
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

void func_002709B0(ScriptWork *base, ConeForceEvent *param, T6_PrEnt *ctx)
{
    float vec[4] __attribute__((aligned(16)));
    float *p0 = SLOT_WORK(float, base, ctx, 0);
    ConeForce *cone;
    float *origin;
    int bits;
    float dist;
    float dot;

    if (param->cone.classIndex != SCRIPT_CLASS_NONE) {
        cone = scriptWorkRef(&param->cone);
    } else {
        cone = &D_006EA450.cone;
    }
    if (param->origin.classIndex != SCRIPT_CLASS_NONE) {
        origin = scriptWorkRef(&param->origin);
    } else {
        origin = D_006EA450.vector;
    }
    vec[0] = p0[0] - origin[0];
    vec[1] = p0[1] - origin[1];
    vec[2] = p0[2] - origin[2];
    __asm__ volatile("lqc2     $vf10, 0(%1)\n"
                     "vadd.xyz $vf8, $vf0, $vf10\n"
                     "vmul.xyz $vf10, $vf10, $vf10\n"
                     "vmove.xyz $vf9, $vf10\n"
                     "vaddx.y  $vf9, $vf9, $vf9x\n"
                     "vaddy.z  $vf9, $vf9, $vf9y\n"
                     "vsqrt    Q, $vf9z\n"
                     "vwaitq\n"
                     "vaddq.x  $vf10, $vf0, Q\n"
                     "qmfc2.ni %0, $vf10\n"
                     "vdiv     Q, $vf0w, $vf10x\n"
                     "vwaitq\n"
                     "vmulq.xyz $vf9, $vf8, Q\n"
                     "sqc2     $vf9, 0(%1)"
                     : "=&r"(bits)
                     : "r"(vec)
                     : "memory");
    __asm__ volatile("mtc1 %1, %0" : "=f"(dist) : "r"(bits));
    if (dist < cone->radius) {
        dot = func_002DCEA0(&cone->direction.vector, vec);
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
