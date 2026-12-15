#include "point_projection.h"
void func_01B019C0(float *matrix, float *src, float *dst, int n) {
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
        __asm__ volatile("lqc2 $vf31, 0(%0)" : : "r"(src) : "memory");
        PROJECT_ACCUMULATE_XYZ();
        __asm__ volatile("vmaddw.xyzw $vf30, $vf4, $vf31w");
        __asm__ volatile("vdiv Q, $vf0w, $vf30w");
        __asm__ volatile("vwaitq");
        __asm__ volatile("vmulq.xyz $vf30, $vf30, Q");
        __asm__ volatile("sqc2 $vf30, 0(%0)" : : "r"(dst) : "memory");
        /* DEBT(FAKE): MIPS_ADDI explicitly selects the instruction for n, -1. */
        __asm__ volatile("addi %0, %0, -1" : "+r"(n));
        /* DEBT(FAKE): MIPS_ADDI explicitly selects the instruction for src, 16. */
        __asm__ volatile("addi %0, %0, 16" : "+r"(src));
        /* DEBT(FAKE): MIPS_ADDI explicitly selects the instruction for dst, 16. */
        __asm__ volatile("addi %0, %0, 16" : "+r"(dst));
    } while (zero != n);
}
