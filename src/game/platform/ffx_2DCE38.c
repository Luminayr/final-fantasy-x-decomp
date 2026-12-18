/* tu_351 0x2dce38-0x2ddb48: low; ~FFXVu0InnerProduct (config/tu_map.tsv) */
#include "common.h"
#include "vu0.h"
#include "ffx/platform_cd.h"
#include "ffx/op_trail.h"
#include "ffx/platform_libc_ext.h"

void func_002DCE38(void *dst, const void *left, const void *right)
{
    register int columns __asm__("$7"); /* DEBT(REG): columns in $7 holds the number of matrix columns remaining to transform. */
    register int zero __asm__("$0"); /* DEBT(REG): zero in $0 holds the architectural zero used by the counted loop branch. */

    __asm__ volatile("lqc2     $vf4, 0(%1)\n"
                     "lqc2     $vf5, 0x10(%1)\n"
                     "lqc2     $vf6, 0x20(%1)\n"
                     "lqc2     $vf7, 0x30(%1)\n"
                     "addiu    %0, $0, 4"
                     : "=r"(columns)
                     : "r"(left)
                     : "memory");
    do {
        __asm__ volatile("lqc2 $vf8, 0(%0)" : : "r"(right) : "memory");
        __asm__ volatile("vmulax.xyzw ACC, $vf4, $vf8x");
        __asm__ volatile("vmadday.xyzw ACC, $vf5, $vf8y");
        __asm__ volatile("vmaddaz.xyzw ACC, $vf6, $vf8z");
        __asm__ volatile("vmaddw.xyzw $vf9, $vf7, $vf8w");
        __asm__ volatile("sqc2 $vf9, 0(%0)" : : "r"(dst) : "memory");
        __asm__ volatile("addi %0, %0, -1" : "+r"(columns));
        __asm__ volatile("addi %0, %0, 16" : "+r"(right));
        __asm__ volatile("addi %0, %0, 16" : "+r"(dst));
    } while (zero != columns);
}

void func_002DCE80(void *dst, const void *lhs, const void *rhs)
{
    __asm__ volatile("lqc2     $vf4, 0(%0)\n"
                     "lqc2     $vf5, 0(%1)\n"
                     "vopmula.xyz ACC, $vf4, $vf5\n"
                     "vopmsub.xyz $vf6, $vf5, $vf4\n"
                     "vsub.w   $vf6, $vf6, $vf6\n"
                     "sqc2     $vf6, 0(%2)"
                     :
                     : "r"(lhs), "r"(rhs), "r"(dst)
                     : "memory");
}

/* dot product of the xyz of two vectors */
float func_002DCEA0(const void *lhs, const void *rhs)
{
    float r;

    __asm__ volatile("lqc2 $vf4, 0(%0)" : : "r"(lhs) : "memory");
    __asm__ volatile("lqc2 $vf5, 0(%0)" : : "r"(rhs) : "memory");
    __asm__ volatile("vmul.xyz $vf5, $vf4, $vf5");
    __asm__ volatile("vaddy.x $vf5, $vf5, $vf5y");
    __asm__ volatile("vaddz.x $vf5, $vf5, $vf5z");
    __asm__ volatile("qmfc2.ni %0, $vf5" : "=r"(r));
    __asm__ volatile("nop");
    return r;
}

void func_002DCEC8(void *dst, void *src)
{
    __asm__ volatile("lqc2     $vf4, 0(%0)\n"
                     "vmul.xyz $vf5, $vf4, $vf4\n"
                     "vaddy.x  $vf5, $vf5, $vf5y\n"
                     "vaddz.x  $vf5, $vf5, $vf5z\n"
                     "vsqrt    Q, $vf5x\n"
                     "vwaitq\n"
                     "vaddq.x  $vf5, $vf0, Q\n"
                     "vdiv     Q, $vf0w, $vf5x\n"
                     "vsub.xyzw $vf6, $vf0, $vf0\n"
                     "vwaitq\n"
                     "vmulq.xyz $vf6, $vf4, Q\n"
                     "sqc2     $vf6, 0(%1)"
                     :
                     : "r"(src), "r"(dst)
                     : "memory");
}

