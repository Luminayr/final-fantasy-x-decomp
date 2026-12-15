#include "point_projection.h"
/* The transformation matrix is live in vf1 through vf4 on entry. */
void func_01B02AF0(float *src, float *dst, int n) {
    /* DEBT(REG): retail compares the hardware zero register as its first operand. */
    register int zero __asm__("$0");
    do {
        __asm__ volatile("lqc2 $vf31, 0(%0)" : : "r"(src) : "memory");
        PROJECT_ACCUMULATE_XYZ();
        VU0_OP("vmaddw.xyzw $vf30, $vf4, $vf31w");
        VU0_OP("vdiv Q, $vf0w, $vf30w");
        PROJECT_DIVIDE();
        VU0_SQC2(30, 0, dst);
        /* DEBT(FAKE): MIPS_ADDI explicitly selects the instruction for n, -1. */
        MIPS_ADDI(n, -1);
        /* DEBT(FAKE): MIPS_ADDI explicitly selects the instruction for src, 16. */
        MIPS_ADDI(src, 16);
        /* DEBT(FAKE): MIPS_ADDI explicitly selects the instruction for dst, 16. */
        MIPS_ADDI(dst, 16);
    } while (zero != n);
}
