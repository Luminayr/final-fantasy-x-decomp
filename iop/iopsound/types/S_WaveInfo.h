#ifndef IOP_TYPES_S_WAVEINFO_H
#define IOP_TYPES_S_WAVEINFO_H

/* Uses the fixed-width types from common.h; included where the type was defined. */

typedef struct {
    s32 f00;
    s32 f04;
    s32 f08;
    u8 *f0c;
    s32 f10;
    s32 f14;
} S_WaveInfo; /* size 24 */

#endif
