#ifndef IOP_TYPES_S_SPUBLOCK_H
#define IOP_TYPES_S_SPUBLOCK_H

/* Uses the fixed-width types from common.h; included where the type was defined. */

typedef struct {
    u32 addr;
    s32 size;
} S_SpuBlock; /* size 8 */

#endif
