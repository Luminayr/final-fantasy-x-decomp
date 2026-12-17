#ifndef FFX_OVERLAY_POINT_PROJECTION_H
#define FFX_OVERLAY_POINT_PROJECTION_H

#include "vu0.h"

/* Each projected point occupies four floats, including the homogeneous lane. */
static __inline__ float *nextProjectionPoint(float *point)
{
    /* DEBT(FAKE): The handwritten VU loop advances each vector with trapping addi. */
    MIPS_ADDI(point, 16);
    return point;
}

static __inline__ int remainingProjectionPoints(int count)
{
    /* DEBT(FAKE): Keep the matching signed overflow trap on the loop counter. */
    MIPS_ADDI(count, -1);
    return count;
}


/* Evaluate the xyz terms for vf31 against the matrix in vf1 through vf4. */
#define PROJECT_ACCUMULATE_XYZ() do {                       \
    VU0_OP("vmulax.xyzw ACC, $vf1, $vf31x");                \
    VU0_OP("vmadday.xyzw ACC, $vf2, $vf31y");               \
    VU0_OP("vmaddaz.xyzw ACC, $vf3, $vf31z");               \
} while (0)

/* The projected vector stores divided xyz and the reciprocal of w. */
#define PROJECT_DIVIDE() do {                               \
    VU0_OP("vwaitq");                                       \
    VU0_OP("vmulq.xyz $vf30, $vf30, Q");                    \
    VU0_OP("vmulq.w $vf30, $vf0, Q");                       \
} while (0)

/* Transform the same input by the secondary matrix in vf9 through vf12. */
#define PROJECT_SECONDARY(dst) do {                         \
    VU0_OP("vmulax.xyzw ACC, $vf9, $vf31x");                \
    VU0_OP("vmadday.xyzw ACC, $vf10, $vf31y");               \
    VU0_OP("vmaddaz.xyzw ACC, $vf11, $vf31z");               \
    VU0_OP("vmaddw.xyzw $vf29, $vf12, $vf31w");             \
    VU0_SQC2(29, 0, dst);                                   \
} while (0)

#endif
