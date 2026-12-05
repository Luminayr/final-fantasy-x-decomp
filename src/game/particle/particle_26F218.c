/* tu_295 0x26f218-0x26fbf8: low; unk_26F218 (config/tu_map.tsv) */
#include "common.h"
#include "vu0.h"
#include "ffx/w8.h"
#include "ffx/q6.h"
#include "ffx/u4.h"
#include "ffx/t6.h"
#include "ffx/w9.h"

s8 func_0026F218(s8 a, float s) {
    return a * s - a;
}

typedef struct {
    s32 key;
    s32 dst;
    s8 d[4];
    u8 range;
} FxKeyB;

typedef struct {
    s32 key;
    s32 dst;
    s16 d[4];
    u8 range;
} FxKeyH;

static inline float rand_01(void) {
    float a;
    register int t __asm__("$8");

    MIPS_ADDI0(t, -1);
    VU0_QMTC2_NI(2, t);
    VU0_OP("vrxor R, $vf2x");
    VU0_OP("vitof0.x $vf2, $vf2");
    VU0_OP("vrnext.x $vf1, R");
    VU0_OP("vadd.x $vf1, $vf1, $vf2");
    VU0_QMFC2_NI(a, 1);
    return a;
}

void func_0026F248(ScriptWork *base, FxKeyB *k, ScriptCtx *ctx)
{
    register FxKeyB *kp __asm__("$17") = k;
    u8 *dst;
    float *v;

    if (D_006A3BC4 == 0) {
        __asm__("" : "+r"(kp), "+r"(base));
        if (kp->key == base->owner) {
            float a = rand_01();
            if (kp->range != 0) {
                a += rand_01();
            } else {
                a += a;
            }
            v = SLOT_WORK(float, base, ctx, 0);
            *v = a;
            if (kp->dst != -1) {
                dst = (u8 *)((char *)base + (kp->dst + 0xA0));
            } else {
                dst = (u8 *)D_006EA450;
            }
            dst[0] += func_0026F218(kp->d[0], *v);
            dst[1] += func_0026F218(kp->d[1], *v);
            dst[2] += func_0026F218(kp->d[2], *v);
            dst[3] += func_0026F218(kp->d[3], *v);
        }
    }
}

s8 func_0026F380(s8 a, float s) {
    return a * s;
}

void func_0026F3A8(ScriptWork *base, FxKeyB *k, ScriptCtx *ctx)
{
    register FxKeyB *kp __asm__("$17") = k;
    u8 *dst;
    float *v;

    if (D_006A3BC4 == 0) {
        __asm__("" : "+r"(kp), "+r"(base));
        if (kp->key == base->owner) {
            float a = rand_01();
            if (kp->range != 0) {
                a = (a + rand_01()) * 0.5f;
            }
            v = SLOT_WORK(float, base, ctx, 0);
            *v = a;
            if (kp->dst != -1) {
                dst = (u8 *)((char *)base + (kp->dst + 0xA0));
            } else {
                dst = (u8 *)D_006EA450;
            }
            dst[0] += func_0026F380(kp->d[0], *v);
            dst[1] += func_0026F380(kp->d[1], *v);
            dst[2] += func_0026F380(kp->d[2], *v);
            dst[3] += func_0026F380(kp->d[3], *v);
        }
    }
}

s8 func_0026F4E8(s8 a, float s) {
    return a * s;
}

void func_0026F510(ScriptWork *base, FxKeyB *k, ScriptCtx *ctx)
{
    register FxKeyB *kp __asm__("$17") = k;
    u8 *dst;
    float *v;

    if (D_006A3BC4 == 0) {
        __asm__("" : "+r"(kp), "+r"(base));
        if (kp->key == base->owner) {
            float a = rand_01();
            a = -a;
            if (kp->range != 0) {
                a = (a - rand_01()) * 0.5f;
            }
            v = SLOT_WORK(float, base, ctx, 0);
            *v = a;
            if (kp->dst != -1) {
                dst = (u8 *)((char *)base + (kp->dst + 0xA0));
            } else {
                dst = (u8 *)D_006EA450;
            }
            dst[0] += func_0026F4E8(kp->d[0], *v);
            dst[1] += func_0026F4E8(kp->d[1], *v);
            dst[2] += func_0026F4E8(kp->d[2], *v);
            dst[3] += func_0026F4E8(kp->d[3], *v);
        }
    }
}

