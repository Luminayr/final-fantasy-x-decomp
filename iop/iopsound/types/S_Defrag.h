#ifndef IOP_TYPES_S_DEFRAG_H
#define IOP_TYPES_S_DEFRAG_H

/* Uses the fixed-width types from common.h; included where the type was defined. */

typedef struct {
    u32 src;
    u32 dst;
    s32 remain;
    s32 state;
} S_Defrag;

#endif
