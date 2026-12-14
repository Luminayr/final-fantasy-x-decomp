#ifndef FFX_09693_PAIRED_EFFECT_H
#define FFX_09693_PAIRED_EFFECT_H

#include "p6_pair.h"
#include "p6_fade_model.h"

/* This variant activates only the first emitter in the pair. */
typedef struct {
    u8 pad00[0x18];
    u32 state;
    float fade;
    int timer, count, side;
    P6PairActor *actor, *lead;
    u8 pad34[12];
    u8 origin[0x80];
    P6Node30 scale;
    u8 padF0[0x60];
    P6RotNode30 rotation;
    u8 attachment[0x40];
    P6Obj150 transform;
    u8 pad310[0x150];
    u8 effect[0x100];
    u8 pad560[0x100];
    PairEmitter emitter;
    u8 pad6C0[0x60];
    PairOrigin shared;
    u8 buffer[0x3CE0];
} SideEffect;

typedef struct {
    void *task;
    SideEffect *work;
} SideTask;

extern PairPalette D_01B004F0[];
void func_01B0B768(SideTask *);
void func_01B0BAA8(SideEffect *, P6PairActor *, P6PairActor *, s32, P6Node30 *, P6Obj150 *);
void func_01B0BF68(P6FadeModel *, P6PairActor *, P6Obj150 *, void *, s32);

#endif