void func_002DCF00(volatile u_long128 *dst, const volatile u_long128 *src)
{
    register u_long128 row0 __asm__("$8"); /* DEBT(REG): row0 in $8 holds an input quadword for the packed transpose. */
    register u_long128 row1 __asm__("$9"); /* DEBT(REG): row1 in $9 holds an input quadword for the packed transpose. */
    register u_long128 row2 __asm__("$10"); /* DEBT(REG): row2 in $10 holds an input quadword for the packed transpose. */
    register u_long128 row3 __asm__("$11"); /* DEBT(REG): row3 in $11 holds an input quadword for the packed transpose. */
    register u_long128 lo01 __asm__("$12"); /* DEBT(REG): lo01 in $12 holds the interleaved pair of input rows used to assemble the transposed columns. */
    register u_long128 hi01 __asm__("$13"); /* DEBT(REG): hi01 in $13 holds the interleaved pair of input rows used to assemble the transposed columns. */
    register u_long128 lo23 __asm__("$14"); /* DEBT(REG): lo23 in $14 holds the interleaved pair of input rows used to assemble the transposed columns. */
    register u_long128 hi23 __asm__("$15"); /* DEBT(REG): hi23 in $15 holds the interleaved pair of input rows used to assemble the transposed columns. */

    row0 = src[0];
    row1 = src[1];
    row2 = src[2];
    row3 = src[3];
    __asm__ volatile("pextlw   %0, %4, %5\n"
                     "pextuw   %1, %4, %5\n"
                     "pextlw   %2, %6, %7\n"
                     "pextuw   %3, %6, %7"
                     : "=&r"(lo01), "=&r"(hi01), "=&r"(lo23), "=r"(hi23)
                     : "r"(row1), "r"(row0), "r"(row3), "r"(row2));
    __asm__ volatile("pcpyld   %0, %4, %5\n"
                     "pcpyud   %1, %5, %4\n"
                     "pcpyld   %2, %6, %7\n"
                     "pcpyud   %3, %7, %6"
                     : "=&r"(row0), "=&r"(row1), "=&r"(row2), "=r"(row3)
                     : "r"(lo23), "r"(lo01), "r"(hi23), "r"(hi01));
    dst[0] = row0;
    dst[1] = row1;
    dst[2] = row2;
    dst[3] = row3;
}

void func_002DCF48(u_long128 *dst, const u_long128 *src)
{
    register u_long128 row0 __asm__("$8"); /* DEBT(REG): row0 in $8 holds an input quadword for the packed transpose. */
    register u_long128 row1 __asm__("$9"); /* DEBT(REG): row1 in $9 holds an input quadword for the packed transpose. */
    register u_long128 row2 __asm__("$10"); /* DEBT(REG): row2 in $10 holds an input quadword for the packed transpose. */
    register u_long128 row3 __asm__("$11"); /* DEBT(REG): row3 in $11 holds an input quadword for the packed transpose. */
    register u_long128 lo01 __asm__("$12"); /* DEBT(REG): lo01 in $12 holds the interleaved pair of input rows used to assemble the transposed columns. */
    register u_long128 hi01 __asm__("$13"); /* DEBT(REG): hi01 in $13 holds the interleaved pair of input rows used to assemble the transposed columns. */
    register u_long128 lo23 __asm__("$14"); /* DEBT(REG): lo23 in $14 holds the interleaved pair of input rows used to assemble the transposed columns. */
    register u_long128 hi23 __asm__("$15"); /* DEBT(REG): hi23 in $15 holds the interleaved pair of input rows used to assemble the transposed columns. */

    row0 = src[0];
    row1 = src[1];
    row2 = src[2];
    __asm__ volatile("lqc2     $vf4, 0x30(%5)\n"
                     "vmove.xyzw $vf5, $vf4\n"
                     "vsub.xyz $vf4, $vf4, $vf4\n"
                     "vmove.xyzw $vf9, $vf4\n"
                     "qmfc2.ni %0, $vf4\n"
                     "pextlw   %1, %6, %7\n"
                     "pextuw   %2, %6, %7\n"
                     "pextlw   %3, %0, %8\n"
                     "pextuw   %4, %0, %8"
                     : "=&r"(row3), "=&r"(lo01), "=&r"(hi01), "=&r"(lo23), "=r"(hi23)
                     : "r"(src), "r"(row1), "r"(row0), "r"(row2)
                     : "memory");
    __asm__ volatile("pcpyld   %0, %3, %4\n"
                     "pcpyud   %1, %4, %3\n"
                     "pcpyld   %2, %5, %6\n"
                     "qmtc2.ni %0, $vf6\n"
                     "qmtc2.ni %1, $vf7\n"
                     "qmtc2.ni %2, $vf8\n"
                     "vmulax.xyz ACC, $vf6, $vf5x\n"
                     "vmadday.xyz ACC, $vf7, $vf5y\n"
                     "vmaddz.xyz $vf4, $vf8, $vf5z\n"
                     "vsub.xyz $vf4, $vf9, $vf4"
                     : "=&r"(row0), "=&r"(row1), "=r"(row2)
                     : "r"(lo23), "r"(lo01), "r"(hi23), "r"(hi01));
    dst[0] = row0;
    dst[1] = row1;
    dst[2] = row2;
    __asm__ volatile("sqc2 $vf4, 0x30(%0)" : : "r"(dst) : "memory");
}

