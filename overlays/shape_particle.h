#ifndef FFX_SHAPE_PARTICLE_H
#define FFX_SHAPE_PARTICLE_H

#include "p9_motion_types.h"

/* Common prefix of particles returned by the battle effect allocators. */
typedef struct {
    ShapePlayer animation;
    u8 pad0C[4];
    float position[4];
    float velocity[3], angle;
    float scale;
    float f34;
    int life, colorDuration, colorFrame;
    ShapeColor startColor, endColor;
} ShapeParticle;

/* Alternate layout used by the second burst in 09294 and 09295. */
typedef struct {
    u8 pad00[0x10];
    float position[4];
    float f20, f24, f28, f2C;
    float f30, f34, f38;
    u8 pad3C[4];
    float f40, angle, f48, scale;
    s32 life, colorDuration, colorFrame;
    ShapeColor startColor, endColor;
} BurstParticle;

#endif
