#ifndef FFX_PARTICLE_KEY_H
#define FFX_PARTICLE_KEY_H

#include "ffx/types.h"
#include "vu0.h"

static inline float particleKeyRandom(void) {
    float a;
    register int t __asm__("$8"); /* DEBT(REG): VU0 random seed mix loads -1 through t0. */

    MIPS_ADDI0(t, -1);
    VU0_QMTC2_NI(2, t);
    VU0_OP("vrxor R, $vf2x");
    VU0_OP("vitof0.x $vf2, $vf2");
    VU0_OP("vrnext.x $vf1, R");
    VU0_OP("vadd.x $vf1, $vf1, $vf2");
    VU0_QMFC2_NI(a, 1);
    return a;
}

static inline void *particleKeyTarget(ScriptWork *base, s32 offset)
{
    return base->data + offset;
}

/* dst is a byte offset into ScriptWork.data, or -1 for scratch. */
typedef struct ParticleKeyFloat {
    s32 frameTime;
    s32 dst;
    u8 pad8[8];
    float delta[3];
    u8 pad1C[4];
    u8 range;
} ParticleKeyFloat;

typedef struct ParticleKeyByte {
    s32 frameTime;
    s32 dst;
    s8 delta[4];
    u8 range;
} ParticleKeyByte;

typedef struct ParticleKeyHalf {
    s32 frameTime;
    s32 dst;
    s16 delta[4];
    u8 range;
} ParticleKeyHalf;

#endif