void func_002DCFB8(void *dst, const void *src, float divisor)
{
    register int divisorBits __asm__("$8"); /* DEBT(REG): divisorBits in $8 holds the scalar bit pattern crossing between the host and vector arithmetic registers. */

    __asm__ volatile("lqc2     $vf4, 0(%1)\n"
                     "mfc1     %0, %2\n"
                     "qmtc2.ni %0, $vf5\n"
                     "vdiv     Q, $vf0w, $vf5x\n"
                     "vwaitq\n"
                     "vmulq.xyzw $vf4, $vf4, Q\n"
                     "sqc2     $vf4, 0(%3)"
                     : "=&r"(divisorBits)
                     : "r"(src), "f"(divisor), "r"(dst)
                     : "memory");
}

void func_002DCFD8(void *dst, const void *src, float divisor)
{
    register int divisorBits __asm__("$8"); /* DEBT(REG): divisorBits in $8 holds the scalar bit pattern crossing between the host and vector arithmetic registers. */

    __asm__ volatile("lqc2     $vf4, 0(%1)\n"
                     "mfc1     %0, %2\n"
                     "qmtc2.ni %0, $vf5\n"
                     "vdiv     Q, $vf0w, $vf5x\n"
                     "vwaitq\n"
                     "vmulq.xyz $vf4, $vf4, Q\n"
                     "sqc2     $vf4, 0(%3)"
                     : "=&r"(divisorBits)
                     : "r"(src), "f"(divisor), "r"(dst)
                     : "memory");
}

void func_002DCFF8(void *dst, const void *lhs, const void *rhs, float weight)
{
    register int weightBits __asm__("$8"); /* DEBT(REG): weightBits in $8 holds the scalar bit pattern crossing between the host and vector arithmetic registers. */

    __asm__ volatile("lqc2     $vf4, 0(%1)\n"
                     "lqc2     $vf5, 0(%2)\n"
                     "mfc1     %0, %3\n"
                     "qmtc2.ni %0, $vf6\n"
                     "vaddw.x  $vf7, $vf0, $vf0w\n"
                     "vsub.x   $vf8, $vf7, $vf6\n"
                     "vmulax.xyzw ACC, $vf4, $vf6x\n"
                     "vmaddx.xyzw $vf9, $vf5, $vf8x\n"
                     "sqc2     $vf9, 0(%4)"
                     : "=&r"(weightBits)
                     : "r"(lhs), "r"(rhs), "f"(weight), "r"(dst)
                     : "memory");
}

void func_002DD020(Vec4 *dst, const Vec4 *lhs, const Vec4 *rhs)
{
    __asm__ volatile("lqc2     $vf4, 0(%0)\n"
                     "lqc2     $vf5, 0(%1)\n"
                     "vadd.xyzw $vf6, $vf4, $vf5\n"
                     "sqc2     $vf6, 0(%2)"
                     :
                     : "r"(lhs), "r"(rhs), "r"(dst)
                     : "memory");
}

