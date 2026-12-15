#ifndef FFX_PARTICLE_SLOT_H
#define FFX_PARTICLE_SLOT_H

#include "common.h"
#include "ffx/vec4.h"

/* Copies of the three aligned vectors in the effect definition. */
typedef struct ParticlePose {
    Vec4 position;
    s32 angles[4];
    float scale[4];
} __attribute__((aligned(16))) ParticlePose;

typedef struct ScriptWork ScriptWork;

typedef struct PppMngFull {
    s32 status;
    s32 duration;
    s32 currentTime;
    s32 previousTime;
    s32 step;
    s32 callbackCount;
    s32 count;                 /* runtime classes */
    u8 looping;
    u8 stopMode;
    u16 slotIndex;             /* ABM uses this as an active flag on its standalone slot */
    float bounds[3];
    struct T6_PrDef *p2C;
    ScriptWork *list;
    struct T6_PrOps **callbacks;
    struct T6_PrDef **definitions;
    struct T6_PrCls *classes;
    ParticlePose pose;
    u16 scale[4];              /* 4.12 fixed-point colour multipliers */
    u32 specular;
    u8 pad7C[4];
} Slot80;

typedef struct HeapCfg {
    u8 b0;
    u8 heapPages;
    u8 bufTier;
    u8 pad3;
    u16 count;
    u16 partCount;
    u16 resourceCount;
    u16 animationCount;
    u16 groupCount;
    u8 padE[2];
    struct PppPdt **parts;
    struct T6_LtRes *res;
    struct ShapeAnimation **tbl;
    struct T6_LtGrp *grp;
} HeapCfg;

#endif
