/* tu_292 0x26bde0-0x26cce0: low; ~ppp (config/tu_map.tsv) */
#include "common.h"
#include "ffx/w9.h"
#include "ffx/r6.h"
#include "ffx/w8.h"
#include "ffx/q6.h"
#include "ffx/t6.h"
#include "ffx/u4.h"
#include "ffx/v6.h"

#include "vu0.h"

extern float eff_sin_t[];

/* eff_sin_t: 4096-entry sine table indexed by a 16-bit angle (0x10000 = full turn) */
#define EFF_SIN(a) eff_sin_t[((u32)(a) >> 4) & 0xFFF]
#define EFF_COS(a) eff_sin_t[((u32)((a) + 0x4000) >> 4) & 0xFFF]

void func_0026BDE0(void *dst, u32 rot) {
    float (*m)[4] = dst;
    float temp_f2;
    float temp_f3;

    temp_f3 = EFF_SIN(rot);
    temp_f2 = EFF_COS(rot);
    MMI_SQ_ZERO(0, m);
    MMI_SQ_ZERO(0x10, m);
    MMI_SQ_ZERO(0x20, m);
    MMI_SQ_ZERO(0x30, m);
    m[0][0] = 1.0f;
    m[1][1] = temp_f2;
    m[1][2] = temp_f3;
    m[2][2] = temp_f2;
    m[3][3] = 1.0f;
    m[2][1] = (float)-temp_f3;
}

/* DEBT(FAKE) */
void func_0026BE48(void *dst, u32 rot) {
    float (*m)[4] = dst;
    float temp_f3;
    register float temp_f0 __asm__("$f0");

    temp_f0 = EFF_SIN(rot);
    temp_f3 = EFF_COS(rot);
    MMI_SQ_ZERO(0, m);
    MMI_SQ_ZERO(0x10, m);
    MMI_SQ_ZERO(0x20, m);
    MMI_SQ_ZERO(0x30, m);
    m[0][0] = temp_f3;
    m[0][2] = (float)-temp_f0;
    m[1][1] = 1.0f;
    m[2][0] = temp_f0;
    m[2][2] = temp_f3;
    m[3][3] = 1.0f;
}

void func_0026BEB0(void *dst, u32 rot) {
    float (*m)[4] = dst;
    float temp_f2;
    float temp_f3;

    temp_f3 = EFF_SIN(rot);
    temp_f2 = EFF_COS(rot);
    MMI_SQ_ZERO(0, m);
    MMI_SQ_ZERO(0x10, m);
    MMI_SQ_ZERO(0x20, m);
    MMI_SQ_ZERO(0x30, m);
    m[0][0] = temp_f2;
    m[0][1] = temp_f3;
    m[2][2] = 1.0f;
    m[1][1] = temp_f2;
    m[3][3] = 1.0f;
    m[1][0] = (float)-temp_f3;
}