void func_002DD038(Vec4 *dst, Vec4 *lhs, Vec4 *rhs)
{
    __asm__ volatile("lqc2     $vf4, 0(%0)\n"
                     "lqc2     $vf5, 0(%1)\n"
                     "vsub.xyzw $vf6, $vf4, $vf5\n"
                     "sqc2     $vf6, 0(%2)"
                     :
                     : "r"(lhs), "r"(rhs), "r"(dst)
                     : "memory");
}

void func_002DD050(Vec4 *dst, const Vec4 *lhs, const Vec4 *rhs)
{
    __asm__ volatile("lqc2     $vf4, 0(%0)\n"
                     "lqc2     $vf5, 0(%1)\n"
                     "vmul.xyzw $vf6, $vf4, $vf5\n"
                     "sqc2     $vf6, 0(%2)"
                     :
                     : "r"(lhs), "r"(rhs), "r"(dst)
                     : "memory");
}

void func_002DD068(void *dst, void *src, float scale)
{
    register int scaleBits __asm__("$8"); /* DEBT(REG): scaleBits in $8 holds the scalar bit pattern crossing between the host and vector arithmetic registers. */

    __asm__ volatile("lqc2     $vf4, 0(%1)\n"
                     "mfc1     %0, %2\n"
                     "qmtc2.ni %0, $vf5\n"
                     "vmulx.xyzw $vf6, $vf4, $vf5x\n"
                     "sqc2     $vf6, 0(%3)"
                     : "=&r"(scaleBits)
                     : "r"(src), "f"(scale), "r"(dst)
                     : "memory");
}

void func_002DD080(Blk64 *dst, Blk64 *src, float *offset)
{
    register u_long128 row0 __asm__("$7"); /* DEBT(REG): row0 in $7 holds the source quadword until its matching destination row is stored. */
    register u_long128 row1 __asm__("$8"); /* DEBT(REG): row1 in $8 holds the source quadword until its matching destination row is stored. */
    register u_long128 row2 __asm__("$9"); /* DEBT(REG): row2 in $9 holds the source quadword until its matching destination row is stored. */

    __asm__ volatile("lqc2     $vf4, 0(%0)\n"
                     "lqc2     $vf5, 0x30(%1)"
                     :
                     : "r"(offset), "r"(src)
                     : "memory");
    row0 = ((const volatile u_long128 *)src)[0];
    row1 = ((const volatile u_long128 *)src)[1];
    row2 = ((const volatile u_long128 *)src)[2];
    __asm__ volatile("vadd.xyz $vf5, $vf5, $vf4");
    ((u_long128 *)dst)[0] = row0;
    ((u_long128 *)dst)[1] = row1;
    ((u_long128 *)dst)[2] = row2;
    __asm__ volatile("sqc2 $vf5, 0x30(%0)" : : "r"(dst) : "memory");
}

void func_002DD0B0(void *pa, void *pb)
{
    u_long128 *a = pa, *b = pb;
    register u_long128 t __asm__("$6") = *b;
    *a = t;
}

void func_002DD0C0(void *pa, void *pb)
{
    u_long128 *a = pa, *b = pb;
    register u_long128 t0 __asm__("$6");
    register u_long128 t1 __asm__("$7");
    register u_long128 t2 __asm__("$8");
    register u_long128 t3 __asm__("$9");
    t0 = b[0];
    t1 = b[1];
    t2 = b[2];
    t3 = b[3];
    a[0] = t0;
    a[1] = t1;
    a[2] = t2;
    __asm__("");
    a[3] = t3;
}

void func_002DD0E8(void *dst, const void *src)
{
    __asm__ volatile("lqc2     $vf4, 0(%0)\n"
                     "vftoi4.xyzw $vf5, $vf4\n"
                     "sqc2     $vf5, 0(%1)"
                     :
                     : "r"(src), "r"(dst)
                     : "memory");
}

void func_002DD0F8(void *dst, const void *src)
{
    __asm__ volatile("lqc2     $vf4, 0(%0)\n"
                     "vftoi0.xyzw $vf5, $vf4\n"
                     "sqc2     $vf5, 0(%1)"
                     :
                     : "r"(src), "r"(dst)
                     : "memory");
}

void func_002DD108(void *dst, const void *src)
{
    __asm__ volatile("lqc2     $vf4, 0(%0)\n"
                     "vitof4.xyzw $vf5, $vf4\n"
                     "sqc2     $vf5, 0(%1)"
                     :
                     : "r"(src), "r"(dst)
                     : "memory");
}

