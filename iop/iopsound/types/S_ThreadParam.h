#ifndef IOP_TYPES_S_THREADPARAM_H
#define IOP_TYPES_S_THREADPARAM_H

/* Uses the fixed-width types from common.h; included where the type was defined. */

typedef struct {
    u32 attr;
    u32 option;
    void *entry;
    s32 stackSize;
    s32 initPriority;
} S_ThreadParam; /* size 20 */

#endif
