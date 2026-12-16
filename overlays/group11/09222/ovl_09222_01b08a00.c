#include "vu0.h"

float ovl_09222_01b08a00(register void *a0)
{
    float ret;
    register int v0 __asm__("$2"); /* DEBT(REG): pin to match ee-gcc register allocation */

    VU0_LQC2(31, 0, a0);
    VU0_OP("vmul.xz $vf31, $vf31, $vf31");
    VU0_OP("vaddz.x $vf31, $vf31, $vf31");
    VU0_OP("vsqrt Q, $vf31x");
    VU0_OP("vwaitq");
    VU0_OP("vaddq.x $vf31, $vf0, Q");
    VU0_QMFC2(v0, 31);
    __asm__ volatile("mtc1 %1, %0" : "=f"(ret) : "r"(v0));
    return ret;
}
