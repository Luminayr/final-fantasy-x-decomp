/* tu_334 0x2d0af0-0x2d1d68: low; unk_2D0AF0 (config/tu_map.tsv) */
/* DEBT(NAME): module and names guessed: misc globals (see w10.h). */
#include "common.h"
#include "vu0.h"
#include "ffx/platform_cd.h"
#include "ffx/op_trail.h"
#include "ffx/op_packed_resource.h"
#include "ffx/model_draw_types.h"

typedef struct OpRenderScratch {
    u8 pad0[0x390];
    u8 *normals;
    u8 *vertices;
} OpRenderScratch;

void func_002D0AF0(Vec4 *output, const Vec4 *input, const Vec4 *axes)
{
    __asm__ volatile(
        "lui      $10, 0x7000\n\t"
        "move     $13, %0\n\t"
        "move     $12, %1\n\t"
        "move     $11, %2\n\t"
        "ori      $10, $10, 0x3f00\n\t"
        "lui      $2, 0xbf80\n\t"
        "qmtc2.ni $2, $vf19\n\t"
        "lqc2     $vf28, 0x0($12)\n\t"
        "lqc2     $vf29, 0x10($12)\n\t"
        "lqc2     $vf30, 0x20($12)\n\t"
        "lqc2     $vf31, 0x30($12)\n\t"
        "vmulx.xyz   $vf28, $vf28, $vf19x\n\t"
        "vmulx.xyz   $vf29, $vf29, $vf19x\n\t"
        "vmulx.xyz   $vf30, $vf30, $vf19x\n\t"
        "vmulx.xyz   $vf31, $vf31, $vf19x\n\t"
        "vmul.xyz    $vf18, $vf28, $vf28\n\t"
        "vaddy.x     $vf18, $vf18, $vf18y\n\t"
        "vaddz.x     $vf18, $vf18, $vf18z\n\t"
        "vsqrt       Q, $vf18x\n\t"
        "vwaitq\n\t"
        "vaddq.x     $vf18, $vf0, Q\n\t"
        "vdiv        Q, $vf0w, $vf18x\n\t"
        "vwaitq\n\t"
        "vmulq.xyz   $vf28, $vf28, Q\n\t"
        "vmul.xyz    $vf18, $vf29, $vf29\n\t"
        "vaddy.x     $vf18, $vf18, $vf18y\n\t"
        "vaddz.x     $vf18, $vf18, $vf18z\n\t"
        "vsqrt       Q, $vf18x\n\t"
        "vwaitq\n\t"
        "vaddq.x     $vf18, $vf0, Q\n\t"
        "vdiv        Q, $vf0w, $vf18x\n\t"
        "vwaitq\n\t"
        "vmulq.xyz   $vf29, $vf29, Q\n\t"
        "vmul.xyz    $vf18, $vf30, $vf30\n\t"
        "vaddy.x     $vf18, $vf18, $vf18y\n\t"
        "vaddz.x     $vf18, $vf18, $vf18z\n\t"
        "vsqrt       Q, $vf18x\n\t"
        "vwaitq\n\t"
        "vaddq.x     $vf18, $vf0, Q\n\t"
        "vdiv        Q, $vf0w, $vf18x\n\t"
        "vwaitq\n\t"
        "vmulq.xyz   $vf30, $vf30, Q\n\t"
        "vmul.xyz    $vf18, $vf31, $vf31\n\t"
        "vaddy.x     $vf18, $vf18, $vf18y\n\t"
        "vaddz.x     $vf18, $vf18, $vf18z\n\t"
        "vsqrt       Q, $vf18x\n\t"
        "vwaitq\n\t"
        "vaddq.x     $vf18, $vf0, Q\n\t"
        "vdiv        Q, $vf0w, $vf18x\n\t"
        "vwaitq\n\t"
        "vmulq.xyz   $vf31, $vf31, Q\n\t"
        "qmtc2.ni $0, $vf18\n\t"
        "vmulw.xyz   $vf28, $vf28, $vf28w\n\t"
        "vmulw.xyz   $vf29, $vf29, $vf29w\n\t"
        "vmulw.xyz   $vf30, $vf30, $vf30w\n\t"
        "vmulw.xyz   $vf31, $vf31, $vf31w\n\t"
        "vmove.w     $vf28, $vf18\n\t"
        "vmove.w     $vf29, $vf18\n\t"
        "vmove.w     $vf30, $vf18\n\t"
        "vmove.w     $vf31, $vf18\n\t"
        "qmfc2.ni $2, $vf28\n\t"
        "qmfc2.ni $3, $vf29\n\t"
        "qmfc2.ni %0, $vf30\n\t"
        "qmfc2.ni %1, $vf31\n\t"
        "pextlw   %2, $3, $2\n\t"
        "pextuw   $7, $3, $2\n\t"
        "pextlw   $8, %1, %0\n\t"
        "pextuw   $9, %1, %0\n\t"
        "pcpyld   $2, $8, %2\n\t"
        "pcpyud   $3, %2, $8\n\t"
        "pcpyld   %0, $9, $7\n\t"
        "pcpyud   %1, $7, $9\n\t"
        "qmtc2.ni $2, $vf28\n\t"
        "qmtc2.ni $3, $vf29\n\t"
        "qmtc2.ni %0, $vf30\n\t"
        "qmtc2.ni %1, $vf31\n\t"
        "lqc2     $vf24, 0x0($11)\n\t"
        "lqc2     $vf25, 0x10($11)\n\t"
        "lqc2     $vf26, 0x20($11)\n\t"
        "vmove.w     $vf24, $vf18\n\t"
        "vmove.w     $vf25, $vf18\n\t"
        "vmove.w     $vf26, $vf18\n\t"
        "vmul.xyz    $vf18, $vf24, $vf24\n\t"
        "vaddy.x     $vf18, $vf18, $vf18y\n\t"
        "vaddz.x     $vf18, $vf18, $vf18z\n\t"
        "vsqrt       Q, $vf18x\n\t"
        "vwaitq\n\t"
        "vaddq.x     $vf18, $vf0, Q\n\t"
        "vdiv        Q, $vf0w, $vf18x\n\t"
        "vwaitq\n\t"
        "vmulq.xyz   $vf24, $vf24, Q\n\t"
        "vmul.xyz    $vf18, $vf25, $vf25\n\t"
        "vaddy.x     $vf18, $vf18, $vf18y\n\t"
        "vaddz.x     $vf18, $vf18, $vf18z\n\t"
        "vsqrt       Q, $vf18x\n\t"
        "vwaitq\n\t"
        "vaddq.x     $vf18, $vf0, Q\n\t"
        "vdiv        Q, $vf0w, $vf18x\n\t"
        "vwaitq\n\t"
        "vmulq.xyz   $vf25, $vf25, Q\n\t"
        "vmul.xyz    $vf18, $vf26, $vf26\n\t"
        "vaddy.x     $vf18, $vf18, $vf18y\n\t"
        "vaddz.x     $vf18, $vf18, $vf18z\n\t"
        "vsqrt       Q, $vf18x\n\t"
        "vwaitq\n\t"
        "vaddq.x     $vf18, $vf0, Q\n\t"
        "vdiv        Q, $vf0w, $vf18x\n\t"
        "vwaitq\n\t"
        "vmulq.xyz   $vf26, $vf26, Q\n\t"
        "vmulax.xyzw ACC, $vf28, $vf24x\n\t"
        "vmadday.xyzw ACC, $vf29, $vf24y\n\t"
        "vmaddz.xyzw $vf20, $vf30, $vf24z\n\t"
        "vmulax.xyzw ACC, $vf28, $vf25x\n\t"
        "vmadday.xyzw ACC, $vf29, $vf25y\n\t"
        "vmaddz.xyzw $vf21, $vf30, $vf25z\n\t"
        "vmulax.xyzw ACC, $vf28, $vf26x\n\t"
        "vmadday.xyzw ACC, $vf29, $vf26y\n\t"
        "vmaddz.xyzw $vf22, $vf30, $vf26z\n\t"
        "sqc2     $vf20, 0x0($13)\n\t"
        "sqc2     $vf21, 0x10($13)\n\t"
        "sqc2     $vf22, 0x20($13)\n\t"
        "sqc2     $vf31, 0x30($13)"
        : "+r"(output), "+r"(input), "+r"(axes)
        :
        : "$2", "$3", "$7", "$8", "$9", "$10", "$11", "$12", "$13", "memory");
}

