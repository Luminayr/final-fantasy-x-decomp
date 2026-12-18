/* The transformation matrix is live in vf1 through vf4 on entry. */
void func_01B01548(short *src, float *dst, int unused, int count)
{
    __asm__ volatile(
        ".set noreorder\n\t"
        "addiu       $10, $0, 1\n"
        "1:\n\t"
        "lh          $7, 0(%0)\n\t"
        "lh          $8, 2(%0)\n\t"
        "lh          $9, 4(%0)\n\t"
        "pextlw      $7, $9, $7\n\t"
        "pextlw      $9, $10, $8\n\t"
        "pextlw      $7, $9, $7\n\t"
        "qmtc2.ni    $7, $vf31\n\t"
        "vitof0.xyzw $vf31, $vf31\n\t"
        "vmulax.xyzw ACC, $vf1, $vf31x\n\t"
        "vmadday.xyzw ACC, $vf2, $vf31y\n\t"
        "vmaddaz.xyzw ACC, $vf3, $vf31z\n\t"
        "vmaddw.xyzw $vf30, $vf4, $vf31w\n\t"
        "vdiv        Q, $vf0w, $vf30w\n\t"
        "vwaitq\n\t"
        "vmulq.xyz   $vf30, $vf30, Q\n\t"
        "vmulq.w     $vf30, $vf0, Q\n\t"
        "sqc2        $vf30, 0(%1)\n\t"
        "addi        %2, %2, -1\n\t"
        "addi        %0, %0, 6\n\t"
        "bne         $0, %2, 1b\n\t"
        "addi        %1, %1, 16\n\t"
        ".set reorder"
        : "+r"(src), "+r"(dst), "+r"(count)
        :
        : "$7", "$8", "$9", "$10", "memory");
}