/* DEBT(FAKE) */
void pppGetRotMatrixXYZ(void *arg0, s32 *arg1) {
    u_long128 sp0[4];
    u_long128 sp40[4];
    u_long128 sp80[4];
    u_long128 spC0[4];
    register void *s0 __asm__("$16");
    s32 *s1;
    void *s2;

    s1 = arg1;
    func_0026BEB0(sp0, s1[2]);
    s0 = sp40;
    func_0026BE48(s0, s1[1]);
    s2 = sp80;
    VU0_LQC2(28, 0x0, sp0);
    VU0_LQC2(29, 0x10, sp0);
    VU0_LQC2(30, 0x20, sp0);
    VU0_LQC2(31, 0x30, sp0);
    VU0_LQC2(24, 0x0, s0);
    VU0_LQC2(25, 0x10, s0);
    VU0_LQC2(26, 0x20, s0);
    VU0_LQC2(27, 0x30, s0);
    VU0_OP("vmulax.xyzw ACC, $vf28, $vf24x");
    VU0_OP("vmadday.xyzw ACC, $vf29, $vf24y");
    VU0_OP("vmaddaz.xyzw ACC, $vf30, $vf24z");
    VU0_OP("vmaddw.xyzw $vf24, $vf31, $vf24w");
    VU0_OP("vmulax.xyzw ACC, $vf28, $vf25x");
    VU0_OP("vmadday.xyzw ACC, $vf29, $vf25y");
    VU0_OP("vmaddaz.xyzw ACC, $vf30, $vf25z");
    VU0_OP("vmaddw.xyzw $vf25, $vf31, $vf25w");
    VU0_OP("vmulax.xyzw ACC, $vf28, $vf26x");
    VU0_OP("vmadday.xyzw ACC, $vf29, $vf26y");
    VU0_OP("vmaddaz.xyzw ACC, $vf30, $vf26z");
    VU0_OP("vmaddw.xyzw $vf26, $vf31, $vf26w");
    VU0_OP("vmulax.xyzw ACC, $vf28, $vf27x");
    VU0_OP("vmadday.xyzw ACC, $vf29, $vf27y");
    VU0_OP("vmaddaz.xyzw ACC, $vf30, $vf27z");
    VU0_OP("vmaddw.xyzw $vf27, $vf31, $vf27w");
    VU0_SQC2(24, 0x0, s2);
    VU0_SQC2(25, 0x10, s2);
    VU0_SQC2(26, 0x20, s2);
    VU0_SQC2(27, 0x30, s2);
    s0 = spC0;
    func_0026BDE0(s0, s1[0]);
    VU0_LQC2(28, 0x0, s2);
    VU0_LQC2(29, 0x10, s2);
    VU0_LQC2(30, 0x20, s2);
    VU0_LQC2(31, 0x30, s2);
    VU0_LQC2(24, 0x0, s0);
    VU0_LQC2(25, 0x10, s0);
    VU0_LQC2(26, 0x20, s0);
    VU0_LQC2(27, 0x30, s0);
    VU0_OP("vmulax.xyzw ACC, $vf28, $vf24x");
    VU0_OP("vmadday.xyzw ACC, $vf29, $vf24y");
    VU0_OP("vmaddaz.xyzw ACC, $vf30, $vf24z");
    VU0_OP("vmaddw.xyzw $vf24, $vf31, $vf24w");
    VU0_OP("vmulax.xyzw ACC, $vf28, $vf25x");
    VU0_OP("vmadday.xyzw ACC, $vf29, $vf25y");
    VU0_OP("vmaddaz.xyzw ACC, $vf30, $vf25z");
    VU0_OP("vmaddw.xyzw $vf25, $vf31, $vf25w");
    VU0_OP("vmulax.xyzw ACC, $vf28, $vf26x");
    VU0_OP("vmadday.xyzw ACC, $vf29, $vf26y");
    VU0_OP("vmaddaz.xyzw ACC, $vf30, $vf26z");
    VU0_OP("vmaddw.xyzw $vf26, $vf31, $vf26w");
    VU0_OP("vmulax.xyzw ACC, $vf28, $vf27x");
    VU0_OP("vmadday.xyzw ACC, $vf29, $vf27y");
    VU0_OP("vmaddaz.xyzw ACC, $vf30, $vf27z");
    VU0_OP("vmaddw.xyzw $vf27, $vf31, $vf27w");
    VU0_SQC2(24, 0x0, arg0);
    VU0_SQC2(25, 0x10, arg0);
    VU0_SQC2(26, 0x20, arg0);
    VU0_SQC2(27, 0x30, arg0);
}

