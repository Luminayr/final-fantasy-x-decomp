/* Shared 09193-family VU0 3D distance helper (64 B, ~159 containers). */

#include "vu0.h"

float ovl_09193_4a28(void *a, void *b)
{
    float tmp[4];
    /* DEBT(FAKE): pin raw int result to a3 to match original qmfc2/mtc1 reg. */
    register int bits __asm__("a3");
    union { int i; float f; } u;

    __asm__ volatile("lqc2     $vf1, 0(%1)\n"
                     "lqc2     $vf2, 0(%2)\n"
                     "vsub.xyzw $vf1, $vf1, $vf2\n"
                     "sqc2     $vf1, 0(%3)\n"
                     "lqc2     $vf1, 0(%3)\n"
                     "vmul.xyz $vf1, $vf1, $vf1\n"
                     "vaddy.x  $vf1, $vf1, $vf1\n"
                     "vaddz.x  $vf1, $vf1, $vf1\n"
                     "vsqrt    Q, $vf1x\n"
                     "vwaitq\n"
                     "vaddq.x  $vf1, $vf0, Q\n"
                     "qmfc2    %0, $vf1"
                     : "=r"(bits)
                     : "r"(a), "r"(b), "r"(tmp)
                     : "memory");
    /* DEBT(CAST): union bit-cast int -> float for VU0 qmfc2 return value. */
    u.i = bits;
    return u.f;
}
