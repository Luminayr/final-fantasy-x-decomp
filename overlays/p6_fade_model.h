#ifndef FFX_P6_FADE_MODEL_H
#define FFX_P6_FADE_MODEL_H

#include "common.h"

/* Shared by the model setup and fade tasks in 09622 and 09693. */
typedef struct {
    u8 pad00[0x78];
    u8 red, green, blue, alpha;
    u8 pad7C[0x1C];
    s32 offset0, offset1;
} P6FadeDraw;

typedef struct {
    u8 pad00[0x18];
    u32 state;
    u8 pad1C[0x14];
    s32 speed0, timer, speed1;
    s32 accel0, accel1;
    void *target;
    u8 pad48[8];
    P6FadeDraw draw;
} P6FadeModel;

typedef struct {
    void *task;
    P6FadeModel *work;
} P6FadeTask;

typedef struct {
    void *target;
    float x, y, z;
    s32 frames;
} P6FadeScale;

#endif
