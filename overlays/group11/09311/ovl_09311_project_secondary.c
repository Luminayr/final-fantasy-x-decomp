/* The transformation matrix is live in vf1 through vf4 on entry. */
void func_01B00BE0(float *src, float *dst, int n, float *secondary, float *matrix)
{
    __asm__ volatile(
        ".set noreorder\n\t"
        "lqc2        $vf9, 0(%4)\n\t"
        "lqc2        $vf10, 16(%4)\n\t"
        "lqc2        $vf11, 32(%4)\n\t"
        "lqc2        $vf12, 48(%4)\n"
        "1:\n\t"
        "lqc2        $vf31, 0(%0)\n\t"
        "vmulax.xyzw ACC, $vf1, $vf31x\n\t"
        "vmadday.xyzw ACC, $vf2, $vf31y\n\t"
        "vmaddaz.xyzw ACC, $vf3, $vf31z\n\t"
        "vmaddw.xyzw $vf30, $vf4, $vf31w\n\t"
        "vdiv        Q, $vf0w, $vf30w\n\t"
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
        "bne         $0, %2, 1b\n\t"
        "addi        %3, %3, 16\n\t"
        ".set reorder"
        : "+r"(src), "+r"(dst), "+r"(n), "+r"(secondary)
        : "r"(matrix)
        : "memory");
}
