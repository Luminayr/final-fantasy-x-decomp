#ifndef IOP_TYPES_BANKHDR_H
#define IOP_TYPES_BANKHDR_H

/* Uses the fixed-width types from common.h; included where the type was defined. */

typedef struct {
    u32 unk00;
    s32 spu_size;
    u32 unk08;
    u32 unk0C;
    s32 spu_addr;
} BankHdr;

#endif
