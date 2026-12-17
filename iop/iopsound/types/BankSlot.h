#ifndef IOP_TYPES_BANKSLOT_H
#define IOP_TYPES_BANKSLOT_H

/* Uses the fixed-width types from common.h; included where the type was defined. */

typedef struct {
    s32 idx;
    s32 id;
    s32 lru;
    BankHdr *hdr;
    s32 active;
    s32 spu_addr;
} BankSlot;

#endif
