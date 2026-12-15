#ifndef FFX_PARTICLE_SCROLL_H
#define FFX_PARTICLE_SCROLL_H

#include "ffx/t6.h"

/* In this variant the 0x100 switch precedes the matrix switch.
 * A low byte of 0xff selects the model's default draw ID. */
typedef struct ParticleScrollKey {
    u32 triggerTime;
    u32 resIdx;
    ParticleUvMotion delta;
    union {
        u16 value;
        u8 low;
    } drawId;
    u8 flags;
    u8 enable200;
    u8 enable100;
    u8 useMatrix;
    u8 useExtraWork;
    u8 pad27;
} ParticleScrollKey;

typedef struct ParticleScrollWork {
    ParticleScrollKey *src;
    ParticleUvMotion uv;
} ParticleScrollWork;

extern double func_002E8D40(double, double);

#define ADVANCE_PARTICLE_UV(work, key, triggered) { \
    if (triggered) { \
        (work)->uv.vu += (key)->delta.vu; \
        (work)->uv.au += (key)->delta.au; \
        (work)->uv.vv += (key)->delta.vv; \
        (work)->uv.av += (key)->delta.av; \
    } \
    (work)->uv.vu += (work)->uv.au; \
    (work)->uv.u += (work)->uv.vu; \
    (work)->uv.vv += (work)->uv.av; \
    (work)->uv.v += (work)->uv.vv; \
    (work)->uv.u = (float)func_002E8D40((double)(work)->uv.u, 32768.0); \
    (work)->uv.v = (float)func_002E8D40((double)(work)->uv.v, 32768.0); \
}

#endif
