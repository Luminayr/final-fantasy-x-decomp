#ifndef VU0_H
#define VU0_H

#include "common.h"

/* Tier-1 hardware macros (docs/ASM_POLICY.md section 4): one macro is one VU0 macro-mode, MMI, COP0 or R5900 instruction.
 * They are `asm volatile`, so they keep their order relative to each other and (memory clobber) to C loads/stores.
 * VU0 register numbers are literals: VU0_LQC2(4, 0x10, p) is `lqc2 $vf4, 0x10(p)`. */

#define VU0_LQC2(vf, off, p) __asm__ volatile("lqc2 $vf" #vf ", " #off "(%0)" : : "r"(p) : "memory")
#define VU0_SQC2(vf, off, p) __asm__ volatile("sqc2 $vf" #vf ", " #off "(%0)" : : "r"(p) : "memory")
/* GPR <-> VU0 register: qmtc2 moves a GPR into the x field, qmfc2 reads the x field. */
#define VU0_QMTC2(vf, v) __asm__ volatile("qmtc2 %0, $vf" #vf : : "r"(v))
#define VU0_QMFC2(v, vf) __asm__ volatile("qmfc2 %0, $vf" #vf : "=r"(v))
#define VU0_QMTC2_NI(vf, v) __asm__ volatile("qmtc2.ni %0, $vf" #vf : : "r"(v))
#define VU0_QMFC2_NI(v, vf) __asm__ volatile("qmfc2.ni %0, $vf" #vf : "=r"(v))
/* VU0 control registers (vi0..vi31, Q = vi22, ...) */
#define VU0_CTC2(vi, v) __asm__ volatile("ctc2 %0, $vi" #vi : : "r"(v))
#define VU0_CFC2(v, vi) __asm__ volatile("cfc2 %0, $vi" #vi : "=r"(v))
/* Any vector arithmetic instruction (no GPR operand): VU0_OP("vmulax.xyzw ACC, $vf4, $vf8x") */
#define VU0_OP(s) __asm__ volatile(s)
/* MMI three-operand ALU on 128-bit values: MMI_OP3("pextlw", d, a, b) is `pextlw d, a, b` (u_long128 operands) */
#define MMI_OP3(name, d, a, b) __asm__("" name " %0, %1, %2" : "=r"(d) : "r"(a), "r"(b))
#define MMI_OP2(name, d, a) __asm__("" name " %0, %1" : "=r"(d) : "r"(a))
/* `sq $zero, off(p)`: 128-bit zero store (ee-gcc would emit por+sq for a TI zero) */
#define MMI_SQ_ZERO(off, p) __asm__ volatile("sq $0, " #off "(%0)" : : "r"(p) : "memory")
/* MMI with $zero as the first source: MMI_OP2Z("pextlb", d, b) is `pextlb d, $zero, b` (operands are plain GPR-sized values) */
#define MMI_OP2Z(name, d, b) __asm__ volatile("" name " %0, $0, %1" : "=r"(d) : "r"(b))
#define VU0_CTC2_NI(vi, v) __asm__ volatile("ctc2.ni %0, $vi" #vi : : "r"(v))
#define VU0_CTC2_NI_ZERO(vi) __asm__ volatile("ctc2.ni $0, $vi" #vi)
#define VU0_CFC2_NI(v, vi) __asm__ volatile("cfc2.ni %0, $vi" #vi : "=r"(v))
/* R5900 integer instruction the compiler never emits (addi, trapping): d = 0 + imm */
#define MIPS_ADDI0(d, imm) __asm__ volatile("addi %0, $0, " #imm : "=r"(d))
/* addi v, v, imm (trapping add, never emitted by the compiler) */
#define MIPS_ADDI(v, imm) __asm__ volatile("addi %0, %0, " #imm : "+r"(v))
/* addiu d, $0, imm (li) */
#define MIPS_ADDIU0(d, imm) __asm__ volatile("addiu %0, $0, " #imm : "=r"(d))
/* ori d, $0, imm with d also an input (keeps a preceding write to d alive) */
#define MIPS_ORI0(d, imm) __asm__ volatile("ori %0, $0, " #imm : "+r"(d))
/* FPU -> GPR raw bit move (mfc1): lets the float constant be moved to a GPR before the first VU0 macro, as in the original code */
#define MIPS_MFC1(v, f) __asm__ volatile("mfc1 %0, %1" : "=r"(v) : "f"(f))
/* same with $zero as the first source: MMI_OP3Z("pextlh", d, b) is `pextlh d, $0, b` */
#define MMI_OP3Z(name, d, b) __asm__("" name " %0, $0, %1" : "=r"(d) : "r"(b))
/* COP0 Status read (one instruction) */
#define COP0_MFC0_STATUS(v) __asm__ volatile("mfc0 %0, $12" : "=r"(v))
/* EE kernel call: EE_LI_V1(n) is `addiu $3, $0, n`, EE_SYSCALL(r, a) is `syscall 0` (arg stays in $4, result r pinned to $2) */
#define EE_LI_V1(n) __asm__ volatile("addiu $3, $0, " #n : : : "$3")
#define EE_SYSCALL(r, a) __asm__ volatile("syscall 0" : "=r"(r) : "r"(a) : "$3", "memory")
/* COP0 TagLo (c0_taglo = $28) read and the single `cache op, off(reg)` instruction */
#define COP0_MFC0_TAGLO(v) __asm__ volatile("mfc0 %0, $28" : "=r"(v))
#define CACHE_OP(op, off, p) __asm__ volatile("cache " #op ", " #off "(%0)" : : "r"(p) : "memory")