void func_002DD118(void *dst, const void *src)
{
    __asm__ volatile("lqc2     $vf4, 0(%0)\n"
                     "vitof0.xyzw $vf5, $vf4\n"
                     "sqc2     $vf5, 0(%1)"
                     :
                     : "r"(src), "r"(dst)
                     : "memory");
}

void func_002DD128(void *dst)
{
    __asm__ volatile("vsub.xyzw $vf4, $vf0, $vf0\n"
                     "vadd.w   $vf4, $vf4, $vf0\n"
                     "vmr32.xyzw $vf5, $vf4\n"
                     "vmr32.xyzw $vf6, $vf5\n"
                     "vmr32.xyzw $vf7, $vf6\n"
                     "sqc2     $vf4, 0x30(%0)\n"
                     "sqc2     $vf5, 0x20(%0)\n"
                     "sqc2     $vf6, 0x10(%0)\n"
                     "sqc2     $vf7, 0(%0)"
                     :
                     : "r"(dst)
                     : "memory");
}


void func_002DD150(int unused0, int unused1, int unused2, int negate);
INCLUDE_HASM("game/platform/ffx_2DCE38", func_002DD150);

INCLUDE_HASM("game/platform/ffx_2DCE38", func_002DD1C8);

INCLUDE_HASM("game/platform/ffx_2DCE38", func_002DD270);

INCLUDE_HASM("game/platform/ffx_2DCE38", func_002DD318);

void func_002DD3C0(void *m, void *src, float *v)
{
    func_002DD1C8(m, src, v[2]);
    func_002DD318(m, m, v[1]);
    func_002DD270(m, m, v[0]);
}

void func_002DD410(void *dst, const void *src, float lower, float upper)
{
    register int lowerBits __asm__("$8"); /* DEBT(REG): lowerBits in $8 holds the scalar bit pattern crossing between the host and vector arithmetic registers. */
    register int upperBits __asm__("$9"); /* DEBT(REG): upperBits in $9 holds the scalar bit pattern crossing between the host and vector arithmetic registers. */

    __asm__ volatile("mfc1     %0, %2\n"
                     "mfc1     %1, %3\n"
                     "lqc2     $vf6, 0(%4)\n"
                     "qmtc2.ni %0, $vf4\n"
                     "qmtc2.ni %1, $vf5\n"
                     "vmaxx.xyzw $vf6, $vf6, $vf4x\n"
                     "vminix.xyzw $vf6, $vf6, $vf5x\n"
                     "sqc2     $vf6, 0(%5)"
                     : "=&r"(lowerBits), "=&r"(upperBits)
                     : "f"(lower), "f"(upper), "r"(src), "r"(dst)
                     : "memory");
}

void func_002DD438(s32 arg0, float *arg1, void *arg2, s32 *arg3) {
    u8 sp[0x10];
    u8 sp10[0x10];
    u8 sp20[0x20];
    u8 sp40[0x10];

    func_002DD128(sp);
    func_002DCE80(sp40, arg3, arg2);
    func_002DCEC8(sp, sp40);
    func_002DCEC8(sp20, arg2);
    func_002DCE80(sp10, sp20, sp);
    func_002DD080((Blk64 *) sp, (Blk64 *) sp, arg1);
    func_002DCF48((u_long128 *)arg0, (const u_long128 *)sp);
}

void func_002DD4E8(float *m, void *r0, void *r1, void *r2)
{
    u8 sp[0x10];

    func_002DD068(sp, r0, -1.0f);
    func_002DCEC8(&m[0], sp);
    func_002DD068(sp, r1, -1.0f);
    func_002DCEC8(&m[4], sp);
    func_002DD068(sp, r2, -1.0f);
    func_002DCEC8(&m[8], sp);
    m[12] = m[13] = m[14] = 0.0f;
    m[15] = 1.0f;
    func_002DCF00((u_long128 *)m, (const u_long128 *)m);
}

void func_002DD5A8(Vec4 *m, void *r0, void *r1, void *r2, void *r3)
{
    func_002DD0B0(&m[0], r0);
    func_002DD0B0(&m[1], r1);
    func_002DD0B0(&m[2], r2);
    func_002DD0B0(&m[3], r3);
}

