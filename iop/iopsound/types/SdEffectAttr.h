#ifndef IOP_TYPES_SDEFFECTATTR_H
#define IOP_TYPES_SDEFFECTATTR_H

/* Uses the fixed-width types from common.h; included where the type was defined. */

typedef struct {
    s32 core;
    s32 mode;
    s16 depth_L;
    s16 depth_R;
    s32 delay;
    s32 feedback;
} SdEffectAttr;

#endif
