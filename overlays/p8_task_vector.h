#ifndef FFX_P8_TASK_VECTOR_H
#define FFX_P8_TASK_VECTOR_H

#include "common.h"

/* Copy one aligned vector in the 09392 and 09397 effect tasks. */
static __inline__ void P8CopyTaskVector(void *dst, const void *src)
{
    u_long128 *dp = (u_long128 *)dst;
    /* DEBT(REG): Keep the source in v0 for the original lq addressing mode. */
    register const u_long128 *sp __asm__("$2") = (const u_long128 *)src;
    /* DEBT(REG): The original lq and sq share a3 across the copy. */
    register u_long128 t __asm__("$7");
    /* DEBT(ORDER): Materialize both addresses before the load. */
    __asm__ volatile("" : "+r"(dp), "+r"(sp) : : "memory");
    t = *sp;
    *dp = t;
    /* DEBT(ORDER): Complete the vector store before subsequent field updates. */
    __asm__ volatile("" : : : "memory");
}

#endif