/* DEBT(FAKE) */
void func_0026C068(void *arg0, s32 *arg1) {
    u_long128 sp0[4];
    u_long128 sp40[4];
    u_long128 sp80[4];
    u_long128 spC0[4];
    register void *s0 __asm__("$16");
    s32 *s1;
    void *s2;

    s1 = arg1;
    func_0026BE48(sp0, s1[1]);
    s0 = sp40;
    func_0026BEB0(s0, s1[2]);
    s2 = sp80;
    VU0_LQC2(28, 0x0, sp0);
    VU0_LQC2(29, 0x10, sp0);
    VU0_LQC2(30, 0x20, sp0);
    VU0_LQC2(31, 0x30, sp0);
    VU0_LQC2(24, 0x0, s0);
    VU0_LQC2(25, 0x10, s0);
    VU0_LQC2(26, 0x20, s0);
    VU0_LQC2(27, 0x30, s0);
    VU0_OP("vmulax.xyzw ACC, $vf28, $vf24x");
    VU0_OP("vmadday.xyzw ACC, $vf29, $vf24y");
    VU0_OP("vmaddaz.xyzw ACC, $vf30, $vf24z");
    VU0_OP("vmaddw.xyzw $vf24, $vf31, $vf24w");
    VU0_OP("vmulax.xyzw ACC, $vf28, $vf25x");
    VU0_OP("vmadday.xyzw ACC, $vf29, $vf25y");
    VU0_OP("vmaddaz.xyzw ACC, $vf30, $vf25z");
    VU0_OP("vmaddw.xyzw $vf25, $vf31, $vf25w");
    VU0_OP("vmulax.xyzw ACC, $vf28, $vf26x");
    VU0_OP("vmadday.xyzw ACC, $vf29, $vf26y");
    VU0_OP("vmaddaz.xyzw ACC, $vf30, $vf26z");
    VU0_OP("vmaddw.xyzw $vf26, $vf31, $vf26w");
    VU0_OP("vmulax.xyzw ACC, $vf28, $vf27x");
    VU0_OP("vmadday.xyzw ACC, $vf29, $vf27y");
    VU0_OP("vmaddaz.xyzw ACC, $vf30, $vf27z");
    VU0_OP("vmaddw.xyzw $vf27, $vf31, $vf27w");
    VU0_SQC2(24, 0x0, s2);
    VU0_SQC2(25, 0x10, s2);
    VU0_SQC2(26, 0x20, s2);
    VU0_SQC2(27, 0x30, s2);
    s0 = spC0;
    func_0026BDE0(s0, s1[0]);
    VU0_LQC2(28, 0x0, s2);
    VU0_LQC2(29, 0x10, s2);
    VU0_LQC2(30, 0x20, s2);
    VU0_LQC2(31, 0x30, s2);
    VU0_LQC2(24, 0x0, s0);
    VU0_LQC2(25, 0x10, s0);
    VU0_LQC2(26, 0x20, s0);
    VU0_LQC2(27, 0x30, s0);
    VU0_OP("vmulax.xyzw ACC, $vf28, $vf24x");
    VU0_OP("vmadday.xyzw ACC, $vf29, $vf24y");
    VU0_OP("vmaddaz.xyzw ACC, $vf30, $vf24z");
    VU0_OP("vmaddw.xyzw $vf24, $vf31, $vf24w");
    VU0_OP("vmulax.xyzw ACC, $vf28, $vf25x");
    VU0_OP("vmadday.xyzw ACC, $vf29, $vf25y");
    VU0_OP("vmaddaz.xyzw ACC, $vf30, $vf25z");
    VU0_OP("vmaddw.xyzw $vf25, $vf31, $vf25w");
    VU0_OP("vmulax.xyzw ACC, $vf28, $vf26x");
    VU0_OP("vmadday.xyzw ACC, $vf29, $vf26y");
    VU0_OP("vmaddaz.xyzw ACC, $vf30, $vf26z");
    VU0_OP("vmaddw.xyzw $vf26, $vf31, $vf26w");
    VU0_OP("vmulax.xyzw ACC, $vf28, $vf27x");
    VU0_OP("vmadday.xyzw ACC, $vf29, $vf27y");
    VU0_OP("vmaddaz.xyzw ACC, $vf30, $vf27z");
    VU0_OP("vmaddw.xyzw $vf27, $vf31, $vf27w");
    VU0_SQC2(24, 0x0, arg0);
    VU0_SQC2(25, 0x10, arg0);
    VU0_SQC2(26, 0x20, arg0);
    VU0_SQC2(27, 0x30, arg0);
}

