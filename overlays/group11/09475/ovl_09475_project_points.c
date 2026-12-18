void func_01B019C0(float *matrix, float *src, float *dst, int n)
{
    __asm__ volatile(
        ".set noreorder\n\t"
        "lqc2        $vf1, 0(%3)\n\t"
        "lqc2        $vf2, 16(%3)\n\t"
        "lqc2        $vf3, 32(%3)\n\t"
        "lqc2        $vf4, 48(%3)\n"
        "1:\n\t"
        "lqc2        $vf31, 0(%0)\n\t"
        "vmulax.xyzw ACC, $vf1, $vf31x\n\t"
        "vmadday.xyzw ACC, $vf2, $vf31y\n\t"
        "vmaddaz.xyzw ACC, $vf3, $vf31z\n\t"
        "vmaddw.xyzw $vf30, $vf4, $vf31w\n\t"
        "vdiv        Q, $vf0w, $vf30w\n\t"
        "vwaitq\n\t"
        "vmulq.xyz   $vf30, $vf30, Q\n\t"
        "sqc2        $vf30, 0(%1)\n\t"
        "addi        %2, %2, -1\n\t"
        "addi        %0, %0, 16\n\t"
        "bne         $0, %2, 1b\n\t"
        "addi        %1, %1, 16\n\t"
        ".set reorder"
        : "+r"(src), "+r"(dst), "+r"(n)
        : "r"(matrix)
        : "memory");
}
