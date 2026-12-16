#include "point_projection.h"
void func_01B019C0(float *matrix, float *src, float *dst, int n) {
    /* DEBT(REG): retail compares the hardware zero register as its first operand. */
    register int zero __asm__("$0");
    VU0_LQC2(1, 0, matrix);
    VU0_LQC2(2, 16, matrix);
    VU0_LQC2(3, 32, matrix);
    VU0_LQC2(4, 48, matrix);
    do {
        __asm__ volatile("lqc2 $vf31, 0(%0)" : : "r"(src) : "memory");
        PROJECT_ACCUMULATE_XYZ();
        VU0_OP("vmaddw.xyzw $vf30, $vf4, $vf31w");
        __asm__ volatile("vdiv Q, $vf0w, $vf30w");
        __asm__ volatile("vwaitq");
        __asm__ volatile("vmulq.xyz $vf30, $vf30, Q");
        VU0_SQC2(30, 0, dst);
        n = remainingProjectionPoints(n);
        src = nextProjectionPoint(src);
        dst = nextProjectionPoint(dst);
    } while (zero != n);
}
