#ifndef IOP_TYPES_S_WAVEHDR_H
#define IOP_TYPES_S_WAVEHDR_H

/* Uses the fixed-width types from common.h; included where the type was defined. */

typedef struct {
    s32 f00;
    s32 f04;
    s32 f08;
    s32 f0c;
    u32 f10;
} S_WaveHdr;

#endif
