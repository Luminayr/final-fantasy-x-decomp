void func_01B03930(float *matrix, float *dst, int n)
{
    __asm__ volatile(
        ".set noreorder\n\t"
        "lqc2        $vf1, 0(%2)\n\t"
        "lqc2        $vf2, 16(%2)\n\t"
        "lqc2        $vf3, 32(%2)\n\t"
        "lqc2        $vf4, 48(%2)\n"
        "1:\n\t"
        "lqc2        $vf31, 0(%0)\n\t"
        "vmulax.xyzw ACC, $vf1, $vf31x\n\t"
        "vmadday.xyzw ACC, $vf2, $vf31y\n\t"
        "vmaddaz.xyzw ACC, $vf3, $vf31z\n\t"
        "vmaddw.xyzw $vf30, $vf4, $vf31w\n\t"
        "sqc2        $vf30, 0(%0)\n\t"
        "addi        %1, %1, -1\n\t"
        "bne         $0, %1, 1b\n\t"
        "addi        %0, %0, 16\n\t"
        ".set reorder"
        : "+r"(dst), "+r"(n)
        : "r"(matrix)
        : "memory");
}
