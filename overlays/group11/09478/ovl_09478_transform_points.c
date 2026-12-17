#include "point_projection.h"
void func_01B03930(float *matrix, float *dst, int n) {
    /* DEBT(REG): retail compares the hardware zero register as its first operand. */
    register int zero __asm__("$0");
    VU0_LQC2(1, 0, matrix);
    VU0_LQC2(2, 16, matrix);
    VU0_LQC2(3, 32, matrix);
    VU0_LQC2(4, 48, matrix);
    do {
        __asm__ volatile("lqc2 $vf31, 0(%0)" : : "r"(dst) : "memory");
        PROJECT_ACCUMULATE_XYZ();
        VU0_OP("vmaddw.xyzw $vf30, $vf4, $vf31w");
        VU0_SQC2(30, 0, dst);
        n = remainingProjectionPoints(n);
        dst = nextProjectionPoint(dst);
    } while (zero != n);
}
