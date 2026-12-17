#ifndef IOP_TYPES_S_MUSICSLOT_H
#define IOP_TYPES_S_MUSICSLOT_H

/* Uses the fixed-width types from common.h; included where the type was defined. */

typedef struct {
    u8 pad00[0x1c];
    s32 f1c;
    u8 pad20[0x354];
    s32 f374;
    u8 pad378[0x18];
} S_MusicSlot; /* size 0x390 = 912 */

#endif
