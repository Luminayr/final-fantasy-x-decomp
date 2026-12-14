#ifndef FFX_SCENE_OBJECTS_H
#define FFX_SCENE_OBJECTS_H

#include "ffx/types.h"

typedef struct {
    int id;
    struct Chr *handle;
    int motion, motionResult, counter;
    s16 battleYaw, rotY;
    u8 pad18[16];
    float scale;
    u8 pad2C[4];
    float battlePos[4];
    union {
        float pos[4];
        u_long128 quad;
    } position;
    u8 pad50[0x40];
    u_long128 mat[4];
} SceneActor;

typedef struct {
    u8 pad00[0x80];
    void *used;
    u8 pad84[4];
    u16 age;
    u8 pad8A[0x26];
} SceneSprite;

typedef struct {
    u8 pad00[0x20];
    int active;
    u8 pad24[0x1C];
} SceneSlot64;

typedef struct {
    float pos[4], vel[3], acc[3];
    ShapeAnimation *animation;
    int flag2C;
    void *cb;
    float scale, scaleVel, scaleAcc;
    s16 unk40, pad42;
    u32 color;
    s16 timer, frame;
    u8 pad4C[4];
} SceneSlot80;

#endif
