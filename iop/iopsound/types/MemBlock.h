#ifndef IOP_TYPES_MEMBLOCK_H
#define IOP_TYPES_MEMBLOCK_H

/* Uses the fixed-width types from common.h; included where the type was defined. */

typedef struct {
    s32 addr;
    s32 size;
} MemBlock;

#endif
