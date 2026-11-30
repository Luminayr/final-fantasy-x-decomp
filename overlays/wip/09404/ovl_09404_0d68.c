/* EE Battle-Effect Overlay: group 0x11, file 09404
 * Load base: 0x01B00000, .text: 0x01B00738..0x01B01368 (28 functions)
 *
 * Effect scene: caster motion 184..188 sequence with screen fades, two
 * puffs on the caster, a gathering burst sampled from the target positions
 * and a sequence of sparks.
 */
#include "rcef_overlay.h"
#include "vu0.h"

extern void *D_01B006F8[];
extern u8 D_01B00700[8];
extern u8 D_01B01380[8];
extern RcefObj *D_01B01370;
extern int D_01B01374;
extern void *D_01B01370_a __asm__("D_01B01370");

void func_001A3000(int chr_id, int idx, float *out);
void func_001A3740(int a0, int a1, int a2, int a3, int t0, int t1, int t2, int t3, int s0);

#define VEC3_ADD(d, a, b) \
    __asm__ volatile("lqc2 $vf31, 0(%1)\n\tlqc2 $vf30, 0(%2)\n\tvadd.xyz $vf31, $vf31, $vf30\n\tsqc2 $vf31, 0(%0)" \
                     : : "r"(d), "r"(a), "r"(b) : "memory")

#define VEC3_COPY(d, s) \
    __asm__ volatile("lqc2 $vf31, 0(%1)\n\tsqc2 $vf31, 0(%0)" : : "r"(d), "r"(s) : "memory")

#define VEC3_SCALE_F(d, a, f) do { int ki_; \
    __asm__ volatile("mfc1 %0, %3\n\tlqc2 $vf31, 0(%2)\n\tqmtc2.ni %0, $vf30\n\tvmulx.xyz $vf31, $vf31, $vf30x\n\tsqc2 $vf31, 0(%1)" \
                     : "=&r"(ki_) : "r"(d), "r"(a), "f"(f) : "memory"); } while (0)
#define MFC1_NV(v, f) __asm__ volatile("mfc1 %0, %1" : "=r"(v) : "f"(f))

void func_01B01048(W3Task *t);
void func_01B00BE8(W3Task *t);
void func_01B00BE8_b(W3Task *t) __asm__("func_01B00BE8");

void func_01B00D68(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;
    float p[4];
    float c[4];
    float a[4];
    float g[4];
    float tmp[4];
    float m[20];
    float k;
    float kf;
    float z;
    float h;
    int ki;
    int n = 60;
    register int i __asm__("$18");
    register float *dp __asm__("$21");
    int caster = D_00313CB0.caster;

    func_001A3000(caster, 6, p);
    func_001A2E80(caster, 6, m);
    kf = -150.0f;
    __asm__ volatile("" : : "f"(kf));
    __asm__ volatile("" : : "r"(tmp), "r"(m + 8));
    MFC1_NV(ki, kf);
    VEC3_SCALE(tmp, m + 8, ki);
    VEC3_ADD(p, p, tmp);
    kf = 20.0f;
    __asm__ volatile("" : : "f"(kf));
    __asm__ volatile("" : : "r"(tmp), "r"(m + 4));
    MFC1_NV(ki, kf);
    VEC3_SCALE(tmp, m + 4, ki);
    VEC3_ADD(p, p, tmp);
    z = 0.0f;
    c[0] = z;
    c[3] = z;
    c[2] = z;
    c[1] = z;
    for (i = 0; i < D_00313CB0.target_count; i++) {
        func_001A3000(D_00313CB0.targets[i], 0, tmp);
        VEC3_ADD(c, c, tmp);
    }
    MFC1_NV(ki, 1.0f / (float)D_00313CB0.target_count);
    VEC3_SCALE(c, c, ki);
    dp = a;
    VEC3_SUB(dp, c, p);
    MFC1_NV(ki, 1.0f / (float)n);
    VEC3_SCALE(dp, dp, ki);
    h = 0.1f;
    __asm__("" : "+f"(h));
    a[1] = a[1] - 30.0f * h;
    g[0] = 0;
    g[1] = h;
    g[2] = 0;
    g[3] = 0;
    __asm__ volatile("" : : "r"(0));
    func_0019FF90(&D_00313CB0, func_01B01048);
    o->pos[0] = p[0];
    o->pos[1] = p[1];
    o->pos[2] = p[2];
    o->vel[0] = a[0];
    o->vel[1] = a[1];
    o->vel[2] = a[2];
    o->acc[0] = g[0];
    o->acc[1] = g[1];
    o->acc[2] = g[2];
    o->pos_w = 0;
    o->vel[3] = 0;
    o->acc_w = 0;
    o->scale[3] = 0;
    o->scale[0] = 0.26f;
    o->scale[1] = 0.26f;
    o->scale[2] = 0.26f;
    rcefMainKickPar(&D_00313CB0, o, 0, 2);
    func_001A1D08(t, func_01B00BE8_b);
    func_001A1DF0(t, 54);
}

