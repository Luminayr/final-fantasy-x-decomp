#ifndef FFX_09439_SCENE_H
#define FFX_09439_SCENE_H

#include "p8_types.h"
#include "particle_emit_types.h"

typedef struct {
    u8 pad00[4];
    float start[3], end[3];
    u8 pad1C[8];
    int delay;
    u8 pad28[4];
    u16 flags;
    u8 pad2E[2];
} TargetTrack;

typedef struct {
    P8PObj objects[14];
    float origin[4];
    u8 pad10B0[0x10];
    ColorTrack color;
    TargetTrack targets[8];
    P8EffectTrack tracks[2];
    u8 attachment[0x40];
    u8 targetAttachments[8][0x40];
    float yaw;
    u8 pad15A4[4];
    int characterKey, ready;
} SceneWork;

extern SceneWork *D_01B081A0;
extern P8PppMgr D_01B080D8;
extern u8 *D_01B0811C;

void func_01B016E8(P8Task *);
void func_01B01780(P8Task *);

#endif
