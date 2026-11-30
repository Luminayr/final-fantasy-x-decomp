/* EE Battle-Effect Overlay: group 0x11, file 09237
 * Load base: 0x01B00000, .text: 0x01B004B8..0x01B01380 (24 functions)
 */
#include "rcef_overlay.h"
#include "vu0.h"

extern void *D_01B00478[];
extern u8 D_01B00480[0x38];
extern int D_01B01390;
extern int D_01B01394;
extern int D_01B01398;
extern int D_01B0139C;
extern float D_01B013A0;
extern float D_01B013A4;
extern float D_01B013B0[4];
extern float D_01B013C0[4];
extern float D_01B013D0[4];
extern float D_01B013E0[4];
extern float D_01B013F0;
extern float D_01B013F4;
extern float D_01B01400[4];
extern float D_01B01420[4];
extern u8 D_01B01440[];
extern s32 D_00313E48;

#define VEC3_COPY(d, s) \
    __asm__ volatile("lqc2 $vf31, 0(%1)\n\tsqc2 $vf31, 0(%0)" : : "r"(d), "r"(s) : "memory")
#define VEC3_ADD(d, a, b) \
    __asm__ volatile("lqc2 $vf31, 0(%1)\n\tlqc2 $vf30, 0(%2)\n\tvadd.xyz $vf31, $vf31, $vf30\n\tsqc2 $vf31, 0(%0)" \
                     : : "r"(d), "r"(a), "r"(b) : "memory")

float rcVec3fLength(Vec4 *v);
void MsEffectEndMotion(int chr, int a1);
void func_001A2CC0(int chr);
void func_001A3000(int chr_id, int idx, float *out);
void func_0019FFD0(RcefMainCtx *ctx, RcefObj *o, int a2, int a3);
void func_001A0000_k(RcefMainCtx *ctx, RcefObj *o, int idx) __asm__("func_001A0000");
W3Task *func_0019FF90_t(RcefMainCtx *ctx, W3TaskFn fn) __asm__("func_0019FF90");
extern float eff_sin_t[];

void func_01B00508(W3Task *t);
void func_01B00550(W3Task *t);
void func_01B005A0(W3Task *t);
void func_01B008E8(W3Task *t);
void func_01B00920(W3Task *t);
void func_01B009D8(W3Task *t);
void func_01B00AC0(W3Task *t);
void func_01B00B00(W3Task *t);
void func_01B00BB8(W3Task *t);
void func_01B00B10(W3Task *t);
void func_01B00E10(W3Task *t);
void func_01B010F0(W3Task *t);
void func_01B01210(W3Task *t);
void func_01B011A0(W3Task *t);

void func_01B005A0(W3Task *t)
{
    int caster = D_00313CB0.caster;
    register int n __asm__("$16");
    register int i __asm__("$18");
    register float *pb __asm__("$4");
    float a0;
    float inv;
    register float *sv __asm__("$3");
    float k;
    register int len __asm__("$2");
    register float *pa __asm__("$5");
    register int h __asm__("$3");
    register int ki __asm__("$4");
    float fn;
    register int ki2 __asm__("$2");
    float tmp[4];
    float z;
    float fl;
    register float *p14 __asm__("$2");

    func_001A2F00(caster, 0x119, D_01B013B0);
    func_001A2E80(caster, 0, D_01B01400);
    D_01B013C0[0] = D_01B013C0[1] = D_01B013C0[2] = D_01B013C0[3] = 0.0f;
    n = D_00313CB0.target_count;
    for (i = 0; i < n; i++) {
        func_001A3000(D_00313CB0.targets[i], 0, tmp);
        VEC3_ADD(D_01B013C0, D_01B013C0, tmp);
    }
    fn = (float)n;
    sv = D_01B013C0;
    MIPS_MFC1(ki, 1.0f / fn);
    VEC3_SCALE(sv, sv, ki);
    k = -100.0f;
    __asm__ volatile("" : : "f"(k));
    p14 = D_01B01420;
    MIPS_MFC1(ki, k);
    VEC3_SCALE(tmp, p14, ki);
    VEC3_ADD(D_01B013C0, D_01B013C0, tmp);
    VEC3_SUB(tmp, D_01B013C0, D_01B013B0);
    len = (int)(rcVec3fLength((Vec4 *)tmp) / 1.8f);
    len = (len + 5) / 6 * 6;
    h = len >> 1;
    D_01B01398 = len;
    D_01B0139C = h;
    D_01B01394 = h * 3;
    fl = (float)len;
    D_01B013A0 = fl / 6.0f;
    if (D_01B013A0 < 1.0f) {
        D_01B013A0 = 1.0f;
    }
    __asm__ volatile("nop\n\tnop\n\tdiv.s %0, %1, %2" : "=&f"(inv) : "f"(1.0f), "f"(fl));
    a0 = D_01B013A0;
    __asm__ volatile("" : "+f"(a0));
    D_01B013A4 = a0 + a0;
    pa = D_01B013D0;
    __asm__ volatile("" : : "f"(fl));
    MIPS_MFC1(ki, inv);
    VEC3_SCALE(pa, tmp, ki);
    pb = D_01B013E0;
    MIPS_MFC1(ki2, 1.0f / (float)(D_01B0139C - D_01B01394));
    VEC3_SCALE(pb, pa, ki2);
    D_01B013F0 = 400.0f / (float)((D_01B01394 * D_01B01394 + D_01B01394) / 2);
    D_01B013F4 = D_01B013F0 * -0.5f;
    func_001A4310(2);
    func_0019FF90(&D_00313CB0, func_01B00B10);
    func_001A1D08(t, func_01B008E8);
    func_001A1DF0(t, 5);
}

