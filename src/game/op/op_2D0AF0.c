/* tu_334 0x2d0af0-0x2d1d68: low; unk_2D0AF0 (config/tu_map.tsv) */
/* DEBT(NAME): module and names guessed: misc globals (see w10.h). */
#include "common.h"
#include "ffx/r7.h"
#include "ffx/q7.h"
#include "ffx/w10.h"

void func_002D0AF0(u32 a0, u32 a1, u32 a2)
{
    __asm__ volatile(
        "lui        $10, (0x70003F00 >> 16)\n"
        "daddu      $13, $4, $0\n"
        "daddu      $12, $5, $0\n"
        "daddu      $11, $6, $0\n"
        "ori        $10, $10, (0x70003F00 & 0xFFFF)\n"
        "lui        $2, (0xBF800000 >> 16)\n"
        "qmtc2.ni   $2, $vf19\n"
        "lqc2       $vf28, 0x0($12)\n"
        "lqc2       $vf29, 0x10($12)\n"
        "lqc2       $vf30, 0x20($12)\n"
        "lqc2       $vf31, 0x30($12)\n"
        "vmulx.xyz  $vf28, $vf28, $vf19x\n"
        "vmulx.xyz  $vf29, $vf29, $vf19x\n"
        "vmulx.xyz  $vf30, $vf30, $vf19x\n"
        "vmulx.xyz  $vf31, $vf31, $vf19x\n"
        "vmul.xyz   $vf18, $vf28, $vf28\n"
        "vaddy.x    $vf18, $vf18, $vf18y\n"
        "vaddz.x    $vf18, $vf18, $vf18z\n"
        ".word      0x4A1203BD                    # vsqrt      Q, $vf18x # 00000000 <InstrIdType: R5900_COP2_SPECIAL2>\n"
        "vwaitq\n"
        "vaddq.x    $vf18, $vf0, Q\n"
        "vdiv       Q, $vf0w, $vf18x\n"
        "vwaitq\n"
        "vmulq.xyz  $vf28, $vf28, Q\n"
        "vmul.xyz   $vf18, $vf29, $vf29\n"
        "vaddy.x    $vf18, $vf18, $vf18y\n"
        "vaddz.x    $vf18, $vf18, $vf18z\n"
        ".word      0x4A1203BD                    # vsqrt      Q, $vf18x # 00000000 <InstrIdType: R5900_COP2_SPECIAL2>\n"
        "vwaitq\n"
        "vaddq.x    $vf18, $vf0, Q\n"
        "vdiv       Q, $vf0w, $vf18x\n"
        "vwaitq\n"
        "vmulq.xyz  $vf29, $vf29, Q\n"
        "vmul.xyz   $vf18, $vf30, $vf30\n"
        "vaddy.x    $vf18, $vf18, $vf18y\n"
        "vaddz.x    $vf18, $vf18, $vf18z\n"
        ".word      0x4A1203BD                    # vsqrt      Q, $vf18x # 00000000 <InstrIdType: R5900_COP2_SPECIAL2>\n"
        "vwaitq\n"
        "vaddq.x    $vf18, $vf0, Q\n"
        "vdiv       Q, $vf0w, $vf18x\n"
        "vwaitq\n"
        "vmulq.xyz  $vf30, $vf30, Q\n"
        "vmul.xyz   $vf18, $vf31, $vf31\n"
        "vaddy.x    $vf18, $vf18, $vf18y\n"
        "vaddz.x    $vf18, $vf18, $vf18z\n"
        ".word      0x4A1203BD                    # vsqrt      Q, $vf18x # 00000000 <InstrIdType: R5900_COP2_SPECIAL2>\n"
        "vwaitq\n"
        "vaddq.x    $vf18, $vf0, Q\n"
        "vdiv       Q, $vf0w, $vf18x\n"
        "vwaitq\n"
        "vmulq.xyz  $vf31, $vf31, Q\n"
        "qmtc2.ni   $0, $vf18\n"
        "vmulw.xyz  $vf28, $vf28, $vf28w\n"
        "vmulw.xyz  $vf29, $vf29, $vf29w\n"
        "vmulw.xyz  $vf30, $vf30, $vf30w\n"
        "vmulw.xyz  $vf31, $vf31, $vf31w\n"
        "vmove.w    $vf28, $vf18\n"
        "vmove.w    $vf29, $vf18\n"
        "vmove.w    $vf30, $vf18\n"
        "vmove.w    $vf31, $vf18\n"
        "qmfc2.ni   $2, $vf28\n"
        "qmfc2.ni   $3, $vf29\n"
        "qmfc2.ni   $4, $vf30\n"
        "qmfc2.ni   $5, $vf31\n"
        "pextlw     $6, $3, $2\n"
        "pextuw     $7, $3, $2\n"
        "pextlw     $8, $5, $4\n"
        "pextuw     $9, $5, $4\n"
        "pcpyld     $2, $8, $6\n"
        "pcpyud     $3, $6, $8\n"
        "pcpyld     $4, $9, $7\n"
        "pcpyud     $5, $7, $9\n"
        "qmtc2.ni   $2, $vf28\n"
        "qmtc2.ni   $3, $vf29\n"
        "qmtc2.ni   $4, $vf30\n"
        "qmtc2.ni   $5, $vf31\n"
        "lqc2       $vf24, 0x0($11)\n"
        "lqc2       $vf25, 0x10($11)\n"
        "lqc2       $vf26, 0x20($11)\n"
        "vmove.w    $vf24, $vf18\n"
        "vmove.w    $vf25, $vf18\n"
        "vmove.w    $vf26, $vf18\n"
        "vmul.xyz   $vf18, $vf24, $vf24\n"
        "vaddy.x    $vf18, $vf18, $vf18y\n"
        "vaddz.x    $vf18, $vf18, $vf18z\n"
        ".word      0x4A1203BD                    # vsqrt      Q, $vf18x # 00000000 <InstrIdType: R5900_COP2_SPECIAL2>\n"
        "vwaitq\n"
        "vaddq.x    $vf18, $vf0, Q\n"
        "vdiv       Q, $vf0w, $vf18x\n"
        "vwaitq\n"
        "vmulq.xyz  $vf24, $vf24, Q\n"
        "vmul.xyz   $vf18, $vf25, $vf25\n"
        "vaddy.x    $vf18, $vf18, $vf18y\n"
        "vaddz.x    $vf18, $vf18, $vf18z\n"
        ".word      0x4A1203BD                    # vsqrt      Q, $vf18x # 00000000 <InstrIdType: R5900_COP2_SPECIAL2>\n"
        "vwaitq\n"
        "vaddq.x    $vf18, $vf0, Q\n"
        "vdiv       Q, $vf0w, $vf18x\n"
        "vwaitq\n"
        "vmulq.xyz  $vf25, $vf25, Q\n"
        "vmul.xyz   $vf18, $vf26, $vf26\n"
        "vaddy.x    $vf18, $vf18, $vf18y\n"
        "vaddz.x    $vf18, $vf18, $vf18z\n"
        ".word      0x4A1203BD                    # vsqrt      Q, $vf18x # 00000000 <InstrIdType: R5900_COP2_SPECIAL2>\n"
        "vwaitq\n"
        "vaddq.x    $vf18, $vf0, Q\n"
        "vdiv       Q, $vf0w, $vf18x\n"
        "vwaitq\n"
        "vmulq.xyz  $vf26, $vf26, Q\n"
        "vmulax.xyzw ACC, $vf28, $vf24x\n"
        "vmadday.xyzw ACC, $vf29, $vf24y\n"
        "vmaddz.xyzw $vf20, $vf30, $vf24z\n"
        "vmulax.xyzw ACC, $vf28, $vf25x\n"
        "vmadday.xyzw ACC, $vf29, $vf25y\n"
        "vmaddz.xyzw $vf21, $vf30, $vf25z\n"
        "vmulax.xyzw ACC, $vf28, $vf26x\n"
        "vmadday.xyzw ACC, $vf29, $vf26y\n"
        "vmaddz.xyzw $vf22, $vf30, $vf26z\n"
        "sqc2       $vf20, 0x0($13)\n"
        "sqc2       $vf21, 0x10($13)\n"
        "sqc2       $vf22, 0x20($13)\n"
        "sqc2      $vf31, 0x30($13)\n"
        : "+r"(a0), "+r"(a1), "+r"(a2) :  : "$2", "$3", "$7", "$8", "$9", "$10", "$11", "$12", "$13");
}