/* Capture the caller address before a C dispatcher makes any calls. */
#define MIPS_STORE_RA(p) __asm__ volatile("sw $31, 0(%0)" : : "r"(p) : "memory")
/* DEBT(ORDER): retain both addresses of the SDK quad-copy instruction pair.
 * Each macro emits one instruction; t0 carries the quad between them. */
#define MMI_COPY_LQ_T0(dst, src) __asm__ volatile("lq $8, 0(%1)" : : "r"(dst), "r"(src) : "$8", "memory")
#define MMI_COPY_SQ_T0(dst) __asm__ volatile("sq $8, 0(%0)" : : "r"(dst) : "memory")
#define MMI_COPY_LQ_A3(dst, src) __asm__ volatile("lq $7, 0(%1)" : : "r"(dst), "r"(src) : "$7", "memory")
#define MMI_COPY_SQ_A3(dst) __asm__ volatile("sq $7, 0(%0)" : : "r"(dst) : "memory")

/* DEBT(ORDER): prepare the other addresses of an inline VU operation together. */
#define VU0_LQC2_INPUTS(vf, p, p1, p2) __asm__ volatile("lqc2 $vf" #vf ", 0(%0)" : : "r"(p), "r"(p1), "r"(p2) : "memory")
/* MMI shift by immediate: MMI_OPI("psrlw", d, a, 7) is `psrlw d, a, 7` */
#define MMI_OPI(name, d, a, n) __asm__("" name " %0, %1, " #n : "=r"(d) : "r"(a))

/* DEBT(ORDER): quad copy through t0, one instruction per macro; the store keeps the source address live as in the original code */
#define MMI_LQ_T0(src) __asm__ volatile("lq $8, 0(%0)" : : "r"(src) : "$8", "memory")
#define MMI_COPY_SQ_T0_SRC(dst, src) __asm__ volatile("sq $8, 0(%0)" : : "r"(dst), "r"(src) : "memory")

/* DEBT(ORDER): lqc2 that also takes the scale factor of the following qmtc2 as an input, so its FPU->GPR move is
 * placed before the lqc2 as in the original code (which had both instructions in one asm statement). */
#define VU0_LQC2_WITH(vf, p, v) __asm__ volatile("lqc2 $vf" #vf ", 0(%0)" : : "r"(p), "r"(v) : "memory")

/* MMI_OP3 as a volatile statement (keeps its place among the surrounding statements) */
#define MMI_OP3V(name, d, a, b) __asm__ volatile("" name " %0, %1, %2" : "=r"(d) : "r"(a), "r"(b))
/* register move (`move d, s`); d never shares a register with s */
#define MIPS_MOVE(d, s) __asm__ volatile("move %0, %1" : "=&r"(d) : "r"(s))
/* DEBT(ORDER): same instruction with a second value kept as an input, so that both operands are loaded before the move */
#define MIPS_MOVE_IN(d, s, e) __asm__ volatile("move %0, %1" : "=&r"(d) : "r"(s), "r"(e))

/* lh d, off(p): one halfword load that keeps its own address register (not folded into a base+offset) */
#define MIPS_LH(d, off, p) __asm__ volatile("lh %0, " #off "(%1)" : "=r"(d) : "r"(p))
/* DEBT(ORDER): same load, with the other address of the inline VU operation prepared together */
#define MIPS_LH_INPUTS(d, off, p, p1) __asm__ volatile("lh %0, " #off "(%1)" : "=r"(d) : "r"(p), "r"(p1))

/* DEBT(ORDER): lqc2 that also names the other operand of the inline VU operation it starts, so both are prepared together */
#define VU0_LQC2_IN1(vf, p, p1) __asm__ volatile("lqc2 $vf" #vf ", 0(%0)" : : "r"(p), "r"(p1) : "memory")
#define VU0_SQC2_IN1(vf, p, p1) __asm__ volatile("sqc2 $vf" #vf ", 0(%0)" : : "r"(p), "r"(p1) : "memory")

/* GPR -> FPU raw bit move (mtc1) */
#define MIPS_MTC1(f, v) __asm__ volatile("mtc1 %1, %0" : "=f"(f) : "r"(v))

#endif /* VU0_H */
