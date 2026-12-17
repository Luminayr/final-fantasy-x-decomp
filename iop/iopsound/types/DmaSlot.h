#ifndef IOP_TYPES_DMASLOT_H
#define IOP_TYPES_DMASLOT_H

/* Uses the fixed-width types from common.h; included where the type was defined. */

typedef struct {
    s32 spu_l;
    s32 spu_r;
    s32 size;
    s32 end_flag;
    void *cb;
} DmaSlot;

#endif
