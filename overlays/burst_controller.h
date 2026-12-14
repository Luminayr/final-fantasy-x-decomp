#ifndef FFX_BURST_CONTROLLER_H
#define FFX_BURST_CONTROLLER_H

#include "bounce_particle.h"

typedef struct BurstController BurstController;
struct BurstController {
    u8 pad00[0x14];
    s32 w14;
    u8 pad18[0x78];
    void (*onTick)(BurstController *);
    void (*onFinish)(void);
    u8 pad98[8];
    s32 actor, frame;
    s32 wA8;
    u8 padAC[4];
    u16 flags;
    u8 padB2[0xE];
};

#endif
