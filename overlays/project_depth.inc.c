/* Each vertex supplies projected coordinates, secondary coordinates and a depth value.
 * The caller preloads the depth limits in DEPTH_LIMITS and the bias in vf21. */

void PROJECT_DEPTH(float *matrix, float *src, float *dst, int count,
                   float *secondary, float *secondaryMatrix, unsigned *depth)
{
    __asm__ volatile(
        "lqc2 $vf1, 0(%0)\n\t"
        "lqc2 $vf2, 16(%0)\n\t"
        "lqc2 $vf3, 32(%0)\n\t"
        "lqc2 $vf4, 48(%0)\n\t"
        "lqc2 $vf9, 0(%1)\n\t"
        "lqc2 $vf10, 16(%1)\n\t"
        "lqc2 $vf11, 32(%1)\n\t"
        "lqc2 $vf12, 48(%1)"
        :
        : "r"(matrix), "r"(secondaryMatrix)
        : "memory");
    __asm__ volatile(
        ".set noreorder\n"
        "1:\n\t"
        "lqc2        $vf31, 0(%0)\n\t"
        "vmulax.xyzw ACC, $vf1, $vf31x\n\t"
        "vmadday.xyzw ACC, $vf2, $vf31y\n\t"
        "vmaddaz.xyzw ACC, $vf3, $vf31z\n\t"
        "vmaddw.xyzw $vf30, $vf4, $vf31w\n\t"
        "vdiv        Q, $vf0w, $vf30w\n\t"
        "vmulx.w     $vf29, $vf30, " DEPTH_LIMITS "x\n\t"
        "vaddi.w     $vf29, $vf29, I\n\t"
        "vminii.w    $vf29, $vf29, I\n\t"
        "vmaxy.w     $vf29, $vf29, " DEPTH_LIMITS "y\n\t"
        "vaddw.x     $vf29, $vf21, $vf29w\n\t"
        "qmfc2.ni    $7, $vf29\n\t"
        "sw          $7, 0(%4)\n\t"
        "vmulax.xyzw ACC, $vf9, $vf31x\n\t"
        "vmadday.xyzw ACC, $vf10, $vf31y\n\t"
        "vmaddaz.xyzw ACC, $vf11, $vf31z\n\t"
        "vmaddw.xyzw $vf29, $vf12, $vf31w\n\t"
        "sqc2        $vf29, 0(%3)\n\t"
        "vwaitq\n\t"
        "vmulq.xyz   $vf30, $vf30, Q\n\t"
        "vmulq.w     $vf30, $vf0, Q\n\t"
        "sqc2        $vf30, 0(%1)\n\t"
        "addi        %2, %2, -1\n\t"
        "addi        %0, %0, 16\n\t"
        "addi        %1, %1, 16\n\t"
        "addi        %3, %3, 16\n\t"
        "bne         $0, %2, 1b\n\t"
        "addi        %4, %4, 4\n\t"
        ".set reorder"
        : "+r"(src), "+r"(dst), "+r"(count), "+r"(secondary), "+r"(depth)
        :
        : "$7", "memory");
}