/* DEBT(FAKE) */
void func_0026C1B8(void *arg0, s32 *arg1) {
    u_long128 sp0[4];
    u_long128 sp40[4];
    u_long128 sp80[4];
    u_long128 spC0[4];
    register void *s0 __asm__("$16");
    s32 *s1;
    void *s2;

    s1 = arg1;
    func_0026BDE0(sp0, s1[0]);
    s0 = sp40;
    func_0026BEB0(s0, s1[2]);
    s2 = sp80;
    VU0_LQC2(28, 0x0, sp0);
    VU0_LQC2(29, 0x10, sp0);
    VU0_LQC2(30, 0x20, sp0);
    VU0_LQC2(31, 0x30, sp0);
    VU0_LQC2(24, 0x0, s0);
    VU0_LQC2(25, 0x10, s0);
    VU0_LQC2(26, 0x20, s0);
    VU0_LQC2(27, 0x30, s0);
    VU0_OP("vmulax.xyzw ACC, $vf28, $vf24x");
    VU0_OP("vmadday.xyzw ACC, $vf29, $vf24y");
    VU0_OP("vmaddaz.xyzw ACC, $vf30, $vf24z");
    VU0_OP("vmaddw.xyzw $vf24, $vf31, $vf24w");
    VU0_OP("vmulax.xyzw ACC, $vf28, $vf25x");
    VU0_OP("vmadday.xyzw ACC, $vf29, $vf25y");
    VU0_OP("vmaddaz.xyzw ACC, $vf30, $vf25z");
    VU0_OP("vmaddw.xyzw $vf25, $vf31, $vf25w");
    VU0_OP("vmulax.xyzw ACC, $vf28, $vf26x");
    VU0_OP("vmadday.xyzw ACC, $vf29, $vf26y");
    VU0_OP("vmaddaz.xyzw ACC, $vf30, $vf26z");
    VU0_OP("vmaddw.xyzw $vf26, $vf31, $vf26w");
    VU0_OP("vmulax.xyzw ACC, $vf28, $vf27x");
    VU0_OP("vmadday.xyzw ACC, $vf29, $vf27y");
    VU0_OP("vmaddaz.xyzw ACC, $vf30, $vf27z");
    VU0_OP("vmaddw.xyzw $vf27, $vf31, $vf27w");
    VU0_SQC2(24, 0x0, s2);
    VU0_SQC2(25, 0x10, s2);
    VU0_SQC2(26, 0x20, s2);
    VU0_SQC2(27, 0x30, s2);
    s0 = spC0;
    func_0026BE48(s0, s1[1]);
    VU0_LQC2(28, 0x0, s2);
    VU0_LQC2(29, 0x10, s2);
    VU0_LQC2(30, 0x20, s2);
    VU0_LQC2(31, 0x30, s2);
    VU0_LQC2(24, 0x0, s0);
    VU0_LQC2(25, 0x10, s0);
    VU0_LQC2(26, 0x20, s0);
    VU0_LQC2(27, 0x30, s0);
    VU0_OP("vmulax.xyzw ACC, $vf28, $vf24x");
    VU0_OP("vmadday.xyzw ACC, $vf29, $vf24y");
    VU0_OP("vmaddaz.xyzw ACC, $vf30, $vf24z");
    VU0_OP("vmaddw.xyzw $vf24, $vf31, $vf24w");
    VU0_OP("vmulax.xyzw ACC, $vf28, $vf25x");
    VU0_OP("vmadday.xyzw ACC, $vf29, $vf25y");
    VU0_OP("vmaddaz.xyzw ACC, $vf30, $vf25z");
    VU0_OP("vmaddw.xyzw $vf25, $vf31, $vf25w");
    VU0_OP("vmulax.xyzw ACC, $vf28, $vf26x");
    VU0_OP("vmadday.xyzw ACC, $vf29, $vf26y");
    VU0_OP("vmaddaz.xyzw ACC, $vf30, $vf26z");
    VU0_OP("vmaddw.xyzw $vf26, $vf31, $vf26w");
    VU0_OP("vmulax.xyzw ACC, $vf28, $vf27x");
    VU0_OP("vmadday.xyzw ACC, $vf29, $vf27y");
    VU0_OP("vmaddaz.xyzw ACC, $vf30, $vf27z");
    VU0_OP("vmaddw.xyzw $vf27, $vf31, $vf27w");
    VU0_SQC2(24, 0x0, arg0);
    VU0_SQC2(25, 0x10, arg0);
    VU0_SQC2(26, 0x20, arg0);
    VU0_SQC2(27, 0x30, arg0);
}

