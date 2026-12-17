#ifndef IOP_TYPES_FADEPARAM_H
#define IOP_TYPES_FADEPARAM_H

/* Uses the fixed-width types from common.h; included where the type was defined. */

typedef struct {
    s32 val;
    s32 delta;
    s32 cnt;
} FadeParam;

#endif
