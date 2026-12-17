#ifndef IOP_TYPES_SEPSLOT_H
#define IOP_TYPES_SEPSLOT_H

/* Uses the fixed-width types from common.h; included where the type was defined. */

typedef struct {
    s32 idx;
    s32 id;
    void *data;
    s32 size;
} SepSlot;

#endif