/* DEBT(FAKE) */
void func_0026C308(void *arg0, s32 *arg1) {
    u_long128 sp0[4];
    u_long128 sp40[4];
    u_long128 sp80[4];
    u_long128 spC0[4];
    register void *s0 __asm__("$16");
    s32 *s1;
    void *s2;

    s1 = arg1;
    func_0026BEB0(sp0, s1[2]);
    s0 = sp40;
    func_0026BDE0(s0, s1[0]);
    s2 = sp80;
    VU0_LQC2(28, 0x0, sp0);
    VU0_LQC2(29, 0x10, sp0);
    VU0_LQC2(30, 0x20, sp0);
    VU0_LQC2(31, 0x30, sp0);
    VU0_LQC2(24, 0x0, s0);
    VU0_LQC2(25, 0x10, s0);
    VU0_LQC2(26, 0x20, s0);
    VU0_LQC2(27, 0x30, s0);
    VU0_OP("vmulax.xyzw ACC, $vf28, $vf24x");
    VU0_OP("vmadday.xyzw ACC, $vf29, $vf24y");
    VU0_OP("vmaddaz.xyzw ACC, $vf30, $vf24z");
    VU0_OP("vmaddw.xyzw $vf24, $vf31, $vf24w");
    VU0_OP("vmulax.xyzw ACC, $vf28, $vf25x");
    VU0_OP("vmadday.xyzw ACC, $vf29, $vf25y");
    VU0_OP("vmaddaz.xyzw ACC, $vf30, $vf25z");
    VU0_OP("vmaddw.xyzw $vf25, $vf31, $vf25w");
    VU0_OP("vmulax.xyzw ACC, $vf28, $vf26x");
    VU0_OP("vmadday.xyzw ACC, $vf29, $vf26y");
    VU0_OP("vmaddaz.xyzw ACC, $vf30, $vf26z");
    VU0_OP("vmaddw.xyzw $vf26, $vf31, $vf26w");
    VU0_OP("vmulax.xyzw ACC, $vf28, $vf27x");
    VU0_OP("vmadday.xyzw ACC, $vf29, $vf27y");
    VU0_OP("vmaddaz.xyzw ACC, $vf30, $vf27z");
    VU0_OP("vmaddw.xyzw $vf27, $vf31, $vf27w");
    VU0_SQC2(24, 0x0, s2);
    VU0_SQC2(25, 0x10, s2);
    VU0_SQC2(26, 0x20, s2);
    VU0_SQC2(27, 0x30, s2);
    s0 = spC0;
    func_0026BE48(s0, s1[1]);
    VU0_LQC2(28, 0x0, s2);
    VU0_LQC2(29, 0x10, s2);
    VU0_LQC2(30, 0x20, s2);
    VU0_LQC2(31, 0x30, s2);
    VU0_LQC2(24, 0x0, s0);
    VU0_LQC2(25, 0x10, s0);
    VU0_LQC2(26, 0x20, s0);
    VU0_LQC2(27, 0x30, s0);
    VU0_OP("vmulax.xyzw ACC, $vf28, $vf24x");
    VU0_OP("vmadday.xyzw ACC, $vf29, $vf24y");
    VU0_OP("vmaddaz.xyzw ACC, $vf30, $vf24z");
    VU0_OP("vmaddw.xyzw $vf24, $vf31, $vf24w");
    VU0_OP("vmulax.xyzw ACC, $vf28, $vf25x");
    VU0_OP("vmadday.xyzw ACC, $vf29, $vf25y");
    VU0_OP("vmaddaz.xyzw ACC, $vf30, $vf25z");
    VU0_OP("vmaddw.xyzw $vf25, $vf31, $vf25w");
    VU0_OP("vmulax.xyzw ACC, $vf28, $vf26x");
    VU0_OP("vmadday.xyzw ACC, $vf29, $vf26y");
    VU0_OP("vmaddaz.xyzw ACC, $vf30, $vf26z");
    VU0_OP("vmaddw.xyzw $vf26, $vf31, $vf26w");
    VU0_OP("vmulax.xyzw ACC, $vf28, $vf27x");
    VU0_OP("vmadday.xyzw ACC, $vf29, $vf27y");
    VU0_OP("vmaddaz.xyzw ACC, $vf30, $vf27z");
    VU0_OP("vmaddw.xyzw $vf27, $vf31, $vf27w");
    VU0_SQC2(24, 0x0, arg0);
    VU0_SQC2(25, 0x10, arg0);
    VU0_SQC2(26, 0x20, arg0);
    VU0_SQC2(27, 0x30, arg0);
}

/* DEBT(FAKE) */
void func_0026C458(void *arg0, s32 *arg1) {
    u_long128 sp0[4];
    u_long128 sp40[4];
    u_long128 sp80[4];
    u_long128 spC0[4];
    register void *s0 __asm__("$16");
    s32 *s1;
    void *s2;

    s1 = arg1;
    func_0026BE48(sp0, s1[1]);
    s0 = sp40;
    func_0026BDE0(s0, s1[0]);
    s2 = sp80;
    VU0_LQC2(28, 0x0, sp0);
    VU0_LQC2(29, 0x10, sp0);
    VU0_LQC2(30, 0x20, sp0);
    VU0_LQC2(31, 0x30, sp0);
    VU0_LQC2(24, 0x0, s0);
    VU0_LQC2(25, 0x10, s0);
    VU0_LQC2(26, 0x20, s0);
    VU0_LQC2(27, 0x30, s0);
    VU0_OP("vmulax.xyzw ACC, $vf28, $vf24x");
    VU0_OP("vmadday.xyzw ACC, $vf29, $vf24y");
    VU0_OP("vmaddaz.xyzw ACC, $vf30, $vf24z");
    VU0_OP("vmaddw.xyzw $vf24, $vf31, $vf24w");
    VU0_OP("vmulax.xyzw ACC, $vf28, $vf25x");
    VU0_OP("vmadday.xyzw ACC, $vf29, $vf25y");
    VU0_OP("vmaddaz.xyzw ACC, $vf30, $vf25z");
    VU0_OP("vmaddw.xyzw $vf25, $vf31, $vf25w");
    VU0_OP("vmulax.xyzw ACC, $vf28, $vf26x");
    VU0_OP("vmadday.xyzw ACC, $vf29, $vf26y");
    VU0_OP("vmaddaz.xyzw ACC, $vf30, $vf26z");
    VU0_OP("vmaddw.xyzw $vf26, $vf31, $vf26w");
    VU0_OP("vmulax.xyzw ACC, $vf28, $vf27x");
    VU0_OP("vmadday.xyzw ACC, $vf29, $vf27y");
    VU0_OP("vmaddaz.xyzw ACC, $vf30, $vf27z");
    VU0_OP("vmaddw.xyzw $vf27, $vf31, $vf27w");
    VU0_SQC2(24, 0x0, s2);
    VU0_SQC2(25, 0x10, s2);
    VU0_SQC2(26, 0x20, s2);
    VU0_SQC2(27, 0x30, s2);
    s0 = spC0;
    func_0026BEB0(s0, s1[2]);
    VU0_LQC2(28, 0x0, s2);
    VU0_LQC2(29, 0x10, s2);
    VU0_LQC2(30, 0x20, s2);
    VU0_LQC2(31, 0x30, s2);
    VU0_LQC2(24, 0x0, s0);
    VU0_LQC2(25, 0x10, s0);
    VU0_LQC2(26, 0x20, s0);
    VU0_LQC2(27, 0x30, s0);
    VU0_OP("vmulax.xyzw ACC, $vf28, $vf24x");
    VU0_OP("vmadday.xyzw ACC, $vf29, $vf24y");
    VU0_OP("vmaddaz.xyzw ACC, $vf30, $vf24z");
    VU0_OP("vmaddw.xyzw $vf24, $vf31, $vf24w");
    VU0_OP("vmulax.xyzw ACC, $vf28, $vf25x");
    VU0_OP("vmadday.xyzw ACC, $vf29, $vf25y");
    VU0_OP("vmaddaz.xyzw ACC, $vf30, $vf25z");
    VU0_OP("vmaddw.xyzw $vf25, $vf31, $vf25w");
    VU0_OP("vmulax.xyzw ACC, $vf28, $vf26x");
    VU0_OP("vmadday.xyzw ACC, $vf29, $vf26y");
    VU0_OP("vmaddaz.xyzw ACC, $vf30, $vf26z");
    VU0_OP("vmaddw.xyzw $vf26, $vf31, $vf26w");
    VU0_OP("vmulax.xyzw ACC, $vf28, $vf27x");
    VU0_OP("vmadday.xyzw ACC, $vf29, $vf27y");
    VU0_OP("vmaddaz.xyzw ACC, $vf30, $vf27z");
    VU0_OP("vmaddw.xyzw $vf27, $vf31, $vf27w");
    VU0_SQC2(24, 0x0, arg0);
    VU0_SQC2(25, 0x10, arg0);
    VU0_SQC2(26, 0x20, arg0);
    VU0_SQC2(27, 0x30, arg0);
}