void func_002D0CE0(u32 a0, u32 a1, u32 a2)
{
    __asm__ volatile(
        "daddu      $12, $4, $0\n"
        "daddu      $11, $5, $0\n"
        "daddu      $10, $6, $0\n"
        "lui        $2, (0x3F800000 >> 16)\n"
        "qmtc2.ni   $2, $vf19\n"
        "lqc2       $vf28, 0x0($11)\n"
        "lqc2       $vf29, 0x10($11)\n"
        "lqc2       $vf30, 0x20($11)\n"
        "lqc2       $vf31, 0x30($11)\n"
        "vmulx.xyz  $vf28, $vf28, $vf19x\n"
        "vmulx.xyz  $vf29, $vf29, $vf19x\n"
        "vmulx.xyz  $vf30, $vf30, $vf19x\n"
        "vmulx.xyz  $vf31, $vf31, $vf19x\n"
        "vmul.xyz   $vf18, $vf28, $vf28\n"
        "vaddy.x    $vf18, $vf18, $vf18y\n"
        "vaddz.x    $vf18, $vf18, $vf18z\n"
        ".word      0x4A1203BD                    # vsqrt      Q, $vf18x # 00000000 <InstrIdType: R5900_COP2_SPECIAL2>\n"
        "vwaitq\n"
        "vaddq.x    $vf18, $vf0, Q\n"
        "vdiv       Q, $vf0w, $vf18x\n"
        "vwaitq\n"
        "vmulq.xyz  $vf28, $vf28, Q\n"
        "vmul.xyz   $vf18, $vf29, $vf29\n"
        "vaddy.x    $vf18, $vf18, $vf18y\n"
        "vaddz.x    $vf18, $vf18, $vf18z\n"
        ".word      0x4A1203BD                    # vsqrt      Q, $vf18x # 00000000 <InstrIdType: R5900_COP2_SPECIAL2>\n"
        "vwaitq\n"
        "vaddq.x    $vf18, $vf0, Q\n"
        "vdiv       Q, $vf0w, $vf18x\n"
        "vwaitq\n"
        "vmulq.xyz  $vf29, $vf29, Q\n"
        "vmul.xyz   $vf18, $vf30, $vf30\n"
        "vaddy.x    $vf18, $vf18, $vf18y\n"
        "vaddz.x    $vf18, $vf18, $vf18z\n"
        ".word      0x4A1203BD                    # vsqrt      Q, $vf18x # 00000000 <InstrIdType: R5900_COP2_SPECIAL2>\n"
        "vwaitq\n"
        "vaddq.x    $vf18, $vf0, Q\n"
        "vdiv       Q, $vf0w, $vf18x\n"
        "vwaitq\n"
        "vmulq.xyz  $vf30, $vf30, Q\n"
        "vmul.xyz   $vf18, $vf31, $vf31\n"
        "vaddy.x    $vf18, $vf18, $vf18y\n"
        "vaddz.x    $vf18, $vf18, $vf18z\n"
        ".word      0x4A1203BD                    # vsqrt      Q, $vf18x # 00000000 <InstrIdType: R5900_COP2_SPECIAL2>\n"
        "vwaitq\n"
        "vaddq.x    $vf18, $vf0, Q\n"
        "vdiv       Q, $vf0w, $vf18x\n"
        "vwaitq\n"
        "vmulq.xyz  $vf31, $vf31, Q\n"
        "qmtc2.ni   $0, $vf18\n"
        "vmulw.xyz  $vf28, $vf28, $vf28w\n"
        "vmulw.xyz  $vf29, $vf29, $vf29w\n"
        "vmulw.xyz  $vf30, $vf30, $vf30w\n"
        "vmulw.xyz  $vf31, $vf31, $vf31w\n"
        "vmove.w    $vf28, $vf18\n"
        "vmove.w    $vf29, $vf18\n"
        "vmove.w    $vf30, $vf18\n"
        "vmove.w    $vf31, $vf18\n"
        "qmfc2.ni   $2, $vf28\n"
        "qmfc2.ni   $3, $vf29\n"
        "qmfc2.ni   $4, $vf30\n"
        "qmfc2.ni   $5, $vf31\n"
        "pextlw     $6, $3, $2\n"
        "pextuw     $7, $3, $2\n"
        "pextlw     $8, $5, $4\n"
        "pextuw     $9, $5, $4\n"
        "pcpyld     $2, $8, $6\n"
        "pcpyud     $3, $6, $8\n"
        "pcpyld     $4, $9, $7\n"
        "pcpyud     $5, $7, $9\n"
        "qmtc2.ni   $2, $vf28\n"
        "qmtc2.ni   $3, $vf29\n"
        "qmtc2.ni   $4, $vf30\n"
        "qmtc2.ni   $5, $vf31\n"
        "lqc2       $vf24, 0x0($10)\n"
        "lqc2       $vf25, 0x10($10)\n"
        "lqc2       $vf26, 0x20($10)\n"
        "vmul.xyz   $vf18, $vf24, $vf24\n"
        "vaddy.x    $vf18, $vf18, $vf18y\n"
        "vaddz.x    $vf18, $vf18, $vf18z\n"
        ".word      0x4A1203BD                    # vsqrt      Q, $vf18x # 00000000 <InstrIdType: R5900_COP2_SPECIAL2>\n"
        "vwaitq\n"
        "vaddq.x    $vf18, $vf0, Q\n"
        "vdiv       Q, $vf0w, $vf18x\n"
        "vwaitq\n"
        "vmulq.xyz  $vf24, $vf24, Q\n"
        "vmul.xyz   $vf18, $vf25, $vf25\n"
        "vaddy.x    $vf18, $vf18, $vf18y\n"
        "vaddz.x    $vf18, $vf18, $vf18z\n"
        ".word      0x4A1203BD                    # vsqrt      Q, $vf18x # 00000000 <InstrIdType: R5900_COP2_SPECIAL2>\n"
        "vwaitq\n"
        "vaddq.x    $vf18, $vf0, Q\n"
        "vdiv       Q, $vf0w, $vf18x\n"
        "vwaitq\n"
        "vmulq.xyz  $vf25, $vf25, Q\n"
        "vmul.xyz   $vf18, $vf26, $vf26\n"
        "vaddy.x    $vf18, $vf18, $vf18y\n"
        "vaddz.x    $vf18, $vf18, $vf18z\n"
        ".word      0x4A1203BD                    # vsqrt      Q, $vf18x # 00000000 <InstrIdType: R5900_COP2_SPECIAL2>\n"
        "vwaitq\n"
        "vaddq.x    $vf18, $vf0, Q\n"
        "vdiv       Q, $vf0w, $vf18x\n"
        "vwaitq\n"
        "vmulq.xyz  $vf26, $vf26, Q\n"
        "vmove.w    $vf24, $vf18\n"
        "vmove.w    $vf25, $vf18\n"
        "vmove.w    $vf26, $vf18\n"
        "vmulax.xyzw ACC, $vf28, $vf24x\n"
        "vmadday.xyzw ACC, $vf29, $vf24y\n"
        "vmaddz.xyzw $vf20, $vf30, $vf24z\n"
        "vmulax.xyzw ACC, $vf28, $vf25x\n"
        "vmadday.xyzw ACC, $vf29, $vf25y\n"
        "vmaddz.xyzw $vf21, $vf30, $vf25z\n"
        "vmulax.xyzw ACC, $vf28, $vf26x\n"
        "vmadday.xyzw ACC, $vf29, $vf26y\n"
        "vmaddz.xyzw $vf22, $vf30, $vf26z\n"
        "sqc2       $vf20, 0x0($12)\n"
        "sqc2       $vf21, 0x10($12)\n"
        "sqc2       $vf22, 0x20($12)\n"
        "sqc2      $vf31, 0x30($12)\n"
        : "+r"(a0), "+r"(a1), "+r"(a2) :  : "$2", "$3", "$7", "$8", "$9", "$10", "$11", "$12");
}

