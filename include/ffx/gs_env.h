#ifndef FFX_GS_ENV_H
#define FFX_GS_ENV_H

#include "ffx/types.h"

typedef union {
    GsAdPacket ad;
    u_long128 quad;
    s32 words[4];
} GsEnvEntry;

/* The two packets use the same GS context with different Z write masks. */
typedef struct {
    OpChain10 dma;
    Qword gif;
    GsEnvEntry frame;
    GsEnvEntry zbuf;
    GsEnvEntry xyoffset;
    GsEnvEntry scissor;
    GsEnvEntry test;
    GsEnvEntry tex1;
    GsEnvEntry texa;
    GsEnvEntry clamp;
    GsEnvEntry fogcol;
} GsEnvPacket;

/* Two sprite writers load TEX1 through a quadword pointer. */
#define GS_ENV_TEX1_QWORD (offsetof(GsEnvPacket, tex1) / sizeof(u_long128))

extern GsEnvPacket D_006A3510; /* Sphere Grid copy */
extern GsEnvPacket D_006F2CE0;
extern GsEnvPacket D_006F2D90;

#endif