s16 func_0026F650(s16 a, float s) {
    return a * s - a;
}

void func_0026F680(ScriptWork *base, FxKeyH *k, ScriptCtx *ctx)
{
    register FxKeyH *kp __asm__("$17") = k;
    u16 *dst;
    float *v;

    if (D_006A3BC4 == 0) {
        __asm__("" : "+r"(kp), "+r"(base));
        if (kp->key == base->owner) {
            float a = rand_01();
            if (kp->range != 0) {
                a += rand_01();
            } else {
                a += a;
            }
            v = SLOT_WORK(float, base, ctx, 0);
            *v = a;
            if (kp->dst != -1) {
                dst = (u16 *)((char *)base + (kp->dst + 0xA0));
            } else {
                dst = (u16 *)D_006EA450;
            }
            dst[0] += func_0026F650(kp->d[0], *v);
            dst[1] += func_0026F650(kp->d[1], *v);
            dst[2] += func_0026F650(kp->d[2], *v);
            dst[3] += func_0026F650(kp->d[3], *v);
        }
    }
}

s16 func_0026F7B8(s16 a, float s) {
    return a * s;
}

void func_0026F7E0(ScriptWork *base, FxKeyH *k, ScriptCtx *ctx)
{
    register FxKeyH *kp __asm__("$17") = k;
    u16 *dst;
    float *v;

    if (D_006A3BC4 == 0) {
        __asm__("" : "+r"(kp), "+r"(base));
        if (kp->key == base->owner) {
            float a = rand_01();
            if (kp->range != 0) {
                a = (a + rand_01()) * 0.5f;
            }
            v = SLOT_WORK(float, base, ctx, 0);
            *v = a;
            if (kp->dst != -1) {
                dst = (u16 *)((char *)base + (kp->dst + 0xA0));
            } else {
                dst = (u16 *)D_006EA450;
            }
            dst[0] += func_0026F7B8(kp->d[0], *v);
            dst[1] += func_0026F7B8(kp->d[1], *v);
            dst[2] += func_0026F7B8(kp->d[2], *v);
            dst[3] += func_0026F7B8(kp->d[3], *v);
        }
    }
}

s16 func_0026F920(s16 a, float s) {
    return a * s;
}

void func_0026F948(ScriptWork *base, FxKeyH *k, ScriptCtx *ctx)
{
    register FxKeyH *kp __asm__("$17") = k;
    u16 *dst;
    float *v;

    if (D_006A3BC4 == 0) {
        __asm__("" : "+r"(kp), "+r"(base));
        if (kp->key == base->owner) {
            float a = rand_01();
            a = -a;
            if (kp->range != 0) {
                a = (a - rand_01()) * 0.5f;
            }
            v = SLOT_WORK(float, base, ctx, 0);
            *v = a;
            if (kp->dst != -1) {
                dst = (u16 *)((char *)base + (kp->dst + 0xA0));
            } else {
                dst = (u16 *)D_006EA450;
            }
            dst[0] += func_0026F920(kp->d[0], *v);
            dst[1] += func_0026F920(kp->d[1], *v);
            dst[2] += func_0026F920(kp->d[2], *v);
            dst[3] += func_0026F920(kp->d[3], *v);
        }
    }
}

float func_0026FA88(float a, float b) {
    return a * b - a;
}

float func_0026FA98(u8 range) {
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


void func_0026FAF0(ScriptWork *base, T6_FxKeyF *k, ScriptCtx *ctx)
{
    float *v;
    float *dst;

    if (D_006A3BC4 == 0) {
        if (base->owner == 0) {
            v = SLOT_WORK(float, base, ctx, 0);
            v[0] = func_0026FA98(k->range);
            v[1] = func_0026FA98(k->range);
            v[2] = func_0026FA98(k->range);
        } else if (k->key == base->owner) {
            v = SLOT_WORK(float, base, ctx, 0);
        } else {
            return;
        }
        if (k->dst != -1) {
            dst = (float *)((char *)base + (k->dst + 0xA0)); /* DEBT(CAST): work area named by the key */
        } else {
            dst = (float *)D_006EA450; /* DEBT(CAST): scratch target */
        }
        dst[0] += func_0026FA88(k->d[0], v[0]);
        dst[1] += func_0026FA88(k->d[1], v[1]);
        dst[2] += func_0026FA88(k->d[2], v[2]);
    }
}