/* DEBT(FAKE) */
void func_0026C5A8(void *arg0, s32 *arg1) {
    u_long128 sp0[4];
    u_long128 sp40[4];
    u_long128 sp80[4];
    u_long128 spC0[4];
    register void *s0 __asm__("$16");
    s32 *s1;
    void *s2;

    s1 = arg1;
    func_0026BDE0(sp0, s1[0]);
    s0 = sp40;
    func_0026BE48(s0, s1[1]);
    s2 = sp80;
    VU0_LQC2(28, 0x0, sp0);
    VU0_LQC2(29, 0x10, sp0);
    VU0_LQC2(30, 0x20, sp0);
    VU0_LQC2(31, 0x30, sp0);
    VU0_LQC2(24, 0x0, s0);
    VU0_LQC2(25, 0x10, s0);
    VU0_LQC2(26, 0x20, s0);
    VU0_LQC2(27, 0x30, s0);
    VU0_OP("vmulax.xyzw ACC, $vf28, $vf24x");
    VU0_OP("vmadday.xyzw ACC, $vf29, $vf24y");
    VU0_OP("vmaddaz.xyzw ACC, $vf30, $vf24z");
    VU0_OP("vmaddw.xyzw $vf24, $vf31, $vf24w");
    VU0_OP("vmulax.xyzw ACC, $vf28, $vf25x");
    VU0_OP("vmadday.xyzw ACC, $vf29, $vf25y");
    VU0_OP("vmaddaz.xyzw ACC, $vf30, $vf25z");
    VU0_OP("vmaddw.xyzw $vf25, $vf31, $vf25w");
    VU0_OP("vmulax.xyzw ACC, $vf28, $vf26x");
    VU0_OP("vmadday.xyzw ACC, $vf29, $vf26y");
    VU0_OP("vmaddaz.xyzw ACC, $vf30, $vf26z");
    VU0_OP("vmaddw.xyzw $vf26, $vf31, $vf26w");
    VU0_OP("vmulax.xyzw ACC, $vf28, $vf27x");
    VU0_OP("vmadday.xyzw ACC, $vf29, $vf27y");
    VU0_OP("vmaddaz.xyzw ACC, $vf30, $vf27z");
    VU0_OP("vmaddw.xyzw $vf27, $vf31, $vf27w");
    VU0_SQC2(24, 0x0, s2);
    VU0_SQC2(25, 0x10, s2);
    VU0_SQC2(26, 0x20, s2);
    VU0_SQC2(27, 0x30, s2);
    s0 = spC0;
    func_0026BEB0(s0, s1[2]);
    VU0_LQC2(28, 0x0, s2);
    VU0_LQC2(29, 0x10, s2);
    VU0_LQC2(30, 0x20, s2);
    VU0_LQC2(31, 0x30, s2);
    VU0_LQC2(24, 0x0, s0);
    VU0_LQC2(25, 0x10, s0);
    VU0_LQC2(26, 0x20, s0);
    VU0_LQC2(27, 0x30, s0);
    VU0_OP("vmulax.xyzw ACC, $vf28, $vf24x");
    VU0_OP("vmadday.xyzw ACC, $vf29, $vf24y");
    VU0_OP("vmaddaz.xyzw ACC, $vf30, $vf24z");
    VU0_OP("vmaddw.xyzw $vf24, $vf31, $vf24w");
    VU0_OP("vmulax.xyzw ACC, $vf28, $vf25x");
    VU0_OP("vmadday.xyzw ACC, $vf29, $vf25y");
    VU0_OP("vmaddaz.xyzw ACC, $vf30, $vf25z");
    VU0_OP("vmaddw.xyzw $vf25, $vf31, $vf25w");
    VU0_OP("vmulax.xyzw ACC, $vf28, $vf26x");
    VU0_OP("vmadday.xyzw ACC, $vf29, $vf26y");
    VU0_OP("vmaddaz.xyzw ACC, $vf30, $vf26z");
    VU0_OP("vmaddw.xyzw $vf26, $vf31, $vf26w");
    VU0_OP("vmulax.xyzw ACC, $vf28, $vf27x");
    VU0_OP("vmadday.xyzw ACC, $vf29, $vf27y");
    VU0_OP("vmaddaz.xyzw ACC, $vf30, $vf27z");
    VU0_OP("vmaddw.xyzw $vf27, $vf31, $vf27w");
    VU0_SQC2(24, 0x0, arg0);
    VU0_SQC2(25, 0x10, arg0);
    VU0_SQC2(26, 0x20, arg0);
    VU0_SQC2(27, 0x30, arg0);
}

