/* tu_334 0x2d0af0-0x2d1d68: low; unk_2D0AF0 (config/tu_map.tsv) */
/* DEBT(NAME): module and names guessed: misc globals (see w10.h). */
#include "common.h"
#include "vu0.h"
#include "ffx/r7.h"
#include "ffx/q7.h"
#include "ffx/w10.h"

#define OP_VECTOR_RECIPROCAL_LENGTH(in, tmp) ({ \
    VU0_OP("vmul.xyz $vf" #tmp ", $vf" #in ", $vf" #in); \
    VU0_OP("vaddy.x $vf" #tmp ", $vf" #tmp ", $vf" #tmp "y"); \
    VU0_OP("vaddz.x $vf" #tmp ", $vf" #tmp ", $vf" #tmp "z"); \
    VU0_OP("vsqrt Q, $vf" #tmp "x"); \
    VU0_OP("vwaitq"); \
    VU0_OP("vaddq.x $vf" #tmp ", $vf0, Q"); \
    VU0_OP("vdiv Q, $vf0w, $vf" #tmp "x"); \
})

#define OP_SCALE_DIRECTION(out, in) ({ \
    VU0_OP("vwaitq"); \
    VU0_OP("vmulq.xyz $vf" #out ", $vf" #in ", Q"); \
})

#define OP_NORMALIZE_DIRECTION(v) do { \
    OP_VECTOR_RECIPROCAL_LENGTH(v, 18); \
    OP_SCALE_DIRECTION(v, v); \
} while (0)

#define OP_TRANSFORM_DIRECTION(out, in) do { \
    VU0_OP("vmulax.xyzw ACC, $vf28, $vf" #in "x"); \
    VU0_OP("vmadday.xyzw ACC, $vf29, $vf" #in "y"); \
    VU0_OP("vmaddz.xyzw $vf" #out ", $vf30, $vf" #in "z"); \
} while (0)

static inline void opTransposeDirections(void)
{
    u_long128 x;
    register u_long128 y __asm__("$3"); /* DEBT(REG): y in $3 holds an input quadword for the packed transpose. */
    u_long128 z;
    register u_long128 w __asm__("$5"); /* DEBT(REG): w in $5 holds an input quadword for the packed transpose. */
    register u_long128 lowXY __asm__("$6"); /* DEBT(REG): lowXY in $6 holds the interleaved pair of input rows used to assemble the transposed columns. */
    register u_long128 highXY __asm__("$7"); /* DEBT(REG): highXY in $7 holds the interleaved pair of input rows used to assemble the transposed columns. */
    register u_long128 lowZW __asm__("$8"); /* DEBT(REG): lowZW in $8 holds the interleaved pair of input rows used to assemble the transposed columns. */
    register u_long128 highZW __asm__("$9"); /* DEBT(REG): highZW in $9 holds the interleaved pair of input rows used to assemble the transposed columns. */

    __asm__ volatile("qmfc2.ni %0, $vf28\n"
                     "qmfc2.ni %1, $vf29\n"
                     "qmfc2.ni %2, $vf30\n"
                     "qmfc2.ni %3, $vf31\n"
                     "pextlw   %4, %1, %0\n"
                     "pextuw   %5, %1, %0\n"
                     "pextlw   %6, %3, %2\n"
                     "pextuw   %7, %3, %2\n"
                     "pcpyld   %0, %6, %4\n"
                     "pcpyud   %1, %4, %6\n"
                     "pcpyld   %2, %7, %5\n"
                     "pcpyud   %3, %5, %7\n"
                     "qmtc2.ni %0, $vf28\n"
                     "qmtc2.ni %1, $vf29\n"
                     "qmtc2.ni %2, $vf30\n"
                     "qmtc2.ni %3, $vf31"
                     : "=r"(x), "=r"(y), "=r"(z), "=r"(w), "=r"(lowXY), "=r"(highXY), "=r"(lowZW), "=r"(highZW));
}

static inline void opComposeDirections(Vec4 *dst, const Vec4 *rows, const Vec4 *basis,
                                       u32 signBits, int negate)
{
    u32 sign = signBits;
    __asm__ volatile("qmtc2.ni %0, $vf19\n"
                     "lqc2     $vf28, 0x0(%1)\n"
                     "lqc2     $vf29, 0x10(%1)\n"
                     "lqc2     $vf30, 0x20(%1)\n"
                     "lqc2     $vf31, 0x30(%1)\n"
                     "vmulx.xyz $vf28, $vf28, $vf19x\n"
                     "vmulx.xyz $vf29, $vf29, $vf19x\n"
                     "vmulx.xyz $vf30, $vf30, $vf19x\n"
                     "vmulx.xyz $vf31, $vf31, $vf19x"
                     :
                     : "r"(sign), "r"(rows)
                     : "memory");
    OP_NORMALIZE_DIRECTION(28);
    OP_NORMALIZE_DIRECTION(29);
    OP_NORMALIZE_DIRECTION(30);
    OP_NORMALIZE_DIRECTION(31);
    __asm__ volatile("qmtc2.ni $0, $vf18\n"
                     "vmulw.xyz $vf28, $vf28, $vf28w\n"
                     "vmulw.xyz $vf29, $vf29, $vf29w\n"
                     "vmulw.xyz $vf30, $vf30, $vf30w\n"
                     "vmulw.xyz $vf31, $vf31, $vf31w\n"
                     "vmove.w  $vf28, $vf18\n"
                     "vmove.w  $vf29, $vf18\n"
                     "vmove.w  $vf30, $vf18\n"
                     "vmove.w  $vf31, $vf18");
    opTransposeDirections();
    __asm__ volatile("lqc2     $vf24, 0x0(%0)\n"
                     "lqc2     $vf25, 0x10(%0)\n"
                     "lqc2     $vf26, 0x20(%0)"
                     :
                     : "r"(basis)
                     : "memory");
    if (negate) {
        __asm__ volatile("vmove.w  $vf24, $vf18\n"
                         "vmove.w  $vf25, $vf18\n"
                         "vmove.w  $vf26, $vf18");
    }
    OP_NORMALIZE_DIRECTION(24);
    OP_NORMALIZE_DIRECTION(25);
    OP_NORMALIZE_DIRECTION(26);
    if (!negate) {
        __asm__ volatile("vmove.w  $vf24, $vf18\n"
                         "vmove.w  $vf25, $vf18\n"
                         "vmove.w  $vf26, $vf18");
    }
    OP_TRANSFORM_DIRECTION(20, 24);
    OP_TRANSFORM_DIRECTION(21, 25);
    OP_TRANSFORM_DIRECTION(22, 26);
    __asm__ volatile("sqc2     $vf20, 0x0(%0)\n"
                     "sqc2     $vf21, 0x10(%0)\n"
                     "sqc2     $vf22, 0x20(%0)\n"
                     "sqc2     $vf31, 0x30(%0)"
                     :
                     : "r"(dst)
                     : "memory");
}

void func_002D0AF0(Vec4 *output, const Vec4 *input, const Vec4 *axes)
{
    Vec4 *dst;
    register const Vec4 *rows __asm__("$12"); /* DEBT(REG): rows in $12 holds the source row addresses for direction composition. */
    register const Vec4 *basis __asm__("$11"); /* DEBT(REG): basis in $11 holds the reference basis used to compose the output directions. */
    register u32 scratch __asm__("$10"); /* DEBT(REG): scratch in $10 holds the scratchpad base used by the direction transform. */
    __asm__ volatile("lui %0, 0x7000" : "=r"(scratch));
    __asm__ volatile("move     %0, %3\n"
                     "move     %1, %4\n"
                     "move     %2, %5"
                     : "=&r"(dst), "=&r"(rows), "=&r"(basis)
                     : "r"(output), "r"(input), "r"(axes));
    __asm__ volatile("ori %0, %0, 0x3f00" : "+r"(scratch));
    opComposeDirections(dst, rows, basis, 0xbf800000, 1);
}

void func_002D0CE0(Vec4 *output, const Vec4 *input, const Vec4 *axes)
{
    Vec4 *dst;
    register const Vec4 *rows __asm__("$11"); /* DEBT(REG): rows in $11 holds the source row addresses for direction composition. */
    register const Vec4 *basis __asm__("$10"); /* DEBT(REG): basis in $10 holds the reference basis used to compose the output directions. */
    __asm__ volatile("move     %0, %3\n"
                     "move     %1, %4\n"
                     "move     %2, %5"
                     : "=&r"(dst), "=&r"(rows), "=&r"(basis)
                     : "r"(output), "r"(input), "r"(axes));
    opComposeDirections(dst, rows, basis, 0x3f800000, 0);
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

#include "vu0.h"

/* DEBT(ORDER): empty asm statement that keeps the original statement order */
#define ORD_0F58(x) __asm__ volatile("" : : "r"(x))

void func_002D0F58(u8 *a0, u8 *a1, u8 *a2)
{
    u8 *w = *(u8 **)(a2 + 0x390);
    u8 *w_c0 = w + 0xC0;

    func_002B7208(w + 0x80, w_c0, w + 0x100);
    func_002D0AF0((Vec4 *)(w + 0x40), *(Vec4 **)(a1 + 0x28), *(Vec4 **)(a1 + 0x2C));
    func_002D0AF0((Vec4 *)w_c0, (Vec4 *)w_c0, *(Vec4 **)(a1 + 0x2C));
    {
        /* DEBT(REG): the original is one asm block working in fixed scratch registers */
        register u32 scratch __asm__("$4");
        u32 v0;
        register u32 v1 __asm__("$3");
        register u32 n __asm__("$8");
        register u8 *src __asm__("$9");
        register u8 *dst __asm__("$10");

        scratch = 0x70003F00;
        ORD_0F58(scratch);
        v0 = *(u32 *)(a1 + 0x24);
        __asm__ volatile("lqc2 $vf20, 0x0(%0)" : : "r"(v0) : "memory");
        __asm__ volatile("lqc2 $vf21, 0x10(%0)" : : "r"(v0) : "memory");
        __asm__ volatile("lqc2 $vf22, 0x20(%0)" : : "r"(v0) : "memory");
        __asm__ volatile("lqc2 $vf23, 0x30(%0)" : : "r"(v0) : "memory");
        __asm__ volatile("lqc2 $vf24, 0x40(%0)" : : "r"(w) : "memory");
        __asm__ volatile("lqc2 $vf25, 0x50(%0)" : : "r"(w) : "memory");
        __asm__ volatile("lqc2 $vf26, 0x60(%0)" : : "r"(w) : "memory");
        __asm__ volatile("lqc2 $vf27, 0x70(%0)" : : "r"(w) : "memory");
        __asm__ volatile("lqc2 $vf12, 0x80(%0)" : : "r"(w) : "memory");
        __asm__ volatile("lqc2 $vf13, 0x90(%0)" : : "r"(w) : "memory");
        __asm__ volatile("lqc2 $vf14, 0xA0(%0)" : : "r"(w) : "memory");
        __asm__ volatile("lqc2 $vf15, 0xB0(%0)" : : "r"(w) : "memory");
        __asm__ volatile("lqc2 $vf16, 0xC0(%0)" : : "r"(w) : "memory");
        __asm__ volatile("lqc2 $vf17, 0xD0(%0)" : : "r"(w) : "memory");
        __asm__ volatile("lqc2 $vf18, 0xE0(%0)" : : "r"(w) : "memory");
        __asm__ volatile("lqc2 $vf19, 0xF0(%0)" : : "r"(w) : "memory");
        v0 = *(volatile u8 *)(a1 + 0x4C);
        v1 = *(volatile u8 *)(a1 + 0x4C);
        __asm__("pextlw %0, %1, %2" : "=r"(v0) : "r"(v1), "r"(v0));
        v1 = 0x3C000000;
        __asm__ volatile("qmtc2.ni %0, $vf11\n"
                         "qmtc2.ni %1, $vf31\n"
                         "vitof0.xyzw $vf11, $vf11\n"
                         "vmulx.xyzw $vf11, $vf11, $vf31x\n"
                         "vsub.xyzw $vf10, $vf10, $vf10"
                         :
                         : "r"(v0), "r"(v1));
        n = *(u16 *)(a0 + 0x14);
        src = *(u8 **)(a1 + 0x3C);
        dst = *(u8 **)(a2 + 0x390);
    loop:
        __asm__ volatile("lqc2 $vf30, 0x0(%0)" : : "r"(src) : "memory");
        if (n != 0) {
            __asm__ volatile("vsub.xyz $vf30, $vf0, $vf30\n"
                             "vmove.w  $vf30, $vf0\n"
                             "vmulax.xyzw ACC, $vf24, $vf30x\n"
                             "vmadday.xyzw ACC, $vf25, $vf30y\n"
                             "vmaddaz.xyzw ACC, $vf26, $vf30z\n"
                             "vmaddw.xyzw $vf29, $vf27, $vf30w\n"
                             "vmax.xyzw $vf29, $vf29, $vf10\n"
                             "vmulax.xyzw ACC, $vf20, $vf29x\n"
                             "vmadday.xyzw ACC, $vf21, $vf29y\n"
                             "vmaddaz.xyzw ACC, $vf22, $vf29z\n"
                             "vmaddw.xyzw $vf29, $vf23, $vf29w\n"
                             "vmax.xyzw $vf29, $vf29, $vf10\n"
                             "vmulax.xyzw ACC, $vf16, $vf30x\n"
                             "vmadday.xyzw ACC, $vf17, $vf30y\n"
                             "vmaddaz.xyzw ACC, $vf18, $vf30z\n"
                             "vmaddw.xyzw $vf28, $vf19, $vf30w\n"
                             "vmax.xyzw $vf28, $vf28, $vf10\n"
                             "vmulax.xyzw ACC, $vf12, $vf28x\n"
                             "vmadday.xyzw ACC, $vf13, $vf28y\n"
                             "vmaddaz.xyzw ACC, $vf14, $vf28z\n"
                             "vmaddw.xyzw $vf28, $vf15, $vf28w\n"
                             "vmax.xyzw $vf28, $vf28, $vf10\n"
                             "vmuly.xyzw $vf29, $vf29, $vf11y\n"
                             "vmulx.xyzw $vf28, $vf28, $vf11x\n"
                             "vadd.xyzw $vf29, $vf29, $vf28\n"
                             "addi     %0, %0, -0x1"
                             : "+r"(n));
            src += 0x10;
            __asm__ volatile("sqc2 $vf29, 0x0(%0)" : : "r"(dst) : "memory");
            dst += 0x10;
            goto loop;
        }
        /* DEBT(FAKE): keeps the compiler from moving the epilogue's first load into the loop branch's delay slot
         * (the period assembler puts the lqc2 there, as in the original) */
        ORD_0F58(n);
    }
}
#undef ORD_0F58


#include "vu0.h"

extern u_long128 _func_002D10D8_env[] __asm__("D_00703FA0");

/* DEBT(ORDER): empty asm statements that keep the original instruction order (ORD) and hide a register's value from
 * the optimizer (OPQ); they emit no code */
#define ORD(x) __asm__ volatile("" : : "r"(x))
#define OPQ(x) __asm__ volatile("" : "+r"(x))

void func_002D10D8(u8 *p0, u8 *p1, u8 *p2)
{
    u_long128 unused[16];
    u8 *q1;
    register u8 *q0 __asm__("$19");
    register u8 *q2 __asm__("$18");
    u32 envp;
    /* DEBT(REG): the second half is one asm block in the original, working in fixed registers; every register it
     * names is pinned */
    u64 v0;
    register u64 v1 __asm__("$3");
    u64 a0;
    u32 a1;
    register u32 a2 __asm__("$6");
    register u32 a3 __asm__("$7");
    register u32 t0 __asm__("$8");
    register u32 t1 __asm__("$9");
    register u32 t2 __asm__("$10");
    u32 t3;
    u32 t4;
    register u32 t5 __asm__("$13");
    register u32 t6 __asm__("$14");
    register u32 t7 __asm__("$15");
    register u32 s0 __asm__("$16");
    u32 s1;

    /* DEBT(REG): argument registers; the (non-volatile) empty asm hides the copies from CSE */
    q1 = p1;
    q0 = p0;
    q2 = p2;
    __asm__("" : "+r"(q1), "+r"(q0), "+r"(q2));
    s1 = *(u32 *)(q2 + 0x390);
    s0 = s1 + 0xC0;
    func_002B7208((u8 *)(s1 + 0x80), (u8 *)s0, (u32 *)(s1 + 0x100));
    func_002D0AF0((Vec4 *)s0, (Vec4 *)s0, *(Vec4 **)(q1 + 0x2C));
    envp = (u32)_func_002D10D8_env; OPQ(envp);
    __asm__ volatile("lq       $2, 0x10(%0)\n"
                     "sq       $2, 0x280(%1)\n"
                     "lq       $2, 0x40(%0)\n"
                     "sq       $2, 0x290(%1)"
                     :
                     : "r"(envp), "r"(q2)
                     : "$2", "memory");
    s0 = *(u32 *)(q0 + 0x1C); OPQ(s0);
    s0 = s0 + (u32)q0; OPQ(s0);
    s0 += 0x10; OPQ(s0);
    v0 = *(u8 *)(q1 + 0x4C); OPQ(v0);
    v1 = *(u8 *)(q1 + 0x4D); OPQ(v1);
    a0 = 0xFF; OPQ(a0);
    a0 = a0 << 32; OPQ(a0); /* dsll32 */
    v1 = v1 | a0; OPQ(v1);
    __asm__ volatile("pextlw %0, %1, %2" : "=r"(v0) : "r"(v1), "r"(v0));
    v1 = (s32)0x3C000000; OPQ(v1);
    __asm__ volatile("qmtc2.ni %0, $vf3\n"
                     "qmtc2.ni %1, $vf31\n"
                     "vitof0.xyzw $vf3, $vf3\n"
                     "vmulx.xy $vf3, $vf3, $vf31x\n"
                     "vsub.xyzw $vf2, $vf2, $vf2"
                     :
                     : "r"(v0), "r"(v1));
    v0 = *(s32 *)(q1 + 0x20); OPQ(v0);
    __asm__ volatile("lqc2     $vf16, 0x0(%0)\n"
                     "lqc2     $vf17, 0x10(%0)\n"
                     "lqc2     $vf18, 0x20(%0)\n"
                     "lqc2     $vf19, 0x30(%0)\n"
                     "sqc2     $vf16, 0x240(%1)\n"
                     "sqc2     $vf17, 0x250(%1)\n"
                     "sqc2     $vf18, 0x260(%1)\n"
                     "sqc2     $vf19, 0x270(%1)"
                     :
                     : "r"(v0), "r"(q2)
                     : "memory");
    v0 = *(s32 *)(q1 + 0x24); OPQ(v0);
    __asm__ volatile("lqc2     $vf20, 0x0(%0)\n"
                     "lqc2     $vf21, 0x10(%0)\n"
                     "lqc2     $vf22, 0x20(%0)\n"
                     "lqc2     $vf23, 0x30(%0)"
                     :
                     : "r"(v0)
                     : "memory");
    v0 = *(s32 *)(q1 + 0x28); OPQ(v0);
    __asm__ volatile("lqc2 $vf24, 0x0(%0)" : : "r"(v0) : "memory");
    __asm__ volatile("lqc2 $vf25, 0x10(%0)" : : "r"(v0) : "memory");
    __asm__ volatile("lqc2 $vf26, 0x20(%0)" : : "r"(v0) : "memory");
    __asm__ volatile("lqc2 $vf27, 0x30(%0)" : : "r"(v0) : "memory");
    v0 = *(s32 *)(q1 + 0x2C); OPQ(v0);
    __asm__ volatile("lqc2 $vf28, 0x0(%0)" : : "r"(v0) : "memory");
    __asm__ volatile("lqc2 $vf29, 0x10(%0)" : : "r"(v0) : "memory");
    __asm__ volatile("lqc2 $vf30, 0x20(%0)" : : "r"(v0) : "memory");
    __asm__ volatile("lqc2 $vf31, 0x30(%0)" : : "r"(v0) : "memory");
    __asm__ volatile("lqc2 $vf4, 0x80(%0)" : : "r"(s1) : "memory");
    __asm__ volatile("lqc2 $vf5, 0x90(%0)" : : "r"(s1) : "memory");
    __asm__ volatile("lqc2 $vf6, 0xA0(%0)" : : "r"(s1) : "memory");
    __asm__ volatile("lqc2 $vf7, 0xB0(%0)" : : "r"(s1) : "memory");
    __asm__ volatile("lqc2 $vf8, 0xC0(%0)" : : "r"(s1) : "memory");
    __asm__ volatile("lqc2 $vf9, 0xD0(%0)" : : "r"(s1) : "memory");
    __asm__ volatile("lqc2 $vf10, 0xE0(%0)" : : "r"(s1) : "memory");
    __asm__ volatile("lqc2 $vf11, 0xF0(%0)" : : "r"(s1) : "memory");
    OP_VECTOR_RECIPROCAL_LENGTH(28, 1);
    OP_SCALE_DIRECTION(12, 28);
    OP_VECTOR_RECIPROCAL_LENGTH(29, 1);
    OP_SCALE_DIRECTION(13, 29);
    OP_VECTOR_RECIPROCAL_LENGTH(30, 1);
    OP_SCALE_DIRECTION(14, 30);
    __asm__ volatile("sqc2     $vf12, 0x200(%0)\n"
                     "sqc2     $vf13, 0x210(%0)\n"
                     "sqc2     $vf14, 0x220(%0)"
                     :
                     : "r"(q2)
                     : "memory");
    t3 = *(u16 *)(q0 + 0x12); OPQ(t3);
    t4 = *(u32 *)(q1 + 0x3C); OPQ(t4);
    t5 = *(u32 *)(q2 + 0x390); OPQ(t5);
    t6 = *(u32 *)(q1 + 0x38); OPQ(t6);
    t7 = *(u32 *)(q2 + 0x394); OPQ(t7);
L_002D1288:
    if ((s32)t3 <= 0) {
        goto L_002D14B4;
    }
    __asm__ volatile("addi %0, %0, -0x1" : "+r"(t3));
    __asm__ volatile("lqc2 $vf1, 0x0(%0)" : : "r"(t6) : "memory");
    __asm__ volatile("vmulax.xyzw ACC, $vf28, $vf1x");
    __asm__ volatile("vmadday.xyzw ACC, $vf29, $vf1y");
    __asm__ volatile("vmaddaz.xyzw ACC, $vf30, $vf1z");
    __asm__ volatile("vmaddw.xyzw $vf1, $vf31, $vf1w");
    __asm__ volatile("vsub.xyz $vf16, $vf24, $vf1");
    __asm__ volatile("vsub.xyz $vf17, $vf25, $vf1");
    __asm__ volatile("vsub.xyz $vf18, $vf26, $vf1");
    __asm__ volatile("vsub.xyz $vf19, $vf27, $vf1");
    __asm__ volatile("vmul.xyz $vf12, $vf16, $vf16");
    __asm__ volatile("vmul.xyz $vf13, $vf17, $vf17");
    __asm__ volatile("vmul.xyz $vf14, $vf18, $vf18");
    __asm__ volatile("vmul.xyz $vf15, $vf19, $vf19");
    __asm__ volatile("vaddy.x $vf12, $vf12, $vf12y");
    __asm__ volatile("vaddy.x $vf13, $vf13, $vf13y");
    __asm__ volatile("vaddy.x $vf14, $vf14, $vf14y");
    __asm__ volatile("vaddy.x $vf15, $vf15, $vf15y");
    __asm__ volatile("vaddz.x $vf12, $vf12, $vf12z");
    __asm__ volatile("vaddz.x $vf13, $vf13, $vf13z");
    __asm__ volatile("vaddz.x $vf14, $vf14, $vf14z");
    __asm__ volatile("vaddz.x $vf15, $vf15, $vf15z");
    __asm__ volatile("vdiv Q, $vf0w, $vf12x");
    __asm__ volatile("vmulw.xyz $vf16, $vf16, $vf24w");
    __asm__ volatile("vwaitq");
    __asm__ volatile("vmulq.xyz $vf16, $vf16, Q");
    __asm__ volatile("vdiv Q, $vf0w, $vf13x");
    __asm__ volatile("vmulw.xyz $vf17, $vf17, $vf25w");
    __asm__ volatile("vwaitq");
    __asm__ volatile("vmulq.xyz $vf17, $vf17, Q");
    __asm__ volatile("vdiv Q, $vf0w, $vf14x");
    __asm__ volatile("vmulw.xyz $vf18, $vf18, $vf26w");
    __asm__ volatile("vwaitq");
    __asm__ volatile("vmulq.xyz $vf18, $vf18, Q");
    __asm__ volatile("vdiv Q, $vf0w, $vf15x");
    __asm__ volatile("vmulw.xyz $vf19, $vf19, $vf27w");
    __asm__ volatile("vwaitq");
    __asm__ volatile("vmulq.xyz $vf19, $vf19, Q");
    __asm__ volatile("vmove.w $vf16, $vf2");
    __asm__ volatile("vmove.w $vf17, $vf2");
    __asm__ volatile("vmove.w $vf18, $vf2");
    __asm__ volatile("vmove.w $vf19, $vf2");
    __asm__ volatile("qmfc2.ni %0, $vf16" : "=r"(v0));
    __asm__ volatile("qmfc2.ni %0, $vf17" : "=r"(v1));
    __asm__ volatile("qmfc2.ni %0, $vf18" : "=r"(a0));
    __asm__ volatile("qmfc2.ni %0, $vf19" : "=r"(a1));
    __asm__ volatile("pextlw %0, %1, %2" : "=r"(a2) : "r"(v1), "r"(v0));
    __asm__ volatile("pextuw %0, %1, %2" : "=r"(a3) : "r"(v1), "r"(v0));
    __asm__ volatile("pextlw %0, %1, %2" : "=r"(t0) : "r"(a1), "r"(a0));
    __asm__ volatile("pextuw %0, %1, %2" : "=r"(t1) : "r"(a1), "r"(a0));
    __asm__ volatile("pcpyld %0, %1, %2" : "=r"(v0) : "r"(t0), "r"(a2));
    __asm__ volatile("pcpyud %0, %1, %2" : "=r"(v1) : "r"(a2), "r"(t0));
    __asm__ volatile("pcpyld %0, %1, %2" : "=r"(a0) : "r"(t1), "r"(a3));
    __asm__ volatile("pcpyud %0, %1, %2" : "=r"(a1) : "r"(a3), "r"(t1));
    __asm__ volatile("qmtc2.ni %0, $vf16" : : "r"(v0));
    __asm__ volatile("qmtc2.ni %0, $vf17" : : "r"(v1));
    __asm__ volatile("qmtc2.ni %0, $vf18" : : "r"(a0));
    __asm__ volatile("qmtc2.ni %0, $vf19" : : "r"(a1));
    __asm__ volatile("lqc2 $vf1, 0x0(%0)" : : "r"(t6) : "memory");
    __asm__ volatile("lqc2 $vf12, 0x240(%0)" : : "r"(q2) : "memory");
    __asm__ volatile("lqc2 $vf13, 0x250(%0)" : : "r"(q2) : "memory");
    __asm__ volatile("lqc2 $vf14, 0x260(%0)" : : "r"(q2) : "memory");
    __asm__ volatile("lqc2 $vf15, 0x270(%0)" : : "r"(q2) : "memory");
    __asm__ volatile("vmulax.xyzw ACC, $vf12, $vf1x");
    __asm__ volatile("vmadday.xyzw ACC, $vf13, $vf1y");
    __asm__ volatile("vmaddaz.xyzw ACC, $vf14, $vf1z");
    __asm__ volatile("vmaddw.xyzw $vf1, $vf15, $vf1w");
    __asm__ volatile("vdiv Q, $vf0w, $vf1w");
    __asm__ volatile("lqc2 $vf12, 0x280(%0)" : : "r"(q2) : "memory");
    __asm__ volatile("vmulx.w $vf14, $vf1, $vf12x");
    __asm__ volatile("vadd.w $vf14, $vf14, $vf12");
    __asm__ volatile("vminiw.w $vf14, $vf14, $vf12w");
    __asm__ volatile("vmaxy.w $vf14, $vf14, $vf12y");
    __asm__ volatile("vsub.w $vf14, $vf3, $vf14");
    __asm__ volatile("vmulx.w $vf14, $vf14, $vf3x");
    __asm__ volatile("vsub.w $vf14, $vf3, $vf14");
    __asm__ volatile("vftoi4.xyzw $vf14, $vf14");
    __asm__ volatile("sqc2 $vf14, 0x10(%0)" : : "r"(t7) : "memory");
    __asm__ volatile("vwaitq");
    __asm__ volatile("vmulq.xyz $vf1, $vf1, Q");
    __asm__ volatile("vmulq.w $vf1, $vf0, Q");
    __asm__ volatile("sqc2 $vf1, 0x0(%0)" : : "r"(t7) : "memory");
    __asm__ volatile("lqc2 $vf12, 0x200(%0)" : : "r"(q2) : "memory");
    __asm__ volatile("lqc2 $vf13, 0x210(%0)" : : "r"(q2) : "memory");
    __asm__ volatile("lqc2 $vf14, 0x220(%0)" : : "r"(q2) : "memory");
    __asm__ volatile("vmulax.xyzw ACC, $vf16, $vf12x");
    __asm__ volatile("vmadday.xyzw ACC, $vf17, $vf12y");
    __asm__ volatile("vmaddz.xyzw $vf12, $vf18, $vf12z");
    __asm__ volatile("vmulax.xyzw ACC, $vf16, $vf13x");
    __asm__ volatile("vmadday.xyzw ACC, $vf17, $vf13y");
    __asm__ volatile("vmaddz.xyzw $vf13, $vf18, $vf13z");
    __asm__ volatile("vmulax.xyzw ACC, $vf16, $vf14x");
    __asm__ volatile("vmadday.xyzw ACC, $vf17, $vf14y");
    __asm__ volatile("vmaddz.xyzw $vf14, $vf18, $vf14z");
    t2 = *(u16 *)((u8 *)s0 + 0x0); OPQ(t2);
    s0 += 0x2; /* delay slot */
    if (t2 == 0) {
        goto L_002D14A4;
    }
L_002D1414:
    v0 = *(u16 *)((u8 *)s0 + 0x0); OPQ(v0);
    v0 = v0 << 4; OPQ(v0); /* dsll */
    __asm__ volatile("add %0, %1, %2" : "=r"(v1) : "r"(v0), "r"(t4));
    __asm__ volatile("lqc2 $vf1, 0x0(%0)" : : "r"(v1) : "memory");
    __asm__ volatile("vmove.w $vf1, $vf0");
    __asm__ volatile("vmulax.xyzw ACC, $vf12, $vf1x");
    __asm__ volatile("vmadday.xyzw ACC, $vf13, $vf1y");
    __asm__ volatile("vmaddaz.xyzw ACC, $vf14, $vf1z");
    __asm__ volatile("vmaddw.xyzw $vf1, $vf11, $vf1w");
    __asm__ volatile("vmax.xyzw $vf1, $vf1, $vf2");
    __asm__ volatile("vmulax.xyzw ACC, $vf20, $vf1x");
    __asm__ volatile("vmadday.xyzw ACC, $vf21, $vf1y");
    __asm__ volatile("vmaddaz.xyzw ACC, $vf22, $vf1z");
    __asm__ volatile("vmaddw.xyzw $vf1, $vf23, $vf1w");
    __asm__ volatile("vmax.xyzw $vf16, $vf1, $vf2");
    __asm__ volatile("lqc2 $vf1, 0x0(%0)" : : "r"(v1) : "memory");
    __asm__ volatile("vsub.xyz $vf1, $vf0, $vf1");
    __asm__ volatile("vmove.w $vf1, $vf0");
    __asm__ volatile("vmulax.xyzw ACC, $vf8, $vf1x");
    __asm__ volatile("vmadday.xyzw ACC, $vf9, $vf1y");
    __asm__ volatile("vmaddaz.xyzw ACC, $vf10, $vf1z");
    __asm__ volatile("vmaddw.xyzw $vf1, $vf11, $vf1w");
    __asm__ volatile("vmax.xyzw $vf1, $vf1, $vf2");
    __asm__ volatile("vmulax.xyzw ACC, $vf4, $vf1x");
    __asm__ volatile("vmadday.xyzw ACC, $vf5, $vf1y");
    __asm__ volatile("vmaddaz.xyzw ACC, $vf6, $vf1z");
    __asm__ volatile("vmaddw.xyzw $vf1, $vf7, $vf1w");
    __asm__ volatile("vmax.xyzw $vf17, $vf1, $vf2");
    __asm__ volatile("vmuly.xyzw $vf16, $vf16, $vf3y");
    __asm__ volatile("vmulx.xyzw $vf17, $vf17, $vf3x");
    __asm__ volatile("vadd.xyzw $vf1, $vf16, $vf17");
    __asm__ volatile("add %0, %1, %2" : "=r"(v0) : "r"(v0), "r"(t5));
    __asm__ volatile("addi %0, %0, -0x1" : "+r"(t2));
    __asm__ volatile("sqc2 $vf1, 0x0(%0)" : : "r"(v0) : "memory");
    s0 += 0x2; /* delay slot */
    if ((s32)t2 > 0) {
        goto L_002D1414;
    }
L_002D14A4:
    /* asm, so that the compiler does not duplicate these two in front of the inner loop */
    __asm__ volatile("addiu    %0, %0, 0x10\n"
                     "addiu    %1, %1, 0x20"
                     : "+r"(t6), "+r"(t7));
    goto L_002D1288;
L_002D14B4:
    ORD(v0); /* DEBT(FAKE): keeps the epilogue out of the loop branch delay slot */
}
#undef ORD
#undef OPQ


#include "vu0.h"

/* DEBT(ORDER): empty asm statements that keep the original instruction order (ORD) and hide a register's value from
 * the optimizer (OPQ); they emit no code */
#define ORD(x) __asm__ volatile("" : : "r"(x))
#define OPQ(x) __asm__ volatile("" : "+r"(x))

void func_002D14D8(u8 *p0, u8 *p1, u8 *p2)
{
    /* DEBT(REG): the original is one asm block working in fixed registers; every register it names is pinned */
    register u32 v0 __asm__("$2");
    register u32 v1 __asm__("$3");
    u32 a0;
    register u32 a1 __asm__("$5");
    register u64 a2 __asm__("$6");
    register u64 a3 __asm__("$7");
    register u64 t0 __asm__("$8");
    register u32 t1 __asm__("$9");
    register u64 t2 __asm__("$10");
    register u64 t3 __asm__("$11");
    u32 t4;
    register u32 t5 __asm__("$13");
    register u32 t6 __asm__("$14");
    register u32 t7 __asm__("$15");
    register u32 s0 __asm__("$16");
    register u32 s1 __asm__("$17");


    t5 = (u32)p1;
    /* DEBT(REG): the original asm block clobbers the scratch registers, which moves the first argument to $s2 */
    __asm__ volatile("" : : "r"(t5) : "$4", "$5", "$7", "$8", "$9", "$12", "$24", "$25");
    v0 = *(u32 *)((u8 *)t5 + 0x20); OPQ(v0);
    __asm__ volatile("lqc2     $vf16, 0x0(%0)\n"
                     "lqc2     $vf17, 0x10(%0)\n"
                     "lqc2     $vf18, 0x20(%0)\n"
                     "lqc2     $vf19, 0x30(%0)"
                     :
                     : "r"(v0)
                     : "memory");
    v1 = *(u32 *)((u8 *)t5 + 0x24); OPQ(v1);
    __asm__ volatile("lqc2     $vf20, 0x0(%0)\n"
                     "lqc2     $vf21, 0x10(%0)\n"
                     "lqc2     $vf22, 0x20(%0)\n"
                     "lqc2     $vf23, 0x30(%0)"
                     :
                     : "r"(v1)
                     : "memory");
    v0 = *(u32 *)((u8 *)t5 + 0x28); OPQ(v0);
    __asm__ volatile("lqc2     $vf24, 0x0(%0)\n"
                     "lqc2     $vf25, 0x10(%0)\n"
                     "lqc2     $vf26, 0x20(%0)\n"
                     "lqc2     $vf27, 0x30(%0)"
                     :
                     : "r"(v0)
                     : "memory");
    v1 = *(u32 *)((u8 *)t5 + 0x2C); OPQ(v1);
    __asm__ volatile("lqc2     $vf28, 0x0(%0)\n"
                     "lqc2     $vf29, 0x10(%0)\n"
                     "lqc2     $vf30, 0x20(%0)\n"
                     "lqc2     $vf31, 0x30(%0)"
                     :
                     : "r"(v1)
                     : "memory");
    s1 = *(u32 *)((u8 *)p2 + 0x390); OPQ(s1);
    s0 = *(u32 *)((u8 *)t5 + 0x38); OPQ(s0);
    t7 = *(u32 *)((u8 *)t5 + 0x3C); OPQ(t7);
    t6 = *(u32 *)((u8 *)p2 + 0x394); OPQ(t6);
    OP_VECTOR_RECIPROCAL_LENGTH(28, 1);
    __asm__ volatile("vsub.xyzw $vf2, $vf0, $vf0");
    OP_SCALE_DIRECTION(12, 28);
    OP_VECTOR_RECIPROCAL_LENGTH(29, 1);
    __asm__ volatile("vsub.xyzw $vf2, $vf0, $vf0");
    OP_SCALE_DIRECTION(13, 29);
    OP_VECTOR_RECIPROCAL_LENGTH(30, 1);
    __asm__ volatile("vsub.xyzw $vf2, $vf0, $vf0");
    OP_SCALE_DIRECTION(14, 30);
    v0 = *(u8 *)((u8 *)t5 + 0x4C); OPQ(v0);
    v1 = *(u8 *)((u8 *)t5 + 0x4D); OPQ(v1);
    __asm__ volatile("pextlw %0, %1, %2" : "=r"(v0) : "r"(v1), "r"(v0));
    v1 = (s32)0x3C000000; OPQ(v1);
    __asm__ volatile("qmtc2.ni %0, $vf15\n"
                     "qmtc2.ni %1, $vf1\n"
                     "vitof0.xyzw $vf15, $vf15\n"
                     "vmulx.xyzw $vf15, $vf15, $vf1x"
                     :
                     : "r"(v0), "r"(v1));
    t3 = (s32)0xFFFF0000; OPQ(t3);
    t3 = t3 >> 32; OPQ(t3); /* dsrl32 */
    t2 = 0x1; OPQ(t2);
    t2 = t2 << 32; OPQ(t2); /* dsll32 */
    t4 = *(u16 *)(p0 + 0x12); OPQ(t4);
L_002D15FC:
    if ((s32)t4 <= 0) {
        goto L_002D17D8;
    }
    __asm__ volatile("addi %0, %0, -0x1" : "+r"(t4));
    a2 = *(s16 *)((u8 *)s0 + 0x4); OPQ(a2);
    a3 = *(s16 *)((u8 *)s0 + 0x2); OPQ(a3);
    t0 = *(s16 *)((u8 *)s0 + 0x0); OPQ(t0);
    a2 = a2 & t3; OPQ(a2);
    a2 = t2 | a2; OPQ(a2);
    t0 = t0 & t3; OPQ(t0);
    a3 = a3 << 32; OPQ(a3); /* dsll32 */
    a3 = a3 | t0; OPQ(a3);
    __asm__ volatile("pcpyld %0, %1, %2" : "=r"(a2) : "r"(a2), "r"(a3));
    __asm__ volatile("qmtc2.ni %0, $vf1" : : "r"(a2));
    __asm__ volatile("vitof0.xyzw $vf1, $vf1");
    __asm__ volatile("vmulax.xyzw ACC, $vf28, $vf1x");
    __asm__ volatile("vmadday.xyzw ACC, $vf29, $vf1y");
    __asm__ volatile("vmaddaz.xyzw ACC, $vf30, $vf1z");
    __asm__ volatile("vmaddw.xyzw $vf2, $vf31, $vf1w");
    __asm__ volatile("vsub.xyz $vf8, $vf24, $vf2");
    __asm__ volatile("vsub.xyz $vf9, $vf25, $vf2");
    __asm__ volatile("vsub.xyz $vf10, $vf26, $vf2");
    __asm__ volatile("vsub.xyz $vf11, $vf27, $vf2");
    __asm__ volatile("vmul.xyz $vf4, $vf8, $vf8");
    __asm__ volatile("vmul.xyz $vf5, $vf9, $vf9");
    __asm__ volatile("vmul.xyz $vf6, $vf10, $vf10");
    __asm__ volatile("vmul.xyz $vf7, $vf11, $vf11");
    __asm__ volatile("vaddy.x $vf4, $vf4, $vf4y");
    __asm__ volatile("vaddy.x $vf5, $vf5, $vf5y");
    __asm__ volatile("vaddy.x $vf6, $vf6, $vf6y");
    __asm__ volatile("vaddy.x $vf7, $vf7, $vf7y");
    __asm__ volatile("vaddz.x $vf4, $vf4, $vf4z");
    __asm__ volatile("vaddz.x $vf5, $vf5, $vf5z");
    __asm__ volatile("vaddz.x $vf6, $vf6, $vf6z");
    __asm__ volatile("vaddz.x $vf7, $vf7, $vf7z");
    __asm__ volatile("vsub.xyzw $vf3, $vf3, $vf3");
    __asm__ volatile("vdiv Q, $vf0w, $vf4x");
    __asm__ volatile("vmulw.xyz $vf8, $vf8, $vf24w");
    __asm__ volatile("vwaitq");
    __asm__ volatile("vmulq.xyz $vf8, $vf8, Q");
    __asm__ volatile("vdiv Q, $vf0w, $vf5x");
    __asm__ volatile("vmulw.xyz $vf9, $vf9, $vf25w");
    __asm__ volatile("vwaitq");
    __asm__ volatile("vmulq.xyz $vf9, $vf9, Q");
    __asm__ volatile("vdiv Q, $vf0w, $vf6x");
    __asm__ volatile("vmulw.xyz $vf10, $vf10, $vf26w");
    __asm__ volatile("vwaitq");
    __asm__ volatile("vmulq.xyz $vf10, $vf10, Q");
    __asm__ volatile("vdiv Q, $vf0w, $vf7x");
    __asm__ volatile("vmulw.xyz $vf11, $vf11, $vf27w");
    __asm__ volatile("vwaitq");
    __asm__ volatile("vmulq.xyz $vf11, $vf11, Q");
    __asm__ volatile("vmove.w $vf8, $vf3");
    __asm__ volatile("vmove.w $vf9, $vf3");
    __asm__ volatile("vmove.w $vf10, $vf3");
    __asm__ volatile("vmove.w $vf11, $vf3");
    __asm__ volatile("qmfc2.ni %0, $vf8" : "=r"(v0));
    __asm__ volatile("qmfc2.ni %0, $vf9" : "=r"(v1));
    __asm__ volatile("qmfc2.ni %0, $vf10" : "=r"(a0));
    __asm__ volatile("qmfc2.ni %0, $vf11" : "=r"(a1));
    __asm__ volatile("pextlw %0, %1, %2" : "=r"(a2) : "r"(v1), "r"(v0));
    __asm__ volatile("pextuw %0, %1, %2" : "=r"(a3) : "r"(v1), "r"(v0));
    __asm__ volatile("pextlw %0, %1, %2" : "=r"(t0) : "r"(a1), "r"(a0));
    __asm__ volatile("pextuw %0, %1, %2" : "=r"(t1) : "r"(a1), "r"(a0));
    __asm__ volatile("pcpyld %0, %1, %2" : "=r"(v0) : "r"(t0), "r"(a2));
    __asm__ volatile("pcpyud %0, %1, %2" : "=r"(v1) : "r"(a2), "r"(t0));
    __asm__ volatile("pcpyld %0, %1, %2" : "=r"(a0) : "r"(t1), "r"(a3));
    __asm__ volatile("pcpyud %0, %1, %2" : "=r"(a1) : "r"(a3), "r"(t1));
    __asm__ volatile("qmtc2.ni %0, $vf8" : : "r"(v0));
    __asm__ volatile("qmtc2.ni %0, $vf9" : : "r"(v1));
    __asm__ volatile("qmtc2.ni %0, $vf10" : : "r"(a0));
    __asm__ volatile("qmtc2.ni %0, $vf11" : : "r"(a1));
    __asm__ volatile("vmulax.xyzw ACC, $vf8, $vf12x");
    __asm__ volatile("vmadday.xyzw ACC, $vf9, $vf12y");
    __asm__ volatile("vmaddz.xyzw $vf4, $vf10, $vf12z");
    __asm__ volatile("vmulax.xyzw ACC, $vf8, $vf13x");
    __asm__ volatile("vmadday.xyzw ACC, $vf9, $vf13y");
    __asm__ volatile("vmaddz.xyzw $vf5, $vf10, $vf13z");
    __asm__ volatile("vmulax.xyzw ACC, $vf8, $vf14x");
    __asm__ volatile("vmadday.xyzw ACC, $vf9, $vf14y");
    __asm__ volatile("vmaddz.xyzw $vf6, $vf10, $vf14z");
    __asm__ volatile("vmulax.xyzw ACC, $vf16, $vf1x");
    __asm__ volatile("vmadday.xyzw ACC, $vf17, $vf1y");
    __asm__ volatile("vmaddaz.xyzw ACC, $vf18, $vf1z");
    __asm__ volatile("vmaddw.xyzw $vf2, $vf19, $vf1w");
    __asm__ volatile("vdiv Q, $vf0w, $vf2w");
    __asm__ volatile("vwaitq");
    __asm__ volatile("vmulq.xyz $vf2, $vf2, Q");
    __asm__ volatile("vmulq.w $vf2, $vf0, Q");
    __asm__ volatile("sqc2 $vf2, 0x0(%0)" : : "r"(t6) : "memory");
    a2 = *(s16 *)((u8 *)t7 + 0x4); OPQ(a2);
    a3 = *(s16 *)((u8 *)t7 + 0x2); OPQ(a3);
    t0 = *(s16 *)((u8 *)t7 + 0x0); OPQ(t0);
    a2 = a2 & t3; OPQ(a2);
    a2 = t2 | a2; OPQ(a2);
    t0 = t0 & t3; OPQ(t0);
    a3 = a3 << 32; OPQ(a3); /* dsll32 */
    a3 = a3 | t0; OPQ(a3);
    __asm__ volatile("pcpyld %0, %1, %2" : "=r"(a2) : "r"(a2), "r"(a3));
    __asm__ volatile("qmtc2.ni %0, $vf1" : : "r"(a2));
    __asm__ volatile("vitof12.xyzw $vf1, $vf1");
    __asm__ volatile("vsub.xyzw $vf3, $vf3, $vf3");
    __asm__ volatile("vmulax.xyzw ACC, $vf4, $vf1x");
    __asm__ volatile("vmadday.xyzw ACC, $vf5, $vf1y");
    __asm__ volatile("vmaddaz.xyzw ACC, $vf6, $vf1z");
    __asm__ volatile("vmaddw.xyzw $vf1, $vf11, $vf1w");
    __asm__ volatile("vmax.xyzw $vf1, $vf1, $vf3");
    __asm__ volatile("vmulax.xyzw ACC, $vf20, $vf1x");
    __asm__ volatile("vmadday.xyzw ACC, $vf21, $vf1y");
    __asm__ volatile("vmaddaz.xyzw ACC, $vf22, $vf1z");
    __asm__ volatile("vmaddw.xyzw $vf1, $vf23, $vf1w");
    __asm__ volatile("vmax.xyzw $vf1, $vf1, $vf3");
    __asm__ volatile("vmuly.xyzw $vf1, $vf1, $vf15y");
    __asm__ volatile("vaddx.xyzw $vf1, $vf1, $vf15x");
    __asm__ volatile("sqc2 $vf1, 0x0(%0)" : : "r"(s1) : "memory");
    s0 += 0x6; OPQ(s0);
    t6 += 0x10; OPQ(t6);
    t7 += 0x6; OPQ(t7);
    s1 += 0x10; /* delay slot */
    goto L_002D15FC;
L_002D17D8:
    ORD(v0); /* DEBT(FAKE): keeps the epilogue out of the loop branch delay slot */
}
#undef ORD
#undef OPQ


#include "vu0.h"

/* DEBT(ORDER): empty asm statements that keep the original instruction order (ORD) and hide a register's value from
 * the optimizer (OPQ); they emit no code */
#define ORD(x) __asm__ volatile("" : : "r"(x))
#define OPQ(x) __asm__ volatile("" : "+r"(x))

void func_002D17F0(u8 *p0, u8 *p1, u8 *p2)
{
    /* DEBT(REG): the original is one asm block working in fixed registers; every register it names is pinned */
    register u32 v0 __asm__("$2");
    register u32 v1 __asm__("$3");
    u32 a0;
    register u32 a1 __asm__("$5");
    register u32 a2 __asm__("$6");
    register u32 a3 __asm__("$7");
    register u32 t0 __asm__("$8");
    register u32 t1 __asm__("$9");
    register u64 t2 __asm__("$10");
    register u64 t3 __asm__("$11");
    register u32 t4 __asm__("$12");
    register u32 t5 __asm__("$13");
    register u32 t6 __asm__("$14");
    register u32 t7 __asm__("$15");
    register u32 s0 __asm__("$16");
    register u32 s1 __asm__("$17");


    t5 = (u32)p1;
    /* DEBT(REG): the original asm block clobbers the scratch registers, which moves the first argument to $s2 */
    __asm__ volatile("" : : "r"(t5) : "$4", "$5", "$7", "$8", "$9", "$12", "$24", "$25");
    v0 = *(u32 *)((u8 *)t5 + 0x20); OPQ(v0);
    __asm__ volatile("lqc2     $vf16, 0x0(%0)\n"
                     "lqc2     $vf17, 0x10(%0)\n"
                     "lqc2     $vf18, 0x20(%0)\n"
                     "lqc2     $vf19, 0x30(%0)"
                     :
                     : "r"(v0)
                     : "memory");
    v1 = *(u32 *)((u8 *)t5 + 0x24); OPQ(v1);
    __asm__ volatile("lqc2     $vf20, 0x0(%0)\n"
                     "lqc2     $vf21, 0x10(%0)\n"
                     "lqc2     $vf22, 0x20(%0)\n"
                     "lqc2     $vf23, 0x30(%0)"
                     :
                     : "r"(v1)
                     : "memory");
    v0 = *(u32 *)((u8 *)t5 + 0x28); OPQ(v0);
    __asm__ volatile("lqc2     $vf24, 0x0(%0)\n"
                     "lqc2     $vf25, 0x10(%0)\n"
                     "lqc2     $vf26, 0x20(%0)\n"
                     "lqc2     $vf27, 0x30(%0)"
                     :
                     : "r"(v0)
                     : "memory");
    v1 = *(u32 *)((u8 *)t5 + 0x2C); OPQ(v1);
    __asm__ volatile("lqc2     $vf28, 0x0(%0)\n"
                     "lqc2     $vf29, 0x10(%0)\n"
                     "lqc2     $vf30, 0x20(%0)\n"
                     "lqc2     $vf31, 0x30(%0)"
                     :
                     : "r"(v1)
                     : "memory");
    s1 = *(u32 *)((u8 *)p2 + 0x390); OPQ(s1);
    s0 = *(u32 *)((u8 *)t5 + 0x38); OPQ(s0);
    t7 = *(u32 *)((u8 *)t5 + 0x3C); OPQ(t7);
    t6 = *(u32 *)((u8 *)p2 + 0x394); OPQ(t6);
    OP_VECTOR_RECIPROCAL_LENGTH(28, 1);
    __asm__ volatile("vsub.xyzw $vf2, $vf0, $vf0");
    OP_SCALE_DIRECTION(12, 28);
    OP_VECTOR_RECIPROCAL_LENGTH(29, 1);
    __asm__ volatile("vsub.xyzw $vf2, $vf0, $vf0");
    OP_SCALE_DIRECTION(13, 29);
    OP_VECTOR_RECIPROCAL_LENGTH(30, 1);
    __asm__ volatile("vsub.xyzw $vf2, $vf0, $vf0");
    OP_SCALE_DIRECTION(14, 30);
    v0 = *(u8 *)((u8 *)t5 + 0x4C); OPQ(v0);
    v1 = *(u8 *)((u8 *)t5 + 0x4D); OPQ(v1);
    __asm__ volatile("pextlw %0, %1, %2" : "=r"(v0) : "r"(v1), "r"(v0));
    v1 = (s32)0x3C000000; OPQ(v1);
    __asm__ volatile("qmtc2.ni %0, $vf15\n"
                     "qmtc2.ni %1, $vf1\n"
                     "vitof0.xyzw $vf15, $vf15\n"
                     "vmulx.xyzw $vf15, $vf15, $vf1x"
                     :
                     : "r"(v0), "r"(v1));
    t3 = (s32)0xFFFF0000; OPQ(t3);
    t3 = t3 >> 32; OPQ(t3); /* dsrl32 */
    t2 = 0x1; OPQ(t2);
    t2 = t2 << 32; OPQ(t2); /* dsll32 */
    t4 = *(u16 *)(p0 + 0x12); OPQ(t4);
L_002D1914:
    if ((s32)t4 <= 0) {
        goto L_002D1AA4;
    }
    __asm__ volatile("addi     %0, %0, -0x1\n"
                     "lqc2     $vf1, 0x0(%8)\n"
                     "vmulax.xyzw ACC, $vf28, $vf1x\n"
                     "vmadday.xyzw ACC, $vf29, $vf1y\n"
                     "vmaddaz.xyzw ACC, $vf30, $vf1z\n"
                     "vmaddw.xyzw $vf2, $vf31, $vf1w\n"
                     "vsub.xyz $vf8, $vf24, $vf2\n"
                     "vsub.xyz $vf9, $vf25, $vf2\n"
                     "vsub.xyz $vf10, $vf26, $vf2\n"
                     "vsub.xyz $vf11, $vf27, $vf2\n"
                     "vmul.xyz $vf4, $vf8, $vf8\n"
                     "vmul.xyz $vf5, $vf9, $vf9\n"
                     "vmul.xyz $vf6, $vf10, $vf10\n"
                     "vmul.xyz $vf7, $vf11, $vf11\n"
                     "vaddy.x  $vf4, $vf4, $vf4y\n"
                     "vaddy.x  $vf5, $vf5, $vf5y\n"
                     "vaddy.x  $vf6, $vf6, $vf6y\n"
                     "vaddy.x  $vf7, $vf7, $vf7y\n"
                     "vaddz.x  $vf4, $vf4, $vf4z\n"
                     "vaddz.x  $vf5, $vf5, $vf5z\n"
                     "vaddz.x  $vf6, $vf6, $vf6z\n"
                     "vaddz.x  $vf7, $vf7, $vf7z\n"
                     "vsub.xyzw $vf3, $vf3, $vf3\n"
                     "vdiv     Q, $vf0w, $vf4x\n"
                     "vmulw.xyz $vf8, $vf8, $vf24w\n"
                     "vwaitq\n"
                     "vmulq.xyz $vf8, $vf8, Q\n"
                     "vdiv     Q, $vf0w, $vf5x\n"
                     "vmulw.xyz $vf9, $vf9, $vf25w\n"
                     "vwaitq\n"
                     "vmulq.xyz $vf9, $vf9, Q\n"
                     "vdiv     Q, $vf0w, $vf6x\n"
                     "vmulw.xyz $vf10, $vf10, $vf26w\n"
                     "vwaitq\n"
                     "vmulq.xyz $vf10, $vf10, Q\n"
                     "vdiv     Q, $vf0w, $vf7x\n"
                     "vmulw.xyz $vf11, $vf11, $vf27w\n"
                     "vwaitq\n"
                     "vmulq.xyz $vf11, $vf11, Q\n"
                     "vmove.w  $vf8, $vf3\n"
                     "vmove.w  $vf9, $vf3\n"
                     "vmove.w  $vf10, $vf3\n"
                     "vmove.w  $vf11, $vf3\n"
                     "qmfc2.ni %1, $vf8\n"
                     "qmfc2.ni %2, $vf9\n"
                     "qmfc2.ni %3, $vf10\n"
                     "qmfc2.ni %4, $vf11\n"
                     "pextlw   %5, %2, %1\n"
                     "pextuw   %6, %2, %1\n"
                     "pextlw   %7, %4, %3"
                     : "+r"(t4), "=r"(v0), "=r"(v1), "=r"(a0), "=r"(a1), "=r"(a2), "=r"(a3), "=r"(t0)
                     : "r"(s0)
                     : "memory");
    __asm__ volatile("pextuw   %0, %3, %4\n"
                     "pcpyld   %1, %5, %6\n"
                     "pcpyud   %2, %6, %5"
                     : "=&r"(t1), "=&r"(v0), "=r"(v1)
                     : "r"(a1), "r"(a0), "r"(t0), "r"(a2));
    __asm__ volatile("pcpyld   %0, %2, %3\n"
                     "pcpyud   %1, %3, %2\n"
                     "qmtc2.ni %4, $vf8\n"
                     "qmtc2.ni %5, $vf9\n"
                     "qmtc2.ni %0, $vf10\n"
                     "qmtc2.ni %1, $vf11\n"
                     "vmulax.xyzw ACC, $vf8, $vf12x\n"
                     "vmadday.xyzw ACC, $vf9, $vf12y\n"
                     "vmaddz.xyzw $vf4, $vf10, $vf12z\n"
                     "vmulax.xyzw ACC, $vf8, $vf13x\n"
                     "vmadday.xyzw ACC, $vf9, $vf13y\n"
                     "vmaddz.xyzw $vf5, $vf10, $vf13z\n"
                     "vmulax.xyzw ACC, $vf8, $vf14x\n"
                     "vmadday.xyzw ACC, $vf9, $vf14y\n"
                     "vmaddz.xyzw $vf6, $vf10, $vf14z\n"
                     "vmulax.xyzw ACC, $vf16, $vf1x\n"
                     "vmadday.xyzw ACC, $vf17, $vf1y\n"
                     "vmaddaz.xyzw ACC, $vf18, $vf1z\n"
                     "vmaddw.xyzw $vf2, $vf19, $vf1w\n"
                     "vdiv     Q, $vf0w, $vf2w\n"
                     "vwaitq\n"
                     "vmulq.xyz $vf2, $vf2, Q\n"
                     "vmulq.w  $vf2, $vf0, Q\n"
                     "sqc2     $vf2, 0x0(%6)\n"
                     "lqc2     $vf1, 0x0(%7)\n"
                     "vmove.w  $vf1, $vf0\n"
                     "vsub.xyzw $vf3, $vf3, $vf3\n"
                     "vmulax.xyzw ACC, $vf4, $vf1x\n"
                     "vmadday.xyzw ACC, $vf5, $vf1y\n"
                     "vmaddaz.xyzw ACC, $vf6, $vf1z\n"
                     "vmaddw.xyzw $vf1, $vf11, $vf1w\n"
                     "vmax.xyzw $vf1, $vf1, $vf3\n"
                     "vmulax.xyzw ACC, $vf20, $vf1x\n"
                     "vmadday.xyzw ACC, $vf21, $vf1y\n"
                     "vmaddaz.xyzw ACC, $vf22, $vf1z\n"
                     "vmaddw.xyzw $vf1, $vf23, $vf1w\n"
                     "vmax.xyzw $vf1, $vf1, $vf3\n"
                     "vmuly.xyzw $vf1, $vf1, $vf15y\n"
                     "vaddx.xyzw $vf1, $vf1, $vf15x\n"
                     "sqc2     $vf1, 0x0(%8)"
                     : "=&r"(a0), "=&r"(a1)
                     : "r"(t1), "r"(a3), "r"(v0), "r"(v1), "r"(t6), "r"(t7), "r"(s1)
                     : "memory");
    s0 += 0x10; OPQ(s0);
    t6 += 0x10; OPQ(t6);
    t7 += 0x10; OPQ(t7);
    s1 += 0x10; /* delay slot */
    goto L_002D1914;
L_002D1AA4:
    ORD(v0); /* DEBT(FAKE): keeps the epilogue out of the loop branch delay slot */
}
#undef ORD
#undef OPQ


#include "vu0.h"

void func_002DCEC8(void *a, void *b);
void op_unit_m_scale(void *m, float a);
void func_002B56D8(void *a, void *b, void *c);

/* DEBT(ORDER): empty asm statements that keep the original instruction order (ORD) and hide a register's value from
 * the optimizer (OPQ); they emit no code */
#define ORD(x) __asm__ volatile("" : : "r"(x))
#define OPQ(x) __asm__ volatile("" : "+r"(x))

/* DEBT(FAKE): This C reconstruction reproduces handwritten assembly for explicit nop padding. */
void func_002D1AB8(u8 *p0, u8 *p1, u8 *p2, u8 *p3, int p4, u32 p5, u32 p6)
{
    /* DEBT(REG): the second half is one asm block in the original, working in fixed registers; every register it
     * names is pinned */
    register int zero __asm__("$0");
    u64 v0;
    register u64 v1 __asm__("$3");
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
    register u32 s1 __asm__("$17");
    float f;

    {
        /* DEBT(REG)/DEBT(ORDER): the second argument is loaded first and the matrix pointer is formed last (in the
         * delay slot); the empty asm statements keep that order and the prologue order */
        void *a1;
        __asm__ volatile("");
        a1 = *(void **)(p1 + 0x2C);
        s0 = (u32)p3 + 0x40;
        func_002DCEC8(p3, a1);
    }
    func_002DCEC8(p3 + 0x10, *(u8 **)(p1 + 0x2C) + 0x10);
    func_002DCEC8(p3 + 0x20, *(u8 **)(p1 + 0x2C) + 0x20);
    op_unit_m_scale((void *)s0, (float)p4 * 0.000244140625f);
    func_002B56D8((void *)s0, p3, (void *)s0);
    __asm__ volatile(""); /* DEBT(ORDER): the copy below stays after the calls */
    /* DEBT(REG): the asm block of the original works on its own copy of these arguments */
    s1 = (u32)p3;
    f = 1048576.0f;
    __asm__ volatile("" : "+f"(f));
    s0 = 0x70003F00; OPQ(s0);
    *(float *)((u8 *)s1 + 0x70) = f;
    *(float *)((u8 *)s1 + 0x74) = f;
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
    v0 = (s32)0x40400000; OPQ(v0);
    v1 = (s32)0x3F000000; OPQ(v1);
    __asm__ volatile("pextlw %0, %1, %2" : "=r"(v0) : "r"(v1), "r"(v0));
    __asm__ volatile("qmtc2.ni %0, $vf18" : : "r"(v0));
    __asm__ volatile("pextlw %0, %1, %2" : "=r"(v0) : "r"(p6), "r"(p5));
    __asm__ volatile("qmtc2.ni %0, $vf19" : : "r"(v0));
    __asm__ volatile("vitof0.xyzw $vf19, $vf19");
    __asm__ volatile("pcpyld %0, %1, %2" : "=r"(t6) : "r"(p6), "r"(p5));
    ORD(p2);
    v0 = 0x1000; OPQ(v0);
    __asm__ volatile("pextlw %0, %1, %2" : "=r"(v0) : "r"(v0), "r"(v0));
    __asm__ volatile("pextlw %0, %1, %2" : "=r"(v0) : "r"(v0), "r"(v0));
    __asm__ volatile("pdivw %0, %1" : : "r"(v0), "r"(t6));
    __asm__ volatile("pmflo %0" : "=r"(t7));
    t1 = *(u32 *)(p1 + 0x38); OPQ(t1);
    t3 = *(u32 *)(p1 + 0x3C); OPQ(t3);
    t4 = *(u32 *)(p0 + 0x1C); OPQ(t4);
    if (t4 == 0) {
        goto L_002D1C9C;
    }
    __asm__ volatile("add %0, %1, %2" : "=r"(t4) : "r"(t4), "r"(p0));
    t4 += 0x10; OPQ(t4);
    t0 = *(u16 *)(p0 + 0x12); OPQ(t0);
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
    v1 = v1 << 32; OPQ(v1); /* dsll32 */
    v0 = (s64)v0 >> 32; OPQ(v0); /* dsra32 */
    v1 = (s64)v1 >> 32; OPQ(v1); /* dsra32 */
    __asm__ volatile("pcpyld %0, %1, %2" : "=r"(v0) : "r"(v1), "r"(v0));
    __asm__ volatile("pdivw %0, %1" : : "r"(v0), "r"(t6));
    __asm__ volatile("pmfhi %0" : "=r"(t5));
    __asm__ volatile("pmultw %0, %1, %2" : "=r"(t5) : "r"(t5), "r"(t7));
    __asm__ volatile("pmflo %0" : "=r"(t5));
    __asm__ volatile("pexcw %0, %1" : "=r"(t5) : "r"(t5));
    t2 = *(u16 *)((u8 *)t4 + 0x0); OPQ(t2);
    t4 += 0x2; /* delay slot */
    if (t2 == 0) {
        goto L_002D1C90;
    }
L_002D1C44:
    v0 = *(u16 *)((u8 *)t4 + 0x0); OPQ(v0);
    v0 = v0 << 4; OPQ(v0); /* dsll */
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
    t0 = *(u16 *)(p0 + 0x12); OPQ(t0);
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
    v1 = v1 << 32; OPQ(v1); /* dsll32 */
    v0 = (s64)v0 >> 32; OPQ(v0); /* dsra32 */
    v1 = (s64)v1 >> 32; OPQ(v1); /* dsra32 */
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
    s1 += 0x10; OPQ(s1);
    t1 += 0x10; OPQ(t1);
    t3 += 0x10; /* delay slot */
    /* DEBT(FAKE): the original has an unreachable nop after this loop's closing `b`; branching on $zero == 0 gives
     * the same `beq $0, $0` encoding and keeps the nop reachable for the compiler */
    if (zero == 0) {
        goto L_002D1CA0;
    }
    __asm__ volatile("nop");
L_002D1D38:
    ORD(v0); /* DEBT(FAKE): keeps the epilogue out of the loop branch delay slots */
}
#undef ORD
#undef OPQ