void func_002D0CE0(Vec4 *output, const Vec4 *input, const Vec4 *axes)
{
    __asm__ volatile(
        "move     $12, %0\n\t"
        "move     $11, %1\n\t"
        "move     $10, %2\n\t"
        "lui      $2, 0x3f80\n\t"
        "qmtc2.ni $2, $vf19\n\t"
        "lqc2     $vf28, 0x0($11)\n\t"
        "lqc2     $vf29, 0x10($11)\n\t"
        "lqc2     $vf30, 0x20($11)\n\t"
        "lqc2     $vf31, 0x30($11)\n\t"
        "vmulx.xyz   $vf28, $vf28, $vf19x\n\t"
        "vmulx.xyz   $vf29, $vf29, $vf19x\n\t"
        "vmulx.xyz   $vf30, $vf30, $vf19x\n\t"
        "vmulx.xyz   $vf31, $vf31, $vf19x\n\t"
        "vmul.xyz    $vf18, $vf28, $vf28\n\t"
        "vaddy.x     $vf18, $vf18, $vf18y\n\t"
        "vaddz.x     $vf18, $vf18, $vf18z\n\t"
        "vsqrt       Q, $vf18x\n\t"
        "vwaitq\n\t"
        "vaddq.x     $vf18, $vf0, Q\n\t"
        "vdiv        Q, $vf0w, $vf18x\n\t"
        "vwaitq\n\t"
        "vmulq.xyz   $vf28, $vf28, Q\n\t"
        "vmul.xyz    $vf18, $vf29, $vf29\n\t"
        "vaddy.x     $vf18, $vf18, $vf18y\n\t"
        "vaddz.x     $vf18, $vf18, $vf18z\n\t"
        "vsqrt       Q, $vf18x\n\t"
        "vwaitq\n\t"
        "vaddq.x     $vf18, $vf0, Q\n\t"
        "vdiv        Q, $vf0w, $vf18x\n\t"
        "vwaitq\n\t"
        "vmulq.xyz   $vf29, $vf29, Q\n\t"
        "vmul.xyz    $vf18, $vf30, $vf30\n\t"
        "vaddy.x     $vf18, $vf18, $vf18y\n\t"
        "vaddz.x     $vf18, $vf18, $vf18z\n\t"
        "vsqrt       Q, $vf18x\n\t"
        "vwaitq\n\t"
        "vaddq.x     $vf18, $vf0, Q\n\t"
        "vdiv        Q, $vf0w, $vf18x\n\t"
        "vwaitq\n\t"
        "vmulq.xyz   $vf30, $vf30, Q\n\t"
        "vmul.xyz    $vf18, $vf31, $vf31\n\t"
        "vaddy.x     $vf18, $vf18, $vf18y\n\t"
        "vaddz.x     $vf18, $vf18, $vf18z\n\t"
        "vsqrt       Q, $vf18x\n\t"
        "vwaitq\n\t"
        "vaddq.x     $vf18, $vf0, Q\n\t"
        "vdiv        Q, $vf0w, $vf18x\n\t"
        "vwaitq\n\t"
        "vmulq.xyz   $vf31, $vf31, Q\n\t"
        "qmtc2.ni $0, $vf18\n\t"
        "vmulw.xyz   $vf28, $vf28, $vf28w\n\t"
        "vmulw.xyz   $vf29, $vf29, $vf29w\n\t"
        "vmulw.xyz   $vf30, $vf30, $vf30w\n\t"
        "vmulw.xyz   $vf31, $vf31, $vf31w\n\t"
        "vmove.w     $vf28, $vf18\n\t"
        "vmove.w     $vf29, $vf18\n\t"
        "vmove.w     $vf30, $vf18\n\t"
        "vmove.w     $vf31, $vf18\n\t"
        "qmfc2.ni $2, $vf28\n\t"
        "qmfc2.ni $3, $vf29\n\t"
        "qmfc2.ni %0, $vf30\n\t"
        "qmfc2.ni %1, $vf31\n\t"
        "pextlw   %2, $3, $2\n\t"
        "pextuw   $7, $3, $2\n\t"
        "pextlw   $8, %1, %0\n\t"
        "pextuw   $9, %1, %0\n\t"
        "pcpyld   $2, $8, %2\n\t"
        "pcpyud   $3, %2, $8\n\t"
        "pcpyld   %0, $9, $7\n\t"
        "pcpyud   %1, $7, $9\n\t"
        "qmtc2.ni $2, $vf28\n\t"
        "qmtc2.ni $3, $vf29\n\t"
        "qmtc2.ni %0, $vf30\n\t"
        "qmtc2.ni %1, $vf31\n\t"
        "lqc2     $vf24, 0x0($10)\n\t"
        "lqc2     $vf25, 0x10($10)\n\t"
        "lqc2     $vf26, 0x20($10)\n\t"
        "vmul.xyz    $vf18, $vf24, $vf24\n\t"
        "vaddy.x     $vf18, $vf18, $vf18y\n\t"
        "vaddz.x     $vf18, $vf18, $vf18z\n\t"
        "vsqrt       Q, $vf18x\n\t"
        "vwaitq\n\t"
        "vaddq.x     $vf18, $vf0, Q\n\t"
        "vdiv        Q, $vf0w, $vf18x\n\t"
        "vwaitq\n\t"
        "vmulq.xyz   $vf24, $vf24, Q\n\t"
        "vmul.xyz    $vf18, $vf25, $vf25\n\t"
        "vaddy.x     $vf18, $vf18, $vf18y\n\t"
        "vaddz.x     $vf18, $vf18, $vf18z\n\t"
        "vsqrt       Q, $vf18x\n\t"
        "vwaitq\n\t"
        "vaddq.x     $vf18, $vf0, Q\n\t"
        "vdiv        Q, $vf0w, $vf18x\n\t"
        "vwaitq\n\t"
        "vmulq.xyz   $vf25, $vf25, Q\n\t"
        "vmul.xyz    $vf18, $vf26, $vf26\n\t"
        "vaddy.x     $vf18, $vf18, $vf18y\n\t"
        "vaddz.x     $vf18, $vf18, $vf18z\n\t"
        "vsqrt       Q, $vf18x\n\t"
        "vwaitq\n\t"
        "vaddq.x     $vf18, $vf0, Q\n\t"
        "vdiv        Q, $vf0w, $vf18x\n\t"
        "vwaitq\n\t"
        "vmulq.xyz   $vf26, $vf26, Q\n\t"
        "vmove.w     $vf24, $vf18\n\t"
        "vmove.w     $vf25, $vf18\n\t"
        "vmove.w     $vf26, $vf18\n\t"
        "vmulax.xyzw ACC, $vf28, $vf24x\n\t"
        "vmadday.xyzw ACC, $vf29, $vf24y\n\t"
        "vmaddz.xyzw $vf20, $vf30, $vf24z\n\t"
        "vmulax.xyzw ACC, $vf28, $vf25x\n\t"
        "vmadday.xyzw ACC, $vf29, $vf25y\n\t"
        "vmaddz.xyzw $vf21, $vf30, $vf25z\n\t"
        "vmulax.xyzw ACC, $vf28, $vf26x\n\t"
        "vmadday.xyzw ACC, $vf29, $vf26y\n\t"
        "vmaddz.xyzw $vf22, $vf30, $vf26z\n\t"
        "sqc2     $vf20, 0x0($12)\n\t"
        "sqc2     $vf21, 0x10($12)\n\t"
        "sqc2     $vf22, 0x20($12)\n\t"
        "sqc2     $vf31, 0x30($12)"
        : "+r"(output), "+r"(input), "+r"(axes)
        :
        : "$2", "$3", "$7", "$8", "$9", "$10", "$11", "$12", "memory");
}