typedef struct ScriptPosition {
    s64 xy;
    float z, w;
} ScriptPosition;

/* Script slots 0, 1 and 2 hold translation, Euler angles and scale. */
#define RESOLVE_TRANSFORM(o, slots, position, angles, scale) { \
    int scaleOffset = (slots)[2] + (int)sizeof(*(o)); \
    /* DEBT(REG): build the position address in place in s0. */ \
    register int positionOffset __asm__("$16") = (slots)[0] + (int)sizeof(*(o)); \
    (angles) = (slots)[1]; \
    (scale) = (Vec4 *)((char *)(o) + scaleOffset); \
    (angles) += sizeof(*(o)); \
    (position) = (ScriptPosition *)((char *)(o) + positionOffset); \
    /* DEBT(ORDER): finish resolving the scale and position before the angle address. */ \
    __asm__("" : "+r"(scale), "+r"(position), "+r"(angles)); \
}

#define SCALE_SCRIPT_BASIS(basis, scale) { \
    VU0_LQC2(9, 0x0, scale); \
    VU0_LQC2(10, 0x0, basis); \
    VU0_LQC2(11, 0x10, basis); \
    VU0_LQC2(12, 0x20, basis); \
    VU0_OP("vmulx.xyz $vf10, $vf10, $vf9x"); \
    VU0_OP("vmuly.xyz $vf11, $vf11, $vf9y"); \
    VU0_OP("vmulz.xyz $vf12, $vf12, $vf9z"); \
    VU0_SQC2(10, 0x0, basis); \
    VU0_SQC2(11, 0x10, basis); \
    VU0_SQC2(12, 0x20, basis); \
}

static inline void applyScriptTransform(ScriptWork *o, ScriptCtx *ctx, void (*rotate)(void *, s32 *))
{
    /* DEBT(REG): retain the position in s0 across the rotation call. */
    register ScriptPosition *position __asm__("$16");
    Vec4 *scale;
    /* DEBT(REG): use s3 for the basis passed to the VU operations. */
    register Vec4 *basis __asm__("$19");
    int *slots;
    int angles;

    basis = o->m10;
    slots = ctx->info->slot;
    RESOLVE_TRANSFORM(o, slots, position, angles, scale);
    rotate(basis, (s32 *)((char *)o + angles));
    SCALE_SCRIPT_BASIS(basis, scale);
    /* DEBT(CAST): copy x and y together without overwriting w. */
    *(s64 *)&o->position = position->xy;
    o->position.z = position->z;
}