void func_002D0EC8(s32 arg0, s32 arg1, int unused2, s32 arg3)
{
    func_002B7208(arg1, arg0);
    func_002D0AF0(arg0, arg0, arg3);
}

void func_002D0F10(W10MultiplierCount *info, int unused, W10MultiplierTable *table)
{
    int remaining = info->count;
    Vec4 *value = table->values;

    if (remaining > 0) {
        do {
            value->w = 1.0f;
            remaining--;
            value->z = 1.0f;
            value->y = 1.0f;
            value->x = 1.0f;
            value++;
        } while (remaining != 0);
    }
}

void func_002D0F50(void) {
}

#include "vu0.h"

/* DEBT(ORDER): empty asm statement that keeps the original statement order */
#define ORD_0F58(x) __asm__ volatile("" : : "r"(x))

void func_002D0F58(u8 *a0, u8 *a1, u8 *a2)
{
    u8 *w = *(u8 **)(a2 + 0x390);
    u8 *w_c0 = w + 0xC0;

    func_002B7208(w + 0x80, w_c0, w + 0x100);
    func_002D0AF0((u32)(w + 0x40), *(u32 *)(a1 + 0x28), *(u32 *)(a1 + 0x2C));
    func_002D0AF0((u32)w_c0, (u32)w_c0, *(u32 *)(a1 + 0x2C));
    {
        /* DEBT(REG): the original is one asm block working in fixed scratch registers */
        register u32 scratch __asm__("$4");
        register u32 v0 __asm__("$2");
        register u32 v1 __asm__("$3");
        register u32 n __asm__("$8");
        register u8 *src __asm__("$9");
        register u8 *dst __asm__("$10");

        scratch = 0x70003F00;
        ORD_0F58(scratch);
        v0 = *(u32 *)(a1 + 0x24);
        VU0_LQC2(20, 0x0, v0);
        VU0_LQC2(21, 0x10, v0);
        VU0_LQC2(22, 0x20, v0);
        VU0_LQC2(23, 0x30, v0);
        VU0_LQC2(24, 0x40, w);
        VU0_LQC2(25, 0x50, w);
        VU0_LQC2(26, 0x60, w);
        VU0_LQC2(27, 0x70, w);
        VU0_LQC2(12, 0x80, w);
        VU0_LQC2(13, 0x90, w);
        VU0_LQC2(14, 0xA0, w);
        VU0_LQC2(15, 0xB0, w);
        VU0_LQC2(16, 0xC0, w);
        VU0_LQC2(17, 0xD0, w);
        VU0_LQC2(18, 0xE0, w);
        VU0_LQC2(19, 0xF0, w);
        v0 = *(volatile u8 *)(a1 + 0x4C);
        ORD_0F58(v0);
        v1 = *(volatile u8 *)(a1 + 0x4C);
        MMI_OP3("pextlw", v0, v1, v0);
        v1 = 0x3C000000;
        VU0_QMTC2_NI(11, v0);
        VU0_QMTC2_NI(31, v1);
        VU0_OP("vitof0.xyzw $vf11, $vf11");
        VU0_OP("vmulx.xyzw $vf11, $vf11, $vf31x");
        VU0_OP("vsub.xyzw $vf10, $vf10, $vf10");
        n = *(u16 *)(a0 + 0x14);
        ORD_0F58(n);
        src = *(u8 **)(a1 + 0x3C);
        ORD_0F58(src);
        dst = *(u8 **)(a2 + 0x390);
    loop:
        VU0_LQC2(30, 0x0, src);
        if (n != 0) {
            VU0_OP("vsub.xyz $vf30, $vf0, $vf30");
            VU0_OP("vmove.w $vf30, $vf0");
            VU0_OP("vmulax.xyzw ACC, $vf24, $vf30x");
            VU0_OP("vmadday.xyzw ACC, $vf25, $vf30y");
            VU0_OP("vmaddaz.xyzw ACC, $vf26, $vf30z");
            VU0_OP("vmaddw.xyzw $vf29, $vf27, $vf30w");
            VU0_OP("vmax.xyzw $vf29, $vf29, $vf10");
            VU0_OP("vmulax.xyzw ACC, $vf20, $vf29x");
            VU0_OP("vmadday.xyzw ACC, $vf21, $vf29y");
            VU0_OP("vmaddaz.xyzw ACC, $vf22, $vf29z");
            VU0_OP("vmaddw.xyzw $vf29, $vf23, $vf29w");
            VU0_OP("vmax.xyzw $vf29, $vf29, $vf10");
            VU0_OP("vmulax.xyzw ACC, $vf16, $vf30x");
            VU0_OP("vmadday.xyzw ACC, $vf17, $vf30y");
            VU0_OP("vmaddaz.xyzw ACC, $vf18, $vf30z");
            VU0_OP("vmaddw.xyzw $vf28, $vf19, $vf30w");
            VU0_OP("vmax.xyzw $vf28, $vf28, $vf10");
            VU0_OP("vmulax.xyzw ACC, $vf12, $vf28x");
            VU0_OP("vmadday.xyzw ACC, $vf13, $vf28y");
            VU0_OP("vmaddaz.xyzw ACC, $vf14, $vf28z");
            VU0_OP("vmaddw.xyzw $vf28, $vf15, $vf28w");
            VU0_OP("vmax.xyzw $vf28, $vf28, $vf10");
            VU0_OP("vmuly.xyzw $vf29, $vf29, $vf11y");
            VU0_OP("vmulx.xyzw $vf28, $vf28, $vf11x");
            VU0_OP("vadd.xyzw $vf29, $vf29, $vf28");
            MIPS_ADDI(n, -0x1);
            src += 0x10;
            VU0_SQC2(29, 0x0, dst);
            dst += 0x10;
            goto loop;
        }
        /* DEBT(FAKE): keeps the compiler from moving the epilogue's first load into the loop branch's delay slot
         * (the period assembler puts the lqc2 there, as in the original) */
        ORD_0F58(n);
    }
}
#undef ORD_0F58


INCLUDE_ASM("build/ee_asm/game/op/op_2D0AF0", func_002D10D8);

INCLUDE_ASM("build/ee_asm/game/op/op_2D0AF0", func_002D14D8);

INCLUDE_ASM("build/ee_asm/game/op/op_2D0AF0", func_002D17F0);

INCLUDE_ASM("build/ee_asm/game/op/op_2D0AF0", func_002D1AB8);
