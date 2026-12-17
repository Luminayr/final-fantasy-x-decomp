#ifndef IOP_TYPES_STREAMCH_H
#define IOP_TYPES_STREAMCH_H

/* Uses the fixed-width types from common.h; included where the type was defined. */

typedef struct {
    u8 *f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1C;
    s32 f20;
    s32 f24;
    u32 f28;
    u8 pad2C[0x44 - 0x2C];
    s32 f44;
    u8 pad48[112 - 0x48];
} StreamCh;

#endif
