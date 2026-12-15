#ifndef PARTICLE_TAIL_H
#define PARTICLE_TAIL_H

#include "ffx/t6.h"

/* The two matrices hold the source basis and the projected copy.
 * The point vectors also serve as scratch space during color setup. */
typedef struct TailDrawWork {
    Vec4 basis[4], projected[4];
    Vec4 current, previous, delta, next;
    Vec4 tmp;
    Vec4 color, colorStep;
    ShapeDrawWork shape;
} TailDrawWork;

/* Color channels wrap at 16 bits. Drawing interprets the result as signed. */
typedef struct TailColors {
    u16 start[4], end[4];
    u16 startVelocity[4], startAcceleration[4];
    u16 endVelocity[4], endAcceleration[4];
} TailColors;

typedef struct TailWork {
    TailColors colors;
    Vec4 points[28];
    s32 time;
    s16 unk1F4;
    u16 seed;
    u8 index;
} TailWork;

typedef struct TailHazeWork {
    TailColors colors;
    Vec4 points[27];
    ParticleFadeWork offset;
    s32 time;
    s16 unk1F0;
    u16 seed;
    u8 index;
} TailHazeWork;

/* Initialization clears each RGBA vector in a single 64-bit store. */
typedef union TailStorage {
    TailWork trail;
    TailHazeWork haze;
    u64 colorGroups[6];
} TailStorage;

typedef struct TailKey {
    s32 frame;
    u32 animation;
    s32 rate;
    float startScale, endScale, scaleVariation, spacing;
    u8 count, drawFirst;
    u16 randomRoll;
    TailColors delta;
} TailKey;

typedef struct TailMatrixKey {
    TailKey tail;
    u8 enable800, enable400, useSlot3;
} TailMatrixKey;

typedef struct TailHazeKey {
    s32 frame;
    u32 animation;
    s32 rate;
    float startScale, endScale, scaleVariation, spacing;
    ParticleFadeWork offset;
    float width, height;
    TailColors delta;
    u8 count, drawFirst, randomRoll, bufferOffset, flags;
} TailHazeKey;

/* Scratch allocation shared by the two shape renderers. */
typedef struct TailBuf {
    Vec4 view[4];
    Vec4 proj[4];
    Vec4 ax[2];
    u8 padA0[0x20];
    Vec4 out[4];
    Vec4 save[3];
    u8 reserved[0x50];
} TailBuf;

extern float eff_sin_t[];

static inline void tailClearColors(TailStorage *w)
{
    w->colorGroups[0] = 0;
    w->colorGroups[1] = 0;
    w->colorGroups[2] = 0;
    w->colorGroups[3] = 0;
    w->colorGroups[4] = 0;
    w->colorGroups[5] = 0;
}

static inline void tailApplyDelta(TailWork *w, const TailKey *key)
{
    w->colors.start[0] += key->delta.start[0];
    w->colors.start[1] += key->delta.start[1];
    w->colors.start[2] += key->delta.start[2];
    w->colors.start[3] += key->delta.start[3];
    w->colors.startVelocity[0] += key->delta.startVelocity[0];
    w->colors.startVelocity[1] += key->delta.startVelocity[1];
    w->colors.startVelocity[2] += key->delta.startVelocity[2];
    w->colors.startVelocity[3] += key->delta.startVelocity[3];
    w->colors.startAcceleration[0] += key->delta.startAcceleration[0];
    w->colors.startAcceleration[1] += key->delta.startAcceleration[1];
    w->colors.startAcceleration[2] += key->delta.startAcceleration[2];
    w->colors.startAcceleration[3] += key->delta.startAcceleration[3];
    w->colors.end[0] += key->delta.end[0];
    w->colors.end[1] += key->delta.end[1];
    w->colors.end[2] += key->delta.end[2];
    w->colors.end[3] += key->delta.end[3];
    w->colors.endVelocity[0] += key->delta.endVelocity[0];
    w->colors.endVelocity[1] += key->delta.endVelocity[1];
    w->colors.endVelocity[2] += key->delta.endVelocity[2];
    w->colors.endVelocity[3] += key->delta.endVelocity[3];
    w->colors.endAcceleration[0] += key->delta.endAcceleration[0];
    w->colors.endAcceleration[1] += key->delta.endAcceleration[1];
    w->colors.endAcceleration[2] += key->delta.endAcceleration[2];
    w->colors.endAcceleration[3] += key->delta.endAcceleration[3];
}

#endif