void func_002D0EC8(s32 arg0, s32 arg1, int unused2, s32 arg3)
{
    func_002B7208(arg1, arg0);
    func_002D0AF0((Vec4 *)arg0, (Vec4 *)arg0, (Vec4 *)arg3);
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


void func_002D0F58(OmdH *a0, OpMdDrawReq *a1, OpRenderScratch *a2)
{
    u8 *w = a2->normals;
    u8 *w_c0 = w + 0xC0;

    func_002B7208(w + 0x80, w_c0, w + 0x100);
    func_002D0AF0((Vec4 *)(w + 0x40), a1->lightPositions, (Vec4 *)a1->localMatrix);
    func_002D0AF0((Vec4 *)w_c0, (Vec4 *)w_c0, (Vec4 *)a1->localMatrix);
    __asm__ volatile(
        ".set noreorder\n\t"
        "lui      $4, 0x7000\n\t"
        "ori      $4, $4, 0x3f00\n\t"
        "lw       $2, 0x24(%1)\n\t"
        "lqc2     $vf20, 0x0($2)\n\t"
        "lqc2     $vf21, 0x10($2)\n\t"
        "lqc2     $vf22, 0x20($2)\n\t"
        "lqc2     $vf23, 0x30($2)\n\t"
        "lqc2     $vf24, 0x40(%0)\n\t"
        "lqc2     $vf25, 0x50(%0)\n\t"
        "lqc2     $vf26, 0x60(%0)\n\t"
        "lqc2     $vf27, 0x70(%0)\n\t"
        "lqc2     $vf12, 0x80(%0)\n\t"
        "lqc2     $vf13, 0x90(%0)\n\t"
        "lqc2     $vf14, 0xa0(%0)\n\t"
        "lqc2     $vf15, 0xb0(%0)\n\t"
        "lqc2     $vf16, 0xc0(%0)\n\t"
        "lqc2     $vf17, 0xd0(%0)\n\t"
        "lqc2     $vf18, 0xe0(%0)\n\t"
        "lqc2     $vf19, 0xf0(%0)\n\t"
        "lbu      $2, 0x4c(%1)\n\t"
        "lbu      $3, 0x4c(%1)\n\t"
        "pextlw   $2, $3, $2\n\t"
        "lui      $3, 0x3c00\n\t"
        "qmtc2.ni $2, $vf11\n\t"
        "qmtc2.ni $3, $vf31\n\t"
        "vitof0.xyzw $vf11, $vf11\n\t"
        "vmulx.xyzw  $vf11, $vf11, $vf31x\n\t"
        "vsub.xyzw   $vf10, $vf10, $vf10\n\t"
        "lhu      $8, 0x14(%3)\n\t"
        "lw       $9, 0x3c(%1)\n\t"
        "lw       $10, 0x390(%2)\n"
        "1:\n\t"
        "beqz     $8, 2f\n\t"
        "lqc2     $vf30, 0x0($9)\n\t"
        "vsub.xyz    $vf30, $vf0, $vf30\n\t"
        "vmove.w     $vf30, $vf0\n\t"
        "vmulax.xyzw ACC, $vf24, $vf30x\n\t"
        "vmadday.xyzw ACC, $vf25, $vf30y\n\t"
        "vmaddaz.xyzw ACC, $vf26, $vf30z\n\t"
        "vmaddw.xyzw $vf29, $vf27, $vf30w\n\t"
        "vmax.xyzw   $vf29, $vf29, $vf10\n\t"
        "vmulax.xyzw ACC, $vf20, $vf29x\n\t"
        "vmadday.xyzw ACC, $vf21, $vf29y\n\t"
        "vmaddaz.xyzw ACC, $vf22, $vf29z\n\t"
        "vmaddw.xyzw $vf29, $vf23, $vf29w\n\t"
        "vmax.xyzw   $vf29, $vf29, $vf10\n\t"
        "vmulax.xyzw ACC, $vf16, $vf30x\n\t"
        "vmadday.xyzw ACC, $vf17, $vf30y\n\t"
        "vmaddaz.xyzw ACC, $vf18, $vf30z\n\t"
        "vmaddw.xyzw $vf28, $vf19, $vf30w\n\t"
        "vmax.xyzw   $vf28, $vf28, $vf10\n\t"
        "vmulax.xyzw ACC, $vf12, $vf28x\n\t"
        "vmadday.xyzw ACC, $vf13, $vf28y\n\t"
        "vmaddaz.xyzw ACC, $vf14, $vf28z\n\t"
        "vmaddw.xyzw $vf28, $vf15, $vf28w\n\t"
        "vmax.xyzw   $vf28, $vf28, $vf10\n\t"
        "vmuly.xyzw  $vf29, $vf29, $vf11y\n\t"
        "vmulx.xyzw  $vf28, $vf28, $vf11x\n\t"
        "vadd.xyzw   $vf29, $vf29, $vf28\n\t"
        "addi     $8, $8, -1\n\t"
        "addiu    $9, $9, 0x10\n\t"
        "sqc2     $vf29, 0x0($10)\n\t"
        "b        1b\n\t"
        "addiu    $10, $10, 0x10\n"
        "2:\n\t"
        ".set reorder"
        :
        : "r"(w), "r"(a1), "r"(a2), "r"(a0)
        : "$2", "$3", "$4", "$8", "$9", "$10", "memory");
}



extern u_long128 _func_002D10D8_env[] __asm__("D_00703FA0");

void func_002D10D8(OmdH *p0, OpMdDrawReq *p1, OpRenderScratch *p2)
{
    u_long128 unused[16];
    u8 *w = p2->normals;
    u8 *w_c0 = w + 0xC0;
    u8 *vna;

    func_002B7208(w + 0x80, w_c0, (u32 *)(w + 0x100));
    func_002D0AF0((Vec4 *)w_c0, (Vec4 *)w_c0, (Vec4 *)p1->localMatrix);
    {
        u_long128 *env = _func_002D10D8_env;
        __asm__ volatile(
            "lq       $2, 0x10(%0)\n\t"
            "sq       $2, 0x280(%1)"
            :
            : "r"(env), "r"(p2)
            : "$2", "memory");
        __asm__ volatile(
            "lq       $2, 0x40(%0)\n\t"
            "sq       $2, 0x290(%1)"
            :
            : "r"(env), "r"(p2)
            : "$2", "memory");
    }
    vna = (u8 *)((u32)p0->vna + (u32)p0) + 0x10;
    __asm__ volatile(
        ".set noreorder\n\t"
        "lbu      $2, 0x4c(%2)\n\t"
        "lbu      $3, 0x4d(%2)\n\t"
        "addiu    $4, $0, 0xff\n\t"
        "dsll32   $4, $4, 0\n\t"
        "or       $3, $3, $4\n\t"
        "pextlw   $2, $3, $2\n\t"
        "lui      $3, 0x3c00\n\t"
        "qmtc2.ni $2, $vf3\n\t"
        "qmtc2.ni $3, $vf31\n\t"
        "vitof0.xyzw $vf3, $vf3\n\t"
        "vmulx.xy    $vf3, $vf3, $vf31x\n\t"
        "vsub.xyzw   $vf2, $vf2, $vf2\n\t"
        "lw       $2, 0x20(%2)\n\t"
        "lqc2     $vf16, 0x0($2)\n\t"
        "lqc2     $vf17, 0x10($2)\n\t"
        "lqc2     $vf18, 0x20($2)\n\t"
        "lqc2     $vf19, 0x30($2)\n\t"
        "sqc2     $vf16, 0x240(%3)\n\t"
        "sqc2     $vf17, 0x250(%3)\n\t"
        "sqc2     $vf18, 0x260(%3)\n\t"
        "sqc2     $vf19, 0x270(%3)\n\t"
        "lw       $2, 0x24(%2)\n\t"
        "lqc2     $vf20, 0x0($2)\n\t"
        "lqc2     $vf21, 0x10($2)\n\t"
        "lqc2     $vf22, 0x20($2)\n\t"
        "lqc2     $vf23, 0x30($2)\n\t"
        "lw       $2, 0x28(%2)\n\t"
        "lqc2     $vf24, 0x0($2)\n\t"
        "lqc2     $vf25, 0x10($2)\n\t"
        "lqc2     $vf26, 0x20($2)\n\t"
        "lqc2     $vf27, 0x30($2)\n\t"
        "lw       $2, 0x2c(%2)\n\t"
        "lqc2     $vf28, 0x0($2)\n\t"
        "lqc2     $vf29, 0x10($2)\n\t"
        "lqc2     $vf30, 0x20($2)\n\t"
        "lqc2     $vf31, 0x30($2)\n\t"
        "lqc2     $vf4, 0x80(%4)\n\t"
        "lqc2     $vf5, 0x90(%4)\n\t"
        "lqc2     $vf6, 0xa0(%4)\n\t"
        "lqc2     $vf7, 0xb0(%4)\n\t"
        "lqc2     $vf8, 0xc0(%4)\n\t"
        "lqc2     $vf9, 0xd0(%4)\n\t"
        "lqc2     $vf10, 0xe0(%4)\n\t"
        "lqc2     $vf11, 0xf0(%4)\n\t"
        "vmul.xyz    $vf1, $vf28, $vf28\n\t"
        "vaddy.x     $vf1, $vf1, $vf1y\n\t"
        "vaddz.x     $vf1, $vf1, $vf1z\n\t"
        "vsqrt       Q, $vf1x\n\t"
        "vwaitq\n\t"
        "vaddq.x     $vf1, $vf0, Q\n\t"
        "vdiv        Q, $vf0w, $vf1x\n\t"
        "vwaitq\n\t"
        "vmulq.xyz   $vf12, $vf28, Q\n\t"
        "vmul.xyz    $vf1, $vf29, $vf29\n\t"
        "vaddy.x     $vf1, $vf1, $vf1y\n\t"
        "vaddz.x     $vf1, $vf1, $vf1z\n\t"
        "vsqrt       Q, $vf1x\n\t"
        "vwaitq\n\t"
        "vaddq.x     $vf1, $vf0, Q\n\t"
        "vdiv        Q, $vf0w, $vf1x\n\t"
        "vwaitq\n\t"
        "vmulq.xyz   $vf13, $vf29, Q\n\t"
        "vmul.xyz    $vf1, $vf30, $vf30\n\t"
        "vaddy.x     $vf1, $vf1, $vf1y\n\t"
        "vaddz.x     $vf1, $vf1, $vf1z\n\t"
        "vsqrt       Q, $vf1x\n\t"
        "vwaitq\n\t"
        "vaddq.x     $vf1, $vf0, Q\n\t"
        "vdiv        Q, $vf0w, $vf1x\n\t"
        "vwaitq\n\t"
        "vmulq.xyz   $vf14, $vf30, Q\n\t"
        "sqc2     $vf12, 0x200(%3)\n\t"
        "sqc2     $vf13, 0x210(%3)\n\t"
        "sqc2     $vf14, 0x220(%3)\n\t"
        "lhu      $11, 0x12(%1)\n\t"
        "lw       $12, 0x3c(%2)\n\t"
        "lw       $13, 0x390(%3)\n\t"
        "lw       $14, 0x38(%2)\n\t"
        "lw       $15, 0x394(%3)\n"
        "1:\n\t"
        "blez     $11, 4f\n\t"
        "nop\n\t"
        "addi     $11, $11, -1\n\t"
        "lqc2     $vf1, 0x0($14)\n\t"
        "vmulax.xyzw ACC, $vf28, $vf1x\n\t"
        "vmadday.xyzw ACC, $vf29, $vf1y\n\t"
        "vmaddaz.xyzw ACC, $vf30, $vf1z\n\t"
        "vmaddw.xyzw $vf1, $vf31, $vf1w\n\t"
        "vsub.xyz    $vf16, $vf24, $vf1\n\t"
        "vsub.xyz    $vf17, $vf25, $vf1\n\t"
        "vsub.xyz    $vf18, $vf26, $vf1\n\t"
        "vsub.xyz    $vf19, $vf27, $vf1\n\t"
        "vmul.xyz    $vf12, $vf16, $vf16\n\t"
        "vmul.xyz    $vf13, $vf17, $vf17\n\t"
        "vmul.xyz    $vf14, $vf18, $vf18\n\t"
        "vmul.xyz    $vf15, $vf19, $vf19\n\t"
        "vaddy.x     $vf12, $vf12, $vf12y\n\t"
        "vaddy.x     $vf13, $vf13, $vf13y\n\t"
        "vaddy.x     $vf14, $vf14, $vf14y\n\t"
        "vaddy.x     $vf15, $vf15, $vf15y\n\t"
        "vaddz.x     $vf12, $vf12, $vf12z\n\t"
        "vaddz.x     $vf13, $vf13, $vf13z\n\t"
        "vaddz.x     $vf14, $vf14, $vf14z\n\t"
        "vaddz.x     $vf15, $vf15, $vf15z\n\t"
        "vdiv        Q, $vf0w, $vf12x\n\t"
        "vmulw.xyz   $vf16, $vf16, $vf24w\n\t"
        "vwaitq\n\t"
        "vmulq.xyz   $vf16, $vf16, Q\n\t"
        "vdiv        Q, $vf0w, $vf13x\n\t"
        "vmulw.xyz   $vf17, $vf17, $vf25w\n\t"
        "vwaitq\n\t"
        "vmulq.xyz   $vf17, $vf17, Q\n\t"
        "vdiv        Q, $vf0w, $vf14x\n\t"
        "vmulw.xyz   $vf18, $vf18, $vf26w\n\t"
        "vwaitq\n\t"
        "vmulq.xyz   $vf18, $vf18, Q\n\t"
        "vdiv        Q, $vf0w, $vf15x\n\t"
        "vmulw.xyz   $vf19, $vf19, $vf27w\n\t"
        "vwaitq\n\t"
        "vmulq.xyz   $vf19, $vf19, Q\n\t"
        "vmove.w     $vf16, $vf2\n\t"
        "vmove.w     $vf17, $vf2\n\t"
        "vmove.w     $vf18, $vf2\n\t"
        "vmove.w     $vf19, $vf2\n\t"
        "qmfc2.ni $2, $vf16\n\t"
        "qmfc2.ni $3, $vf17\n\t"
        "qmfc2.ni $4, $vf18\n\t"
        "qmfc2.ni $5, $vf19\n\t"
        "pextlw   $6, $3, $2\n\t"
        "pextuw   $7, $3, $2\n\t"
        "pextlw   $8, $5, $4\n\t"
        "pextuw   $9, $5, $4\n\t"
        "pcpyld   $2, $8, $6\n\t"
        "pcpyud   $3, $6, $8\n\t"
        "pcpyld   $4, $9, $7\n\t"
        "pcpyud   $5, $7, $9\n\t"
        "qmtc2.ni $2, $vf16\n\t"
        "qmtc2.ni $3, $vf17\n\t"
        "qmtc2.ni $4, $vf18\n\t"
        "qmtc2.ni $5, $vf19\n\t"
        "lqc2     $vf1, 0x0($14)\n\t"
        "lqc2     $vf12, 0x240(%3)\n\t"
        "lqc2     $vf13, 0x250(%3)\n\t"
        "lqc2     $vf14, 0x260(%3)\n\t"
        "lqc2     $vf15, 0x270(%3)\n\t"
        "vmulax.xyzw ACC, $vf12, $vf1x\n\t"
        "vmadday.xyzw ACC, $vf13, $vf1y\n\t"
        "vmaddaz.xyzw ACC, $vf14, $vf1z\n\t"
        "vmaddw.xyzw $vf1, $vf15, $vf1w\n\t"
        "vdiv        Q, $vf0w, $vf1w\n\t"
        "lqc2     $vf12, 0x280(%3)\n\t"
        "vmulx.w     $vf14, $vf1, $vf12x\n\t"
        "vadd.w      $vf14, $vf14, $vf12\n\t"
        "vminiw.w    $vf14, $vf14, $vf12w\n\t"
        "vmaxy.w     $vf14, $vf14, $vf12y\n\t"
        "vsub.w      $vf14, $vf3, $vf14\n\t"
        "vmulx.w     $vf14, $vf14, $vf3x\n\t"
        "vsub.w      $vf14, $vf3, $vf14\n\t"
        "vftoi4.xyzw $vf14, $vf14\n\t"
        "sqc2     $vf14, 0x10($15)\n\t"
        "vwaitq\n\t"
        "vmulq.xyz   $vf1, $vf1, Q\n\t"
        "vmulq.w     $vf1, $vf0, Q\n\t"
        "sqc2     $vf1, 0x0($15)\n\t"
        "lqc2     $vf12, 0x200(%3)\n\t"
        "lqc2     $vf13, 0x210(%3)\n\t"
        "lqc2     $vf14, 0x220(%3)\n\t"
        "vmulax.xyzw ACC, $vf16, $vf12x\n\t"
        "vmadday.xyzw ACC, $vf17, $vf12y\n\t"
        "vmaddz.xyzw $vf12, $vf18, $vf12z\n\t"
        "vmulax.xyzw ACC, $vf16, $vf13x\n\t"
        "vmadday.xyzw ACC, $vf17, $vf13y\n\t"
        "vmaddz.xyzw $vf13, $vf18, $vf13z\n\t"
        "vmulax.xyzw ACC, $vf16, $vf14x\n\t"
        "vmadday.xyzw ACC, $vf17, $vf14y\n\t"
        "vmaddz.xyzw $vf14, $vf18, $vf14z\n\t"
        "lhu      $10, 0x0(%0)\n\t"
        "beqz     $10, 3f\n\t"
        "addiu    %0, %0, 2\n"
        "2:\n\t"
        "lhu      $2, 0x0(%0)\n\t"
        "dsll     $2, $2, 4\n\t"
        "add      $3, $2, $12\n\t"
        "lqc2     $vf1, 0x0($3)\n\t"
        "vmove.w     $vf1, $vf0\n\t"
        "vmulax.xyzw ACC, $vf12, $vf1x\n\t"
        "vmadday.xyzw ACC, $vf13, $vf1y\n\t"
        "vmaddaz.xyzw ACC, $vf14, $vf1z\n\t"
        "vmaddw.xyzw $vf1, $vf11, $vf1w\n\t"
        "vmax.xyzw   $vf1, $vf1, $vf2\n\t"
        "vmulax.xyzw ACC, $vf20, $vf1x\n\t"
        "vmadday.xyzw ACC, $vf21, $vf1y\n\t"
        "vmaddaz.xyzw ACC, $vf22, $vf1z\n\t"
        "vmaddw.xyzw $vf1, $vf23, $vf1w\n\t"
        "vmax.xyzw   $vf16, $vf1, $vf2\n\t"
        "lqc2     $vf1, 0x0($3)\n\t"
        "vsub.xyz    $vf1, $vf0, $vf1\n\t"
        "vmove.w     $vf1, $vf0\n\t"
        "vmulax.xyzw ACC, $vf8, $vf1x\n\t"
        "vmadday.xyzw ACC, $vf9, $vf1y\n\t"
        "vmaddaz.xyzw ACC, $vf10, $vf1z\n\t"
        "vmaddw.xyzw $vf1, $vf11, $vf1w\n\t"
        "vmax.xyzw   $vf1, $vf1, $vf2\n\t"
        "vmulax.xyzw ACC, $vf4, $vf1x\n\t"
        "vmadday.xyzw ACC, $vf5, $vf1y\n\t"
        "vmaddaz.xyzw ACC, $vf6, $vf1z\n\t"
        "vmaddw.xyzw $vf1, $vf7, $vf1w\n\t"
        "vmax.xyzw   $vf17, $vf1, $vf2\n\t"
        "vmuly.xyzw  $vf16, $vf16, $vf3y\n\t"
        "vmulx.xyzw  $vf17, $vf17, $vf3x\n\t"
        "vadd.xyzw   $vf1, $vf16, $vf17\n\t"
        "add      $2, $2, $13\n\t"
        "addi     $10, $10, -1\n\t"
        "sqc2     $vf1, 0x0($2)\n\t"
        "bgtz     $10, 2b\n\t"
        "addiu    %0, %0, 2\n"
        "3:\n\t"
        "addiu    $14, $14, 0x10\n\t"
        "addiu    $15, $15, 0x20\n\t"
        "b        1b\n\t"
        "nop\n"
        "4:\n\t"
        ".set reorder"
        : "+r"(vna)
        : "r"(p0), "r"(p1), "r"(p2), "r"(w)
        : "$2", "$3", "$4", "$5", "$6", "$7", "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "memory");
}



void func_002D14D8(OmdH *p0, OpMdDrawReq *p1, OpRenderScratch *p2)
{
    __asm__ volatile(
        "lw       $2, 0x20(%0)\n\t"
        "lqc2     $vf16, 0x0($2)\n\t"
        "lqc2     $vf17, 0x10($2)\n\t"
        "lqc2     $vf18, 0x20($2)\n\t"
        "lqc2     $vf19, 0x30($2)\n\t"
        "lw       $3, 0x24(%0)\n\t"
        "lqc2     $vf20, 0x0($3)\n\t"
        "lqc2     $vf21, 0x10($3)\n\t"
        "lqc2     $vf22, 0x20($3)\n\t"
        "lqc2     $vf23, 0x30($3)\n\t"
        "lw       $2, 0x28(%0)\n\t"
        "lqc2     $vf24, 0x0($2)\n\t"
        "lqc2     $vf25, 0x10($2)\n\t"
        "lqc2     $vf26, 0x20($2)\n\t"
        "lqc2     $vf27, 0x30($2)\n\t"
        "lw       $3, 0x2c(%0)\n\t"
        "lqc2     $vf28, 0x0($3)\n\t"
        "lqc2     $vf29, 0x10($3)\n\t"
        "lqc2     $vf30, 0x20($3)\n\t"
        "lqc2     $vf31, 0x30($3)"
        :
        : "r"(p1)
        : "$2", "$3", "memory");
    __asm__ volatile(
        ".set noreorder\n\t"
        "lw       $17, 0x390(%0)\n\t"
        "lw       $16, 0x38(%1)\n\t"
        "lw       $15, 0x3c(%1)\n\t"
        "lw       $14, 0x394(%0)\n\t"
        "vmul.xyz    $vf1, $vf28, $vf28\n\t"
        "vaddy.x     $vf1, $vf1, $vf1y\n\t"
        "vaddz.x     $vf1, $vf1, $vf1z\n\t"
        "vsqrt       Q, $vf1x\n\t"
        "vwaitq\n\t"
        "vaddq.x     $vf1, $vf0, Q\n\t"
        "vdiv        Q, $vf0w, $vf1x\n\t"
        "vsub.xyzw   $vf2, $vf0, $vf0\n\t"
        "vwaitq\n\t"
        "vmulq.xyz   $vf12, $vf28, Q\n\t"
        "vmul.xyz    $vf1, $vf29, $vf29\n\t"
        "vaddy.x     $vf1, $vf1, $vf1y\n\t"
        "vaddz.x     $vf1, $vf1, $vf1z\n\t"
        "vsqrt       Q, $vf1x\n\t"
        "vwaitq\n\t"
        "vaddq.x     $vf1, $vf0, Q\n\t"
        "vdiv        Q, $vf0w, $vf1x\n\t"
        "vsub.xyzw   $vf2, $vf0, $vf0\n\t"
        "vwaitq\n\t"
        "vmulq.xyz   $vf13, $vf29, Q\n\t"
        "vmul.xyz    $vf1, $vf30, $vf30\n\t"
        "vaddy.x     $vf1, $vf1, $vf1y\n\t"
        "vaddz.x     $vf1, $vf1, $vf1z\n\t"
        "vsqrt       Q, $vf1x\n\t"
        "vwaitq\n\t"
        "vaddq.x     $vf1, $vf0, Q\n\t"
        "vdiv        Q, $vf0w, $vf1x\n\t"
        "vsub.xyzw   $vf2, $vf0, $vf0\n\t"
        "vwaitq\n\t"
        "vmulq.xyz   $vf14, $vf30, Q\n\t"
        "lbu      $2, 0x4c(%1)\n\t"
        "lbu      $3, 0x4d(%1)\n\t"
        "pextlw   $2, $3, $2\n\t"
        "lui      $3, 0x3c00\n\t"
        "qmtc2.ni $2, $vf15\n\t"
        "qmtc2.ni $3, $vf1\n\t"
        "vitof0.xyzw $vf15, $vf15\n\t"
        "vmulx.xyzw  $vf15, $vf15, $vf1x\n\t"
        "lui      $11, 0xffff\n\t"
        "dsrl32   $11, $11, 0\n\t"
        "addiu    $10, $0, 1\n\t"
        "dsll32   $10, $10, 0\n\t"
        "lhu      $12, 0x12(%2)\n"
        "1:\n\t"
        "blez     $12, 2f\n\t"
        "nop\n\t"
        "addi     $12, $12, -1\n\t"
        "lh       %0, 0x4($16)\n\t"
        "lh       $7, 0x2($16)\n\t"
        "lh       $8, 0x0($16)\n\t"
        "and      %0, %0, $11\n\t"
        "or       %0, $10, %0\n\t"
        "and      $8, $8, $11\n\t"
        "dsll32   $7, $7, 0\n\t"
        "or       $7, $7, $8\n\t"
        "pcpyld   %0, %0, $7\n\t"
        "qmtc2.ni %0, $vf1\n\t"
        "vitof0.xyzw $vf1, $vf1\n\t"
        "vmulax.xyzw ACC, $vf28, $vf1x\n\t"
        "vmadday.xyzw ACC, $vf29, $vf1y\n\t"
        "vmaddaz.xyzw ACC, $vf30, $vf1z\n\t"
        "vmaddw.xyzw $vf2, $vf31, $vf1w\n\t"
        "vsub.xyz    $vf8, $vf24, $vf2\n\t"
        "vsub.xyz    $vf9, $vf25, $vf2\n\t"
        "vsub.xyz    $vf10, $vf26, $vf2\n\t"
        "vsub.xyz    $vf11, $vf27, $vf2\n\t"
        "vmul.xyz    $vf4, $vf8, $vf8\n\t"
        "vmul.xyz    $vf5, $vf9, $vf9\n\t"
        "vmul.xyz    $vf6, $vf10, $vf10\n\t"
        "vmul.xyz    $vf7, $vf11, $vf11\n\t"
        "vaddy.x     $vf4, $vf4, $vf4y\n\t"
        "vaddy.x     $vf5, $vf5, $vf5y\n\t"
        "vaddy.x     $vf6, $vf6, $vf6y\n\t"
        "vaddy.x     $vf7, $vf7, $vf7y\n\t"
        "vaddz.x     $vf4, $vf4, $vf4z\n\t"
        "vaddz.x     $vf5, $vf5, $vf5z\n\t"
        "vaddz.x     $vf6, $vf6, $vf6z\n\t"
        "vaddz.x     $vf7, $vf7, $vf7z\n\t"
        "vsub.xyzw   $vf3, $vf3, $vf3\n\t"
        "vdiv        Q, $vf0w, $vf4x\n\t"
        "vmulw.xyz   $vf8, $vf8, $vf24w\n\t"
        "vwaitq\n\t"
        "vmulq.xyz   $vf8, $vf8, Q\n\t"
        "vdiv        Q, $vf0w, $vf5x\n\t"
        "vmulw.xyz   $vf9, $vf9, $vf25w\n\t"
        "vwaitq\n\t"
        "vmulq.xyz   $vf9, $vf9, Q\n\t"
        "vdiv        Q, $vf0w, $vf6x\n\t"
        "vmulw.xyz   $vf10, $vf10, $vf26w\n\t"
        "vwaitq\n\t"
        "vmulq.xyz   $vf10, $vf10, Q\n\t"
        "vdiv        Q, $vf0w, $vf7x\n\t"
        "vmulw.xyz   $vf11, $vf11, $vf27w\n\t"
        "vwaitq\n\t"
        "vmulq.xyz   $vf11, $vf11, Q\n\t"
        "vmove.w     $vf8, $vf3\n\t"
        "vmove.w     $vf9, $vf3\n\t"
        "vmove.w     $vf10, $vf3\n\t"
        "vmove.w     $vf11, $vf3\n\t"
        "qmfc2.ni $2, $vf8\n\t"
        "qmfc2.ni $3, $vf9\n\t"
        "qmfc2.ni $4, $vf10\n\t"
        "qmfc2.ni $5, $vf11\n\t"
        "pextlw   %0, $3, $2\n\t"
        "pextuw   $7, $3, $2\n\t"
        "pextlw   $8, $5, $4\n\t"
        "pextuw   $9, $5, $4\n\t"
        "pcpyld   $2, $8, %0\n\t"
        "pcpyud   $3, %0, $8\n\t"
        "pcpyld   $4, $9, $7\n\t"
        "pcpyud   $5, $7, $9\n\t"
        "qmtc2.ni $2, $vf8\n\t"
        "qmtc2.ni $3, $vf9\n\t"
        "qmtc2.ni $4, $vf10\n\t"
        "qmtc2.ni $5, $vf11\n\t"
        "vmulax.xyzw ACC, $vf8, $vf12x\n\t"
        "vmadday.xyzw ACC, $vf9, $vf12y\n\t"
        "vmaddz.xyzw $vf4, $vf10, $vf12z\n\t"
        "vmulax.xyzw ACC, $vf8, $vf13x\n\t"
        "vmadday.xyzw ACC, $vf9, $vf13y\n\t"
        "vmaddz.xyzw $vf5, $vf10, $vf13z\n\t"
        "vmulax.xyzw ACC, $vf8, $vf14x\n\t"
        "vmadday.xyzw ACC, $vf9, $vf14y\n\t"
        "vmaddz.xyzw $vf6, $vf10, $vf14z\n\t"
        "vmulax.xyzw ACC, $vf16, $vf1x\n\t"
        "vmadday.xyzw ACC, $vf17, $vf1y\n\t"
        "vmaddaz.xyzw ACC, $vf18, $vf1z\n\t"
        "vmaddw.xyzw $vf2, $vf19, $vf1w\n\t"
        "vdiv        Q, $vf0w, $vf2w\n\t"
        "vwaitq\n\t"
        "vmulq.xyz   $vf2, $vf2, Q\n\t"
        "vmulq.w     $vf2, $vf0, Q\n\t"
        "sqc2     $vf2, 0x0($14)\n\t"
        "lh       %0, 0x4($15)\n\t"
        "lh       $7, 0x2($15)\n\t"
        "lh       $8, 0x0($15)\n\t"
        "and      %0, %0, $11\n\t"
        "or       %0, $10, %0\n\t"
        "and      $8, $8, $11\n\t"
        "dsll32   $7, $7, 0\n\t"
        "or       $7, $7, $8\n\t"
        "pcpyld   %0, %0, $7\n\t"
        "qmtc2.ni %0, $vf1\n\t"
        "vitof12.xyzw $vf1, $vf1\n\t"
        "vsub.xyzw   $vf3, $vf3, $vf3\n\t"
        "vmulax.xyzw ACC, $vf4, $vf1x\n\t"
        "vmadday.xyzw ACC, $vf5, $vf1y\n\t"
        "vmaddaz.xyzw ACC, $vf6, $vf1z\n\t"
        "vmaddw.xyzw $vf1, $vf11, $vf1w\n\t"
        "vmax.xyzw   $vf1, $vf1, $vf3\n\t"
        "vmulax.xyzw ACC, $vf20, $vf1x\n\t"
        "vmadday.xyzw ACC, $vf21, $vf1y\n\t"
        "vmaddaz.xyzw ACC, $vf22, $vf1z\n\t"
        "vmaddw.xyzw $vf1, $vf23, $vf1w\n\t"
        "vmax.xyzw   $vf1, $vf1, $vf3\n\t"
        "vmuly.xyzw  $vf1, $vf1, $vf15y\n\t"
        "vaddx.xyzw  $vf1, $vf1, $vf15x\n\t"
        "sqc2     $vf1, 0x0($17)\n\t"
        "addiu    $16, $16, 6\n\t"
        "addiu    $14, $14, 0x10\n\t"
        "addiu    $15, $15, 6\n\t"
        "b        1b\n\t"
        "addiu    $17, $17, 0x10\n"
        "2:\n\t"
        ".set reorder"
        : "+r"(p2)
        : "r"(p1), "r"(p0)
        : "$2", "$3", "$4", "$5", "$7", "$8", "$9", "$10", "$11", "$12", "$14", "$15", "$16", "$17", "memory");
}



void func_002D17F0(OmdH *p0, OpMdDrawReq *p1, OpRenderScratch *p2)
{
    __asm__ volatile(
        "lw       $2, 0x20(%0)\n\t"
        "lqc2     $vf16, 0x0($2)\n\t"
        "lqc2     $vf17, 0x10($2)\n\t"
        "lqc2     $vf18, 0x20($2)\n\t"
        "lqc2     $vf19, 0x30($2)\n\t"
        "lw       $3, 0x24(%0)\n\t"
        "lqc2     $vf20, 0x0($3)\n\t"
        "lqc2     $vf21, 0x10($3)\n\t"
        "lqc2     $vf22, 0x20($3)\n\t"
        "lqc2     $vf23, 0x30($3)\n\t"
        "lw       $2, 0x28(%0)\n\t"
        "lqc2     $vf24, 0x0($2)\n\t"
        "lqc2     $vf25, 0x10($2)\n\t"
        "lqc2     $vf26, 0x20($2)\n\t"
        "lqc2     $vf27, 0x30($2)\n\t"
        "lw       $3, 0x2c(%0)\n\t"
        "lqc2     $vf28, 0x0($3)\n\t"
        "lqc2     $vf29, 0x10($3)\n\t"
        "lqc2     $vf30, 0x20($3)\n\t"
        "lqc2     $vf31, 0x30($3)"
        :
        : "r"(p1)
        : "$2", "$3", "memory");
    __asm__ volatile(
        ".set noreorder\n\t"
        "lw       $17, 0x390(%0)\n\t"
        "lw       $16, 0x38(%1)\n\t"
        "lw       $15, 0x3c(%1)\n\t"
        "lw       $14, 0x394(%0)\n\t"
        "vmul.xyz    $vf1, $vf28, $vf28\n\t"
        "vaddy.x     $vf1, $vf1, $vf1y\n\t"
        "vaddz.x     $vf1, $vf1, $vf1z\n\t"
        "vsqrt       Q, $vf1x\n\t"
        "vwaitq\n\t"
        "vaddq.x     $vf1, $vf0, Q\n\t"
        "vdiv        Q, $vf0w, $vf1x\n\t"
        "vsub.xyzw   $vf2, $vf0, $vf0\n\t"
        "vwaitq\n\t"
        "vmulq.xyz   $vf12, $vf28, Q\n\t"
        "vmul.xyz    $vf1, $vf29, $vf29\n\t"
        "vaddy.x     $vf1, $vf1, $vf1y\n\t"
        "vaddz.x     $vf1, $vf1, $vf1z\n\t"
        "vsqrt       Q, $vf1x\n\t"
        "vwaitq\n\t"
        "vaddq.x     $vf1, $vf0, Q\n\t"
        "vdiv        Q, $vf0w, $vf1x\n\t"
        "vsub.xyzw   $vf2, $vf0, $vf0\n\t"
        "vwaitq\n\t"
        "vmulq.xyz   $vf13, $vf29, Q\n\t"
        "vmul.xyz    $vf1, $vf30, $vf30\n\t"
        "vaddy.x     $vf1, $vf1, $vf1y\n\t"
        "vaddz.x     $vf1, $vf1, $vf1z\n\t"
        "vsqrt       Q, $vf1x\n\t"
        "vwaitq\n\t"
        "vaddq.x     $vf1, $vf0, Q\n\t"
        "vdiv        Q, $vf0w, $vf1x\n\t"
        "vsub.xyzw   $vf2, $vf0, $vf0\n\t"
        "vwaitq\n\t"
        "vmulq.xyz   $vf14, $vf30, Q\n\t"
        "lbu      $2, 0x4c(%1)\n\t"
        "lbu      $3, 0x4d(%1)\n\t"
        "pextlw   $2, $3, $2\n\t"
        "lui      $3, 0x3c00\n\t"
        "qmtc2.ni $2, $vf15\n\t"
        "qmtc2.ni $3, $vf1\n\t"
        "vitof0.xyzw $vf15, $vf15\n\t"
        "vmulx.xyzw  $vf15, $vf15, $vf1x\n\t"
        "lui      $11, 0xffff\n\t"
        "dsrl32   $11, $11, 0\n\t"
        "addiu    $10, $0, 1\n\t"
        "dsll32   $10, $10, 0\n\t"
        "lhu      $12, 0x12(%2)\n"
        "1:\n\t"
        "blez     $12, 2f\n\t"
        "nop\n\t"
        "addi     $12, $12, -1\n\t"
        "lqc2     $vf1, 0x0($16)\n\t"
        "vmulax.xyzw ACC, $vf28, $vf1x\n\t"
        "vmadday.xyzw ACC, $vf29, $vf1y\n\t"
        "vmaddaz.xyzw ACC, $vf30, $vf1z\n\t"
        "vmaddw.xyzw $vf2, $vf31, $vf1w\n\t"
        "vsub.xyz    $vf8, $vf24, $vf2\n\t"
        "vsub.xyz    $vf9, $vf25, $vf2\n\t"
        "vsub.xyz    $vf10, $vf26, $vf2\n\t"
        "vsub.xyz    $vf11, $vf27, $vf2\n\t"
        "vmul.xyz    $vf4, $vf8, $vf8\n\t"
        "vmul.xyz    $vf5, $vf9, $vf9\n\t"
        "vmul.xyz    $vf6, $vf10, $vf10\n\t"
        "vmul.xyz    $vf7, $vf11, $vf11\n\t"
        "vaddy.x     $vf4, $vf4, $vf4y\n\t"
        "vaddy.x     $vf5, $vf5, $vf5y\n\t"
        "vaddy.x     $vf6, $vf6, $vf6y\n\t"
        "vaddy.x     $vf7, $vf7, $vf7y\n\t"
        "vaddz.x     $vf4, $vf4, $vf4z\n\t"
        "vaddz.x     $vf5, $vf5, $vf5z\n\t"
        "vaddz.x     $vf6, $vf6, $vf6z\n\t"
        "vaddz.x     $vf7, $vf7, $vf7z\n\t"
        "vsub.xyzw   $vf3, $vf3, $vf3\n\t"
        "vdiv        Q, $vf0w, $vf4x\n\t"
        "vmulw.xyz   $vf8, $vf8, $vf24w\n\t"
        "vwaitq\n\t"
        "vmulq.xyz   $vf8, $vf8, Q\n\t"
        "vdiv        Q, $vf0w, $vf5x\n\t"
        "vmulw.xyz   $vf9, $vf9, $vf25w\n\t"
        "vwaitq\n\t"
        "vmulq.xyz   $vf9, $vf9, Q\n\t"
        "vdiv        Q, $vf0w, $vf6x\n\t"
        "vmulw.xyz   $vf10, $vf10, $vf26w\n\t"
        "vwaitq\n\t"
        "vmulq.xyz   $vf10, $vf10, Q\n\t"
        "vdiv        Q, $vf0w, $vf7x\n\t"
        "vmulw.xyz   $vf11, $vf11, $vf27w\n\t"
        "vwaitq\n\t"
        "vmulq.xyz   $vf11, $vf11, Q\n\t"
        "vmove.w     $vf8, $vf3\n\t"
        "vmove.w     $vf9, $vf3\n\t"
        "vmove.w     $vf10, $vf3\n\t"
        "vmove.w     $vf11, $vf3\n\t"
        "qmfc2.ni $2, $vf8\n\t"
        "qmfc2.ni $3, $vf9\n\t"
        "qmfc2.ni $4, $vf10\n\t"
        "qmfc2.ni $5, $vf11\n\t"
        "pextlw   %0, $3, $2\n\t"
        "pextuw   $7, $3, $2\n\t"
        "pextlw   $8, $5, $4\n\t"
        "pextuw   $9, $5, $4\n\t"
        "pcpyld   $2, $8, %0\n\t"
        "pcpyud   $3, %0, $8\n\t"
        "pcpyld   $4, $9, $7\n\t"
        "pcpyud   $5, $7, $9\n\t"
        "qmtc2.ni $2, $vf8\n\t"
        "qmtc2.ni $3, $vf9\n\t"
        "qmtc2.ni $4, $vf10\n\t"
        "qmtc2.ni $5, $vf11\n\t"
        "vmulax.xyzw ACC, $vf8, $vf12x\n\t"
        "vmadday.xyzw ACC, $vf9, $vf12y\n\t"
        "vmaddz.xyzw $vf4, $vf10, $vf12z\n\t"
        "vmulax.xyzw ACC, $vf8, $vf13x\n\t"
        "vmadday.xyzw ACC, $vf9, $vf13y\n\t"
        "vmaddz.xyzw $vf5, $vf10, $vf13z\n\t"
        "vmulax.xyzw ACC, $vf8, $vf14x\n\t"
        "vmadday.xyzw ACC, $vf9, $vf14y\n\t"
        "vmaddz.xyzw $vf6, $vf10, $vf14z\n\t"
        "vmulax.xyzw ACC, $vf16, $vf1x\n\t"
        "vmadday.xyzw ACC, $vf17, $vf1y\n\t"
        "vmaddaz.xyzw ACC, $vf18, $vf1z\n\t"
        "vmaddw.xyzw $vf2, $vf19, $vf1w\n\t"
        "vdiv        Q, $vf0w, $vf2w\n\t"
        "vwaitq\n\t"
        "vmulq.xyz   $vf2, $vf2, Q\n\t"
        "vmulq.w     $vf2, $vf0, Q\n\t"
        "sqc2     $vf2, 0x0($14)\n\t"
        "lqc2     $vf1, 0x0($15)\n\t"
        "vmove.w     $vf1, $vf0\n\t"
        "vsub.xyzw   $vf3, $vf3, $vf3\n\t"
        "vmulax.xyzw ACC, $vf4, $vf1x\n\t"
        "vmadday.xyzw ACC, $vf5, $vf1y\n\t"
        "vmaddaz.xyzw ACC, $vf6, $vf1z\n\t"
        "vmaddw.xyzw $vf1, $vf11, $vf1w\n\t"
        "vmax.xyzw   $vf1, $vf1, $vf3\n\t"
        "vmulax.xyzw ACC, $vf20, $vf1x\n\t"
        "vmadday.xyzw ACC, $vf21, $vf1y\n\t"
        "vmaddaz.xyzw ACC, $vf22, $vf1z\n\t"
        "vmaddw.xyzw $vf1, $vf23, $vf1w\n\t"
        "vmax.xyzw   $vf1, $vf1, $vf3\n\t"
        "vmuly.xyzw  $vf1, $vf1, $vf15y\n\t"
        "vaddx.xyzw  $vf1, $vf1, $vf15x\n\t"
        "sqc2     $vf1, 0x0($17)\n\t"
        "addiu    $16, $16, 0x10\n\t"
        "addiu    $14, $14, 0x10\n\t"
        "addiu    $15, $15, 0x10\n\t"
        "b        1b\n\t"
        "addiu    $17, $17, 0x10\n"
        "2:\n\t"
        ".set reorder"
        : "+r"(p2)
        : "r"(p1), "r"(p0)
        : "$2", "$3", "$4", "$5", "$7", "$8", "$9", "$10", "$11", "$12", "$14", "$15", "$16", "$17", "memory");
}



void func_002DCEC8(void *a, void *b);
void op_unit_m_scale(void *m, float a);
void func_002B56D8(void *a, void *b, void *c);

/* DEBT(ORDER): empty asm statements that keep the original instruction order (ORD) and hide a register's value from
 * the optimizer (OPQ); they emit no code */
#define ORD(x) __asm__("" : : "r"(x))
#define OPQ(x) __asm__ volatile("" : "+r"(x))

/* DEBT(FAKE): This C reconstruction reproduces handwritten assembly for explicit nop padding. */
void func_002D1AB8(OmdH *p0, OpMdDrawReq *p1, u8 *p2, Vec4 *p3, int p4, u32 p5, u32 p6)
{
    /* DEBT(REG): the second half is one asm block in the original, working in fixed registers; every register it
     * names is pinned */
    register int zero __asm__("$0");
    u64 v0;
    u64 v1;
    register u32 a0 __asm__("$4");
    register u32 t0 __asm__("$8");
    register u32 t1 __asm__("$9");
    register u32 t2 __asm__("$10");
    register u32 t3 __asm__("$11");
    register u32 t4 __asm__("$12");
    register u32 t5 __asm__("$13");
    register u32 t6 __asm__("$14");
    register u32 t7 __asm__("$15");
    register u32 s0 __asm__("$16");
    register Vec4 *s1 __asm__("$17");

    {
        /* DEBT(REG)/DEBT(ORDER): the second argument is loaded first and the matrix pointer is formed last (in the
         * delay slot); the empty asm statements keep that order and the prologue order */
        void *a1;
        __asm__("");
        a1 = p1->localMatrix;
        s0 = (u32)&p3[4];
        func_002DCEC8(p3, a1);
    }
    func_002DCEC8(&p3[1], (Vec4 *)p1->localMatrix + 1);
    func_002DCEC8(&p3[2], (Vec4 *)p1->localMatrix + 2);
    op_unit_m_scale((void *)s0, (float)p4 * 0.000244140625f);
    func_002B56D8((void *)s0, p3, (void *)s0);
    __asm__(""); /* DEBT(ORDER): the copy below stays after the calls */
    /* DEBT(REG): the asm block of the original works on its own copy of these arguments */
    s1 = p3;
    s1[7].x = 1048576.0f;
    s1[7].y = 1048576.0f;
    s0 = 0x70003F00; OPQ(s0);
    /* DEBT(FAKE): keep the unused third argument in a register (it is an input of the original asm block) and
     * steer the allocation order of the fifth */
    __asm__ volatile("lqc2     $vf28, 0x0(%0)\n"
                     "lqc2     $vf29, 0x10(%0)\n"
                     "lqc2     $vf30, 0x20(%0)\n"
                     "lqc2     $vf31, 0x30(%0)\n"
                     "lqc2     $vf24, 0x40(%0)\n"
                     "lqc2     $vf25, 0x50(%0)\n"
                     "lqc2     $vf26, 0x60(%0)\n"
                     "lqc2     $vf27, 0x70(%0)"
                     :
                     : "r"(s1)
                     : "memory");
    {
        u32 c0, c1, c3;
        c0 = (s32)0x40400000; 
        c1 = (s32)0x3F000000;
        __asm__ volatile("pextlw %0, %1, %0" : "+r"(c0) : "r"(c1));
        __asm__ volatile("qmtc2.ni %0, $vf18" : : "r"(c0));
        __asm__ volatile("pextlw %0, %1, %2" : "=r"(c3) : "r"(p6), "r"(p5));
        __asm__ volatile("qmtc2.ni %0, $vf19" : : "r"(c3));
        __asm__ volatile("vitof0.xyzw $vf19, $vf19");
        __asm__ volatile("pcpyld %0, %1, %2" : "=r"(t6) : "r"(p6), "r"(p5));
        ORD(p2);
        c3 = 0x1000; 
        __asm__ volatile("pextlw %0, %0, %0" : "+r"(c3));
        __asm__ volatile("pextlw %0, %0, %0" : "+r"(c3));
        __asm__ volatile("pdivw %0, %1" : : "r"(c3), "r"(t6));
    }
    __asm__ volatile("pmflo %0" : "=r"(t7));
    t1 = (u32)p1->geometry.tables.points; OPQ(t1);
    t3 = (u32)p1->geometry.tables.normals; 
    t4 = (u32)p0->vna; OPQ(t4);
    if (t4 == 0) {
        goto L_002D1C9C;
    }
    __asm__ volatile("add %0, %1, %2" : "=r"(t4) : "r"(t4), "r"(p0));
    t4 += 0x10; OPQ(t4);
    t0 = (u16)p0->vc; 
L_002D1BE4:
    if ((s32)t0 <= 0) {
        goto L_002D1D38;
    }
    __asm__ volatile("addi     %0, %0, -0x1\n"
                     "lqc2     $vf1, 0x0(%3)\n"
                     "vmulax.xyzw ACC, $vf24, $vf1x\n"
                     "vmadday.xyzw ACC, $vf25, $vf1y\n"
                     "vmaddaz.xyzw ACC, $vf26, $vf1z\n"
                     "vmaddw.xyzw $vf1, $vf0, $vf1w\n"
                     "vftoi0.xyzw $vf1, $vf1\n"
                     "qmfc2.ni %1, $vf1\n"
                     "prot3w   %2, %1"
                     : "+r"(t0), "=r"(v0), "=r"(v1)
                     : "r"(t1)
                     : "memory");
    v0 = v0 << 32; OPQ(v0); /* dsll32 */
    v1 = v1 << 32; /* dsll32 */
    v0 = (s64)v0 >> 32; OPQ(v0); /* dsra32 */
    v1 = (s64)v1 >> 32; /* dsra32 */
    __asm__ volatile("pcpyld %0, %1, %2" : "=r"(v0) : "r"(v1), "r"(v0));
    __asm__ volatile("pdivw %0, %1" : : "r"(v0), "r"(t6));
    __asm__ volatile("pmfhi %0" : "=r"(t5));
    __asm__ volatile("pmultw %0, %1, %2" : "=r"(t5) : "r"(t5), "r"(t7));
    __asm__ volatile("pmflo %0" : "=r"(t5));
    __asm__ volatile("pexcw %0, %1" : "=r"(t5) : "r"(t5));
    t2 = *(u16 *)t4; 
    t4 += 0x2; /* delay slot */
    if (t2 == 0) {
        goto L_002D1C90;
    }
L_002D1C44:
    v0 = *(u16 *)t4; 
    v0 = v0 << 4; /* dsll */
    __asm__ volatile("add %0, %1, %2" : "=r"(v1) : "r"(v0), "r"(t3));
    __asm__ volatile("lqc2 $vf1, 0x0(%0)" : : "r"(v1) : "memory");
    __asm__ volatile("vmove.w $vf1, $vf0");
    __asm__ volatile("vmulax.xyzw ACC, $vf28, $vf1x");
    __asm__ volatile("vmadday.xyzw ACC, $vf29, $vf1y");
    __asm__ volatile("vmaddaz.xyzw ACC, $vf30, $vf1z");
    __asm__ volatile("vmaddw.xyzw $vf17, $vf0, $vf1w");
    __asm__ volatile("vaddx.xy $vf17, $vf17, $vf18x");
    __asm__ volatile("vmuly.xy $vf17, $vf17, $vf18y");
    __asm__ volatile("vftoi12.xyzw $vf17, $vf17");
    __asm__ volatile("qmfc2.ni %0, $vf17" : "=r"(a0));
    __asm__ volatile("paddw %0, %1, %2" : "=r"(a0) : "r"(a0), "r"(t5));
    __asm__ volatile("add %0, %1, %2" : "=r"(v0) : "r"(v0), "r"(s1));
    __asm__ volatile("addi %0, %0, -0x1" : "+r"(t2));
    __asm__ volatile("sq $4, 0x0(%0)" : : "r"(v0) : "memory");
    t4 += 0x2; /* delay slot */
    if ((s32)t2 > 0) {
        goto L_002D1C44;
    }
L_002D1C90:
    /* asm, so that the compiler does not duplicate it in front of the inner loop */
    __asm__ volatile("addiu %0, %0, 0x10" : "+r"(t1));
    goto L_002D1BE4;
L_002D1C9C:
    ORD(t4); /* DEBT(FAKE): keeps the load below out of the delay slot of the branch to here */
    t0 = (u16)p0->vc; 
L_002D1CA0:
    if ((s32)t0 <= 0) {
        goto L_002D1D38;
    }
    __asm__ volatile("addi     %0, %0, -0x1\n"
                     "lqc2     $vf1, 0x0(%3)\n"
                     "vmulax.xyzw ACC, $vf24, $vf1x\n"
                     "vmadday.xyzw ACC, $vf25, $vf1y\n"
                     "vmaddaz.xyzw ACC, $vf26, $vf1z\n"
                     "vmaddw.xyzw $vf1, $vf0, $vf1w\n"
                     "vftoi0.xyzw $vf1, $vf1\n"
                     "qmfc2.ni %1, $vf1\n"
                     "prot3w   %2, %1"
                     : "+r"(t0), "=r"(v0), "=r"(v1)
                     : "r"(t1)
                     : "memory");
    v0 = v0 << 32; OPQ(v0); /* dsll32 */
    v1 = v1 << 32; /* dsll32 */
    v0 = (s64)v0 >> 32; OPQ(v0); /* dsra32 */
    v1 = (s64)v1 >> 32; /* dsra32 */
    __asm__ volatile("pcpyld %0, %1, %2" : "=r"(v0) : "r"(v1), "r"(v0));
    __asm__ volatile("pdivw %0, %1" : : "r"(v0), "r"(t6));
    __asm__ volatile("pmfhi %0" : "=r"(t5));
    __asm__ volatile("pmultw %0, %1, %2" : "=r"(t5) : "r"(t5), "r"(t7));
    __asm__ volatile("pmflo %0" : "=r"(t5));
    __asm__ volatile("pexcw %0, %1" : "=r"(t5) : "r"(t5));
    __asm__ volatile("lqc2 $vf1, 0x0(%0)" : : "r"(t3) : "memory");
    __asm__ volatile("vmove.w $vf1, $vf0");
    __asm__ volatile("vmulax.xyzw ACC, $vf28, $vf1x");
    __asm__ volatile("vmadday.xyzw ACC, $vf29, $vf1y");
    __asm__ volatile("vmaddaz.xyzw ACC, $vf30, $vf1z");
    __asm__ volatile("vmaddw.xyzw $vf17, $vf0, $vf1w");
    __asm__ volatile("vaddx.xy $vf17, $vf17, $vf18x");
    __asm__ volatile("vmuly.xy $vf17, $vf17, $vf18y");
    __asm__ volatile("vftoi12.xyzw $vf17, $vf17");
    __asm__ volatile("qmfc2.ni %0, $vf17" : "=r"(a0));
    __asm__ volatile("paddw %0, %1, %2" : "=r"(a0) : "r"(a0), "r"(t5));
    __asm__ volatile("sq $4, 0x0(%0)" : : "r"(s1) : "memory");
    s1++; 
    t1 += 0x10; 
    t3 += 0x10; /* delay slot */
    /* DEBT(FAKE): the original has an unreachable nop after this loop's closing `b`; branching on $zero == 0 gives
     * the same `beq $0, $0` encoding and keeps the nop reachable for the compiler */
    if (zero == 0) {
        goto L_002D1CA0;
    }
    __asm__ volatile("nop");
L_002D1D38:
    ORD(t0); /* DEBT(FAKE): keeps the epilogue out of the loop branch delay slots */
}
#undef ORD
#undef OPQ