void func_002DD610(void *a, float f0, float f1, float f2, float f3, float f4, float f5, float f6, float f7, float f8)
{
    Vec4 *m = a;
    Vec4 sp[4];
    float f20 = (-f6 * f7 + f5 * f8) / (-f7 + f8);
    float f21 = f8 * f7 * (-f5 + f6) / (-f7 + f8);

    func_002DD128(m);
    m[0].x = f0;
    m[1].y = f0;
    m[2].z = 0.0f;
    m[2].w = m[3].z = 1.0f;
    m[3].w = 0.0f;
    func_002DD128(sp);
    sp[0].x = f1;
    sp[1].y = f2;
    sp[2].z = f21;
    sp[3].x = f3;
    sp[3].y = f4;
    sp[3].z = f20;
    func_002DCE38(m, sp, m);
}

void func_002DD718(float *out, float *p, float x, float y, float z, int flag)
{
    if (flag != 0) {
        float px = p[0];
        float py = p[1];
        float pz = p[2];
        float d = 1.0f - (x * px + y * py + z * pz);

        out[0] = x * px + d;
        out[4] = y * px;
        out[8] = z * px;
        out[12] = -px;
        out[1] = x * py;
        out[5] = y * py + d;
        out[9] = z * py;
        out[13] = -py;
        out[2] = x * pz;
        out[6] = y * pz;
        out[10] = z * pz + d;
        out[14] = -pz;
        out[3] = x;
        out[7] = y;
        out[11] = z;
        out[15] = d - 1.0f;
    } else {
        float px = p[0];
        float py = p[1];
        float pz = p[2];
        float dot = x * px + y * py + z * pz;
        float inv = -1.0f / dot;

        out[0] = inv * (x * px - dot);
        out[4] = inv * (y * px);
        out[8] = inv * (z * px);
        out[12] = inv * -px;
        out[1] = inv * (x * py);
        out[5] = inv * (y * py - dot);
        out[9] = inv * (z * py);
        out[13] = inv * -py;
        out[2] = inv * (x * pz);
        out[6] = inv * (y * pz);
        out[10] = inv * (z * pz - dot);
        out[14] = inv * -pz;
        out[3] = 0.0f;
        out[7] = 0.0f;
        out[11] = 0.0f;
        out[15] = inv * -dot;
    }
}

void func_002DD8A8(void *dst, const void *matrix, const void *src, int count, int integerDepth)
{
    register int zero __asm__("$0"); /* DEBT(REG): zero in $0 holds the architectural zero used by the counted loop branch. */

    __asm__ volatile("lqc2     $vf4, 0(%0)\n"
                     "lqc2     $vf5, 0x10(%0)\n"
                     "lqc2     $vf6, 0x20(%0)\n"
                     "lqc2     $vf7, 0x30(%0)"
                     :
                     : "r"(matrix)
                     : "memory");
    do {
        __asm__ volatile("lqc2     $vf8, 0(%0)\n"
                         "vmulax.xyzw ACC, $vf4, $vf8x\n"
                         "vmadday.xyzw ACC, $vf5, $vf8y\n"
                         "vmaddaz.xyzw ACC, $vf6, $vf8z\n"
                         "vmaddw.xyzw $vf9, $vf7, $vf8w\n"
                         "vdiv     Q, $vf0w, $vf9w\n"
                         "vwaitq\n"
                         "vmulq.xyz $vf9, $vf9, Q\n"
                         "vftoi4.xyzw $vf10, $vf9"
                         :
                         : "r"(src)
                         : "memory");
        if (integerDepth) {
            __asm__ volatile("vftoi0.zw $vf10, $vf9");
        }
        __asm__ volatile("sqc2     $vf10, 0(%3)\n"
                         "addi     %0, %0, -1\n"
                         "addi     %1, %1, 16\n"
                         "addi     %2, %2, 16"
                         : "+r"(count), "+r"(src), "+r"(dst)
                         : "r"(dst)
                         : "memory");
    } while (zero != count);
}

