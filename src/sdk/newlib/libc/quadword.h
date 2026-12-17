#ifndef FFX_NEWLIB_QUADWORD_H
#define FFX_NEWLIB_QUADWORD_H

#include "common.h"

/* Scalar EE operations read the low 64 bits of a packed register. */
static __inline__ unsigned long quadwordLow(u_long128 value)
{
    unsigned long low;
    /* DEBT(FAKE): Bind both views to one GPR. EE GCC may copy or spill a cast from TI mode. */
    __asm__("" : "=r"(low) : "0"(value));
    return low;
}

#endif
