#ifndef FFX_09197_ANCHOR_EMITTER_H
#define FFX_09197_ANCHOR_EMITTER_H

#include "sprite_ring.h"

typedef struct {
    P6Node node;
    u8 pad1C[4];
    float position[4];
} SpriteOrigin;

typedef struct {
    P6Node node;
    u8 pad1C[0x84];
    float basis[12];
    float translation[4];
} SpriteAnchor;

typedef struct {
    P6RingNode ring;
    u8 pad38[8];
    float direction[4];
    SpriteOrigin *origin;
    SpriteAnchor *transform;
    ShapeAnimation *anims[2];
    float age;
    int live;
    u8 pad68[8];
    SpriteParticle particles[128];
} AnchorEmitter;

typedef struct {
    AnchorEmitter *object;
    P6Node *parent;
    SpriteParticle *storage;
    u16 capacity;
    u16 stride;
    SpriteOrigin *origin;
    SpriteAnchor *transform;
} AnchorEmitterInit;

void func_01B0A870(AnchorEmitterInit *init);

#endif