void func_002DD900(void *a, void *b, void *c, int flag)
{
    __asm__ volatile("lqc2     $vf4, 0x0(%0)\n"
                     "lqc2     $vf5, 0x10(%0)\n"
                     "lqc2     $vf6, 0x20(%0)\n"
                     "lqc2     $vf7, 0x30(%0)\n"
                     "lqc2     $vf8, 0x0(%1)\n"
                     "vmulax.xyzw ACC, $vf4, $vf8x\n"
                     "vmadday.xyzw ACC, $vf5, $vf8y\n"
                     "vmaddaz.xyzw ACC, $vf6, $vf8z\n"
                     "vmaddw.xyzw $vf9, $vf7, $vf8w\n"
                     "vdiv     Q, $vf0w, $vf9w\n"
                     "vwaitq\n"
                     "vmulq.xyz $vf9, $vf9, Q\n"
                     "vftoi4.xyzw $vf10, $vf9"
                     :
                     : "r"(b), "r"(c)
                     : "memory");
    if (flag) {
        __asm__ volatile("vftoi0.zw $vf10, $vf9");
    }
    __asm__ volatile("sqc2 $vf10, 0x0(%0)" : : "r"(a) : "memory");
}

void func_002DD948(void *dst, float *src)
{
    float *d = dst;

    d[0] = src[0];
    d[1] = src[1];
    d[2] = src[2];
}

void func_002DD968(void *dst, const void *lhs, const void *rhs, float weight)
{
    register int weightBits __asm__("$8"); /* DEBT(REG): weightBits in $8 holds the scalar bit pattern crossing between the host and vector arithmetic registers. */

    __asm__ volatile("lqc2     $vf4, 0(%1)\n"
                     "lqc2     $vf5, 0(%2)\n"
                     "mfc1     %0, %3\n"
                     "qmtc2.ni %0, $vf6\n"
                     "vmove.w  $vf9, $vf4\n"
                     "vaddw.x  $vf7, $vf0, $vf0w\n"
                     "vsub.x   $vf8, $vf7, $vf6\n"
                     "vmulax.xyz ACC, $vf4, $vf6x\n"
                     "vmaddx.xyz $vf9, $vf5, $vf8x\n"
                     "sqc2     $vf9, 0(%4)"
                     : "=&r"(weightBits)
                     : "r"(lhs), "r"(rhs), "f"(weight), "r"(dst)
                     : "memory");
}

void func_002DD998(void *dst, const void *src, float scale)
{
    register int scaleBits __asm__("$8"); /* DEBT(REG): scaleBits in $8 holds the scalar bit pattern crossing between the host and vector arithmetic registers. */

    __asm__ volatile("lqc2     $vf4, 0(%1)\n"
                     "mfc1     %0, %2\n"
                     "qmtc2.ni %0, $vf5\n"
                     "vmulx.xyz $vf4, $vf4, $vf5x\n"
                     "sqc2     $vf4, 0(%3)"
                     : "=&r"(scaleBits)
                     : "r"(src), "f"(scale), "r"(dst)
                     : "memory");
}

int func_002DD9B0(void *a)
{
    int r;
    u64 k;
    __asm__ volatile("vsub.xyzw $vf4, $vf0, $vf0");
    k = 0x4580000045800000UL;
    __asm__ volatile("lqc2 $vf7, 0x0(%0)" : : "r"(a) : "memory");
    __asm__ volatile("qmtc2.ni %0, $vf6" : : "r"(k));
    __asm__ volatile("ctc2.ni $0, $vi16");
    __asm__ volatile("vsub.xyw $vf5, $vf7, $vf4");
    __asm__ volatile("vsub.xy $vf5, $vf6, $vf7");
    __asm__ volatile("vnop");
    __asm__ volatile("vnop");
    __asm__ volatile("vnop");
    __asm__ volatile("vnop");
    __asm__ volatile("vnop");
    __asm__ volatile("cfc2.ni %0, $vi16" : "=r"(r));
    return r & 0xC0;
}

