#ifndef FFX_MODEL_PARTICLE_SCENE_H
#define FFX_MODEL_PARTICLE_SCENE_H

#include "particle_emit_types.h"
#include "p8_types.h"

typedef struct {
    float min[4];
    float max[4];
} ModelParticleBounds;

typedef struct {
    u8 pad00[0xC4];
    float heading;
    u8 padC8[8];
    float position[4];
    float scale[4];
    u8 padF0[0x10];
    void (*onEvent)(void);
    void (*update)(void);
    u8 pad108[0x18];
    union {
        void *ptr;
        s32 value;
    } arg;
    u16 flags;
    u8 mode, pad127[9];
} ParticleModel;

/* Scenes 09607 and 09656 share this layout. */
typedef struct {
    u8 pad00[0x5F0];
    ParticleModel sourceModel;
    u8 pad720[0x260];
    ParticleModel model;
    u8 padAB0[0x130];
    ParticleModel targetModels[24]; /* Three staggered instances per target. */
    ParticleModel pair[2];
    u8 transform[0x30];
    float sourceCopy[4];
    float facing[4];
    float source[4];
    float start[4];
    float ground[4];
    float origin[4];
    float offsetPoint[4];
    u8 pad2B60[0x20];
    ModelParticleBounds bounds;
    u8 pad2BA0[0x320];
    Emitter emitter;
    u8 pad3668[0x8];
    ColorTrack colors[2];
    u8 pad37B0[0x290];
    Burst burst;
    u8 pad3B68[0x88];
    P8Task *updateTask;
    float heading;
    int finished;
} ParticleScene9607;

typedef struct {
    u8 pad00[0x4C0];
    ParticleModel model;
    u8 pad5F0[0xE40];
    u8 transform[0x30];
    float frontCopy[4];
    float facing[4];
    float front[4];
    float groundCopy[4];
    float ground[4];
    float origin[4];
    float offsetPoint[4];
    u8 pad14D0[0x10];
    float rear[4];
    u8 pad14F0[0x20];
    ModelParticleBounds bounds;
    u8 pad1530[0xA50];
    Emitter emitter;
    u8 pad2728[0x3A8];
    ColorTrack colors[2];
    u8 pad2C10[0x3B0];
    Burst burst;
    u8 pad30E8[0x88];
    void *object;
    P8Task *updateTask;
    float heading;
    int finished;
    int acknowledged;
} ParticleScene9649;

typedef struct {
    u8 pad00[0xBE0];
    u8 transform[0x30];
    float frontCopy[4];
    float facing[4];
    float front[4];
    float groundCopy[4];
    float ground[4];
    float origin[4];
    float offsetPoint[4];
    u8 padC80[0x10];
    float rear[4];
    u8 padCA0[0x20];
    ModelParticleBounds bounds;
    u8 padCE0[0xA50];
    Emitter emitter;
    u8 pad1ED8[0x3A8];
    ColorTrack colors[2];
    u8 pad23C0[0x3C0];
    Burst burst;
    u8 pad28A8[0x88];
    void *object;
    P8Task *updateTask;
    float heading;
    int finished;
    int acknowledged;
} ParticleScene9351;

static inline void RestoreParticleSource(ParticleScene9607 *scene)
{
    float *dst = scene->sourceCopy;
    /* DEBT(REG): Keep the source in v0 and the destination in v1 for the quadword copy. */
    register float *source __asm__("$2") = scene->source;
    MMI_COPY_LQ_A3(dst, source);
    MMI_COPY_SQ_A3(dst);
}

#endif
