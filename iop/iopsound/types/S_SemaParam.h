#ifndef IOP_TYPES_S_SEMAPARAM_H
#define IOP_TYPES_S_SEMAPARAM_H

/* Uses the fixed-width types from common.h; included where the type was defined. */

typedef struct {
    u32 attr;
    u32 option;
    s32 initCount;
    s32 maxCount;
} S_SemaParam; /* size 16 */

#endif
