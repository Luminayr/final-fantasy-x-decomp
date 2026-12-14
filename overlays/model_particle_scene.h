#ifndef FFX_MODEL_PARTICLE_SCENE_H
#define FFX_MODEL_PARTICLE_SCENE_H

#include "particle_emit_types.h"
#include "p8_types.h"

typedef struct {
    float min[4];
    float max[4];
} ModelParticleBounds;

/* Scenes 09607 and 09656 share this layout. */
typedef struct {
    u8 pad00[0x2B04];
    float heading;
    u8 pad2B08[0x38];
    float origin[4];
    u8 pad2B50[0x30];
    ModelParticleBounds bounds;
    u8 pad2BA0[0x320];
    Emitter emitter;
    u8 pad3668[0x588];
    P8Task *updateTask;
} ParticleScene9607;

typedef struct {
    u8 pad00[0x1474];
    float heading;
    u8 pad1478[0x38];
    float origin[4];
    u8 pad14C0[0x50];
    ModelParticleBounds bounds;
    u8 pad1530[0xA50];
    Emitter emitter;
    u8 pad2728[0xA4C];
    P8Task *updateTask;
} ParticleScene9649;

typedef struct {
    u8 pad00[0xC24];
    float heading;
    u8 padC28[0x38];
    float origin[4];
    u8 padC70[0x50];
    ModelParticleBounds bounds;
    u8 padCE0[0xA50];
    Emitter emitter;
    u8 pad1ED8[0xA5C];
    P8Task *updateTask;
} ParticleScene9351;

#endif
