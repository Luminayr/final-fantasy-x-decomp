#include "point_projection.h"
void func_01B03930(float *matrix, float *dst, int n) {
    /* DEBT(REG): retail compares the hardware zero register as its first operand. */
    register int zero __asm__("$0");
    __asm__ volatile("lqc2     $vf1, 0(%0)\n"
                     "lqc2     $vf2, 16(%0)\n"
                     "lqc2     $vf3, 32(%0)\n"
                     "lqc2     $vf4, 48(%0)"
                     :
                     : "r"(matrix)
                     : "memory");
    do {
        VU0_LQC2(31, 0, dst);
        PROJECT_ACCUMULATE_XYZ();
        VU0_OP("vmaddw.xyzw $vf30, $vf4, $vf31w");
        VU0_SQC2(30, 0, dst);
        /* DEBT(FAKE): MIPS_ADDI explicitly selects the instruction for n, -1. */
        MIPS_ADDI(n, -1);
        /* DEBT(FAKE): MIPS_ADDI explicitly selects the instruction for dst, 16. */
        MIPS_ADDI(dst, 16);
    } while (zero != n);
}
