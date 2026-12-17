#ifndef FFX_P8_TASK_VECTOR_H
#define FFX_P8_TASK_VECTOR_H

#include "effect_vector_copy.h"

/* Copy one aligned vector in the 09392 and 09397 effect tasks. */
static __inline__ void P8CopyTaskVector(void *dst, const void *src)
{
    u_long128 *dp = (u_long128 *)dst;
    /* DEBT(REG): Keep the source in v0 for the original lq addressing mode. */
    register const u_long128 *sp __asm__("$2") = (const u_long128 *)src;
    /* DEBT(ORDER): Materialize both addresses before the load. */
    __asm__ volatile("" : "+r"(dp), "+r"(sp) : : "memory");
    copyEffectVector(dp, sp);
    /* DEBT(ORDER): Complete the vector store before subsequent field updates. */
    __asm__ volatile("" : : : "memory");
}

#endif
