#ifndef FFX_THREE_PASS_MESH_STATE_H
#define FFX_THREE_PASS_MESH_STATE_H

#include "blur_track.h"
#include "p8_effects.h"
#include "particle_emit_types.h"
#include "particle_shake.h"

typedef float MeshPassVector[4] __attribute__((aligned(16)));

typedef struct {
    union {
        struct {
            MeshPassVector axis;
            MeshPassVector reflection;
            MeshPassVector overlay;
        } vectors;
        float values[12];
    } rotation;
    MeshPassVector uv[20][96];
    MeshPassVector modelRotation;
    MeshPassVector modelPosition;
} ThreePassMeshState;

typedef struct {
    P8PObj objects[7];
    P8Mtx transforms[4];       /* 0x850, translation in row 3 */
    P8Vec v950, v960, v970, v980;
    P8Vec v990, v9A0, v9B0, v9C0, v9D0, v9E0, v9F0;
    ThreePassMeshState mesh;   /* 0xA00 */
    ColorTrack flash;
    u8 pad82F0[0xA0];
    BlurTrack blur;
    u8 pad83AC[0x1C];
    ParticleShake shake;
    u8 pad83F8[0x38];
    P8Fade fades[2];
    u8 pad84B0[0x10];
    Burst burst;
    u8 pad85E8[0x18];
    P8Task *meshTask, *drawTask;
    float heading;
    u8 pad860C[8];
    int w8614, w8618, stage, remaining;
    int emissionFrames, w8628, finished;
} MeshEffect09206;

typedef struct {
    P8PObj objects[7];
    P8Mtx transforms[3];
    P8Vec v910, v920, v930, v940, v950, v960, v970, v980, v990;
    ThreePassMeshState mesh;    /* 0x9A0 */
    ColorTrack flash;
    u8 pad8290[0xA0];
    BlurTrack blur;
    u8 pad834C[0x1C];
    ParticleShake shake;
    u8 pad8398[0x38];
    P8Fade fades[2];
    u8 pad8450[0x30];
    Burst burst;
    u8 pad85A8[0x18];
    P8Task *meshTask, *drawTask;
    float heading;
    u8 pad85CC[8];
    int w85D4, w85D8, stage, remaining;
    int emissionFrames, w85E8, finished;
} MeshEffect09630;

#endif
