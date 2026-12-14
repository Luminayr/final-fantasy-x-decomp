#ifndef FFX_SPRITE_RING_H
#define FFX_SPRITE_RING_H

#include "p6_node.h"
#include "sprite_animation.h"

typedef struct {
    float pos[4];
    SpriteFrameCursor anim;
    float vx;
    float vy;
    float vz;
    float baseScale;
    u32 animationIndex;
    union {
        u32 color;
        struct {
            u8 r;
            u8 g;
            u8 b;
            u8 a;
        } rgba;
    } c;
    float growth;
    u32 rot;
    u8 active;
    u8 pad35[11];
} SpriteParticle; /* Each ring entry occupies 0x40 bytes. */

typedef struct {
    P6Node node;
    u16 capacity, stride;
    SpriteParticle *storage;
    SpriteParticle *p[2];
    u16 n[2];
    u16 writeIndex, usedCount, readIndex;
    u8 pad36[2];
} SpriteRing;

typedef struct {
    SpriteRing *ring;
    u16 n;
    u16 out_n[2];
    u16 pad0A;
    SpriteParticle *out_p[2];
} SpriteSpawnBatch;

#endif
