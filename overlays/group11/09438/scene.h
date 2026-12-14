#ifndef FFX_09438_SCENE_H
#define FFX_09438_SCENE_H

#include "particle_emit_types.h"

typedef struct {
    u8 pad00[0x2C];
    void *w2C;
} OvlMgr;

typedef struct {
    u8 pad00[0x18];
    u8 b18;
} OvlTask;

typedef struct {
    u8 pad00[0x56];
    u8 done;
} MovementCommand;

typedef struct {
    u8 pad00[0x54];
    int word54;
    u8 pad58[8];
} SceneEffect;

typedef struct {
    u8 pad00[0xC0];
    float rotation[4], position[4], offset[4];
    u8 padF0[0x20];
    void *attachment;
    u8 pad114[0x1C];
} SceneObject;

typedef struct {
    SceneObject object;
    u8 pad130[0x980];
    float matrix[16]; /* The final four lanes hold the translated position. */
    float rot[4], pos[4], vel[4], acc[4];
    float origin[4], target[4], returnPoint[4];
    ColorTrack color;
    SceneEffect effect;
    u8 attachment[0x40];
    float yaw;
    int moveFrames, characterKey, flightFrames, ready;
} SceneWork;

extern SceneWork *D_01B09058;
extern OvlMgr D_01B08F90;
extern u8 *D_01B08FD4;

typedef void (*SceneCallback)(OvlTask *);
OvlTask *func_01B04D08(SceneCallback);
void func_01B04ED0(OvlTask *);
void func_01B04D88(OvlTask *);

#endif