int func_002DD9F8(void *a, void *b, void *c)
{
    int r;
    u64 k;
    __asm__ volatile("vsub.xyzw $vf4, $vf0, $vf0");
    k = 0x4580000045800000UL;
    __asm__ volatile("lqc2 $vf6, 0x0(%0)" : : "r"(a) : "memory");
    __asm__ volatile("lqc2 $vf8, 0x0(%0)" : : "r"(b) : "memory");
    __asm__ volatile("lqc2 $vf9, 0x0(%0)" : : "r"(c) : "memory");
    __asm__ volatile("qmtc2.ni %0, $vf7" : : "r"(k));
    __asm__ volatile("ctc2.ni $0, $vi16");
    __asm__ volatile("vsub.xyw $vf5, $vf6, $vf4");
    __asm__ volatile("vsub.xy $vf5, $vf7, $vf6");
    __asm__ volatile("vsub.xyw $vf5, $vf8, $vf4");
    __asm__ volatile("vsub.xy $vf5, $vf7, $vf8");
    __asm__ volatile("vsub.xyw $vf5, $vf9, $vf4");
    __asm__ volatile("vsub.xy $vf5, $vf7, $vf9");
    __asm__ volatile("vnop");
    __asm__ volatile("vnop");
    __asm__ volatile("vnop");
    __asm__ volatile("vnop");
    __asm__ volatile("vnop");
    __asm__ volatile("cfc2.ni %0, $vi16" : "=r"(r));
    return r & 0xC0;
}

int func_002DDA58(const void *lower, const void *upper, const void *matrix, const void *vertices, int count)
{
    register int zero __asm__("$0"); /* DEBT(REG): zero in $0 holds the architectural zero used by the counted loop branch. */
    int flags;

    __asm__ volatile("lqc2     $vf8, 0(%0)\n"
                     "lqc2     $vf4, 0(%1)\n"
                     "lqc2     $vf5, 0x10(%1)\n"
                     "lqc2     $vf6, 0x20(%1)\n"
                     "lqc2     $vf7, 0x30(%1)\n"
                     "lqc2     $vf9, 0(%2)\n"
                     "lqc2     $vf10, 0(%3)\n"
                     "lqc2     $vf11, 0(%2)\n"
                     "lqc2     $vf12, 0(%3)"
                     :
                     : "r"(vertices), "r"(matrix), "r"(lower), "r"(upper)
                     : "memory");
    do {
        __asm__ volatile("vmulax.xyzw ACC, $vf4, $vf8x\n"
                         "vmadday.xyzw ACC, $vf5, $vf8y\n"
                         "vmaddaz.xyzw ACC, $vf6, $vf8z\n"
                         "vmaddw.xyzw $vf8, $vf7, $vf8w\n"
                         "vmulw.xyz $vf11, $vf9, $vf8w\n"
                         "vmulw.xyz $vf12, $vf10, $vf8w\n"
                         "vnop\n"
                         "vnop\n"
                         "ctc2.ni  $0, $vi16\n"
                         "vsub.xyw $vf11, $vf8, $vf11\n"
                         "vsub.xyw $vf12, $vf12, $vf8\n"
                         "vmove.w  $vf11, $vf9\n"
                         "vmove.w  $vf12, $vf10\n"
                         "vnop\n"
                         "addi     %0, %0, 16\n"
                         "lqc2     $vf8, 0(%0)\n"
                         "addi     %1, %1, -1\n"
                         "cfc2.ni  %2, $vi16"
                         : "+r"(vertices), "+r"(count), "=r"(flags)
                         : 
                         : "memory");
        flags &= 0xC0;
        if (!flags) {
            goto done; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
    } while (zero != count);
    __asm__ volatile("addi %0, $0, 1" : "=r"(flags));
done:
    return flags;
}

extern u_long128 _ffx_D_00566310[2] __asm__("D_00566310");

void func_002DDAE8(void)
{
    register u32 t0 __asm__("$8");

    *(volatile u32 *)0x10003830 = 0; /* volatile: VIF0_MARK (HW MMIO) */
    *(volatile u32 *)0x10003820 = 0; /* volatile: VIF0_ERR (HW MMIO) */
    *(volatile u32 *)0x10003810 = 1; /* volatile: VIF0_FBRST (HW MMIO) */
    __asm__ volatile("cfc2.ni %0, $vi28" : "=r"(t0));
    t0 |= 2;
    __asm__ volatile("ctc2.ni %0, $vi28" : : "r"(t0));
    SYNC_P();
    *(volatile u_long128 *)0x10004000 = _ffx_D_00566310[0]; /* volatile: VIF0_FIFO (HW MMIO) */
    *(u_long128 *)0x10004000 = _ffx_D_00566310[1];
}
