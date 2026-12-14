#ifndef FFX_MODEL_DRAW_TYPES_H
#define FFX_MODEL_DRAW_TYPES_H

#include "ffx/types.h"

/* Model draw parameters shared by particle callbacks and the OP renderer. */
typedef struct OpMdDrawReq {
    s32 flags;
    s32 x04;
    u16 drawId;
    u8 x0A;
    u8 pad0B;
    union {
        u32 word;
        struct { u16 lo, hi; } half;
    } x0C;
    union {
        u64 packed;
        struct { s32 u, v; } offset; /* 16.16 texture coordinates */
    } uv;
    union {
        u32 packed;
        u8 channel[4];
    } color;
    u32 x1C;
    void *matrix;
    Vec4 *lightColors;
    Vec4 *lightPositions;
    void *localMatrix;
    void *x30;
    u8 *packet;
    T6_LtPt *points;
    u32 x3C;
    u32 x40;
    void *x44;
    u32 x48;
    u8 baseLevel;
    u8 lightLevel;
    u8 pad4E[0x1A];
} OpMdDrawReq;

/* The script and character renderers reserve a whole number of quadwords. */
typedef struct OpMdDrawBlock {
    OpMdDrawReq request;
    u8 pad68[8];
} OpMdDrawBlock;

#endif