void func_0026C6F8(ScriptWork *o, void *key, ScriptCtx *ctx)
{
    applyScriptTransform(o, ctx, pppGetRotMatrixXYZ);
}

void func_0026C7A0(ScriptWork *o, void *key, ScriptCtx *ctx)
{
    applyScriptTransform(o, ctx, func_0026C068);
}

void func_0026C848(ScriptWork *o, void *key, ScriptCtx *ctx)
{
    applyScriptTransform(o, ctx, func_0026C308);
}

void func_0026C8F0(ScriptWork *o, void *key, ScriptCtx *ctx)
{
    applyScriptTransform(o, ctx, func_0026C1B8);
}

void func_0026C998(ScriptWork *o, void *key, ScriptCtx *ctx)
{
    applyScriptTransform(o, ctx, func_0026C458);
}

void func_0026CA40(ScriptWork *o, void *key, ScriptCtx *ctx)
{
    applyScriptTransform(o, ctx, func_0026C5A8);
}

void func_0026CAE8(ScriptWork *o, void *key, ScriptCtx *ctx)
{
    Vec4 local[4] __attribute__((aligned(16)));
    register ScriptPosition *position __asm__("$16"); /* DEBT(REG): retain the position in s0 across rotation */
    Vec4 *scale;
    void *result;
    int *slots;
    void *view;
    void *translation;
    void *projection;
    int angles;

    slots = ctx->info->slot;
    RESOLVE_TRANSFORM(o, slots, position, angles, scale);
    pppGetRotMatrixXYZ(local, (s32 *)((char *)o + angles));
    SCALE_SCRIPT_BASIS(local, scale);
    /* DEBT(CAST): paired x/y stores to the object and the first matrix row. */
    *(s64 *)&o->position = position->xy;
    view = D_006A39B0;
    translation = &local[3];
    local[3].z = position->z;
    *(s64 *)&local[0] = position->xy;
    VU0_LQC2(27, 0x0, translation);
    VU0_LQC2(28, 0x0, view);
    VU0_LQC2(29, 0x10, view);
    VU0_LQC2(30, 0x20, view);
    VU0_LQC2(31, 0x30, view);
    VU0_OP("vmulax.xyzw ACC, $vf28, $vf27x");
    VU0_OP("vmadday.xyzw ACC, $vf29, $vf27y");
    VU0_OP("vmaddaz.xyzw ACC, $vf30, $vf27z");
    VU0_OP("vmaddw.xyzw $vf26, $vf31, $vf0w");
    VU0_SQC2(26, 0x0, translation);
    result = o->m50;
    projection = D_006A3A70;
    VU0_LQC2(28, 0x0, projection);
    VU0_LQC2(29, 0x10, projection);
    VU0_LQC2(30, 0x20, projection);
    VU0_LQC2(31, 0x30, projection);
    VU0_LQC2(24, 0x0, local);
    VU0_LQC2(25, 0x10, local);
    VU0_LQC2(26, 0x20, local);
    VU0_LQC2(27, 0x30, local);
    VU0_OP("vmulax.xyzw ACC, $vf28, $vf24x");
    VU0_OP("vmadday.xyzw ACC, $vf29, $vf24y");
    VU0_OP("vmaddaz.xyzw ACC, $vf30, $vf24z");
    VU0_OP("vmaddw.xyzw $vf24, $vf31, $vf24w");
    VU0_OP("vmulax.xyzw ACC, $vf28, $vf25x");
    VU0_OP("vmadday.xyzw ACC, $vf29, $vf25y");
    VU0_OP("vmaddaz.xyzw ACC, $vf30, $vf25z");
    VU0_OP("vmaddw.xyzw $vf25, $vf31, $vf25w");
    VU0_OP("vmulax.xyzw ACC, $vf28, $vf26x");
    VU0_OP("vmadday.xyzw ACC, $vf29, $vf26y");
    VU0_OP("vmaddaz.xyzw ACC, $vf30, $vf26z");
    VU0_OP("vmaddw.xyzw $vf26, $vf31, $vf26w");
    VU0_OP("vmulax.xyzw ACC, $vf28, $vf27x");
    VU0_OP("vmadday.xyzw ACC, $vf29, $vf27y");
    VU0_OP("vmaddaz.xyzw ACC, $vf30, $vf27z");
    VU0_OP("vmaddw.xyzw $vf27, $vf31, $vf27w");
    VU0_SQC2(24, 0x0, result);
    VU0_SQC2(25, 0x10, result);
    VU0_SQC2(26, 0x20, result);
    VU0_SQC2(27, 0x30, result);
}

void func_0026CC38(ScriptWork *o, void *key, ScriptCtx *ctx)
{
    applyScriptTransform(o, ctx, pppGetRotMatrixXYZ);
}
