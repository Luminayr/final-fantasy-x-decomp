#include "vu0.h"

float ovl_09222_01b08a00(register void *a0)
{
    float ret;
    register int v0 __asm__("$2"); /* DEBT(REG): pin to match ee-gcc register allocation */

    __asm__ volatile("lqc2     $vf31, 0(%1)\n"
                     "vmul.xz  $vf31, $vf31, $vf31\n"
                     "vaddz.x  $vf31, $vf31, $vf31\n"
                     "vsqrt    Q, $vf31x\n"
                     "vwaitq\n"
                     "vaddq.x  $vf31, $vf0, Q\n"
                     "qmfc2    $2, $vf31\n"
                     "mtc1     $2, %0"
                     : "=f"(ret)
                     : "r"(a0)
                     : "$2", "memory");
    return ret;
}
