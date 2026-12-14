#ifndef FFX_TRANSFORM_COPY_H
#define FFX_TRANSFORM_COPY_H

#include "p6_overlay.h"

/* Attach a transform to the scene and copy three matrices and scale. */
typedef struct {
    P6Obj150 *target;
    P6Node *parent;
    P6Obj150 *source;
} TransformCopy;

void func_01B03BA8(TransformCopy *args);

#endif
