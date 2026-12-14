#ifndef FFX_09475_TRIANGLE_SELECTION_H
#define FFX_09475_TRIANGLE_SELECTION_H
#include "textured_mesh_geometry.h"

typedef MeshVector Vec;
typedef Vec Matrix[4];

typedef struct {
    Matrix *matrix;
    Vec *vertices;
    const Triangle *triangle;
} Hit;

/* Retained by each attached actor, including its mesh transform and original vertices. */
typedef struct {
    Vec rotation, direction;
    Matrix *matrix;
    Vec *points[3];
} Selected;

extern MdcHdr *D_01B0A070;
s32 func_01B01A10(MdcHdr *model, Matrix transform, Vec *projected, float *low, float *high);
s32 func_01B01D80(Hit *out, float *reference, float *low, float *high, Vec *projected, float radius,
                  int trim_height, int filter_angles, int cull);
s32 func_01B02138(Hit *out, Matrix transform, float *reference);
#endif
