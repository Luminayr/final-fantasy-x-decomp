#ifndef IOP_TYPES_SEQ_H
#define IOP_TYPES_SEQ_H

/* Uses the fixed-width types from common.h; included where the type was defined. */

typedef struct Seq {
    u8 pad000[0x38C];
    u8 unk38C;
    u8 pad38D[2];
    u8 unk38F;
} Seq;

#endif
