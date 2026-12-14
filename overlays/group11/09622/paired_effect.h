#ifndef FFX_09622_PAIRED_EFFECT_H
#define FFX_09622_PAIRED_EFFECT_H

#include "p6_pair.h"

typedef struct {
    u8 pad00[0x18];
    u32 state;
    float fade;
    int timer, count, side;
    P6PairActor *actor, *lead;
    u8 pad34[12];
    PairOrigin origin[2];
    P6Node30 scale[2];
    P6RotNode30 rotation[2];
    P6Obj150 root;
    s32 word2F0, mode;
    u8 pad2F8[8];
    P6Obj150 transform[2];
    u8 effect[2][0x100];
    PairEmitter emitter[2];
    PairOrigin shared;
    u8 buffer0[0x18B0];
    u8 buffer1[0x2430];
} PairedEffect;

typedef struct {
    void *task;
    PairedEffect *work;
} PairedEffectTask;

extern PairPalette D_01B004F0[];
void func_01B0B518(PairedEffectTask *);
void func_01B0B880(PairedEffect *, P6PairActor *, P6PairActor *, s32, P6Node30 *);

#endif
