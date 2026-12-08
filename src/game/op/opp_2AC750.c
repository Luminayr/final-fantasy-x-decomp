/* tu_323 0x2ac750-0x2af1d0: low; ~opp (config/tu_map.tsv) */
#include "common.h"
#include "vu0.h"
#include "ffx/r7.h"
#include "ffx/q7.h"
#include "ffx/v6.h"
#include "ffx/w10.h"
#include "ffx/r6.h"
#include "ffx/g4.h"

typedef struct { u_long128 q[4]; } OppM64;
typedef struct {
    u8 pad00[0x1C];
    s16 *p1C;
    u8 *p20;
    u8 pad24[0x2C];
    u8 *p50;
} OppRes750;
extern OppRes750 *_opp_D_0054D5E8[] __asm__("D_0054D5E8");
extern u8 _opp_D_00764990[] __asm__("D_00764990");
extern OppM64 _opp_D_004F3FD0 __asm__("D_004F3FD0");
extern OppM64 _opp_D_004F4010 __asm__("D_004F4010");
extern OppM64 _opp_D_004F4050 __asm__("D_004F4050");
extern void (*_opp_D_003736C0[])(u8 *, OppRes750 *) __asm__("D_003736C0");
u8 *_opp750_func_002B3888(int n) __asm__("func_002B3888");
void _opp750_func_002B39C0(int n) __asm__("func_002B39C0");
int _opp_Sg_GetCurExecFrames(void) __asm__("Sg_GetCurExecFrames");
int _opp_MsBattleChrStart(void) __asm__("MsBattleChrStart");

/* 4x4 matrix copy; the original is an asm block with scratch registers $2..$5 */
#define OPP_M_COPY(d_, s_) \
    do { \
        MMI_ASM_LQ_IN2(2, 0, 1, d_, s_); \
        MMI_ASM_LQ(3, 0x10, s_); \
        MMI_ASM_LQ(4, 0x20, s_); \
        MMI_ASM_LQ(5, 0x30, s_); \
        MMI_ASM_SQ(2, 0, d_); \
        MMI_ASM_SQ(3, 0x10, d_); \
        MMI_ASM_SQ(4, 0x20, d_); \
        MMI_ASM_SQ(5, 0x30, d_); \
    } while (0)

void func_002AC750(u16 id)
{
    /* DEBT(REG): callee-saved registers pinned (the per-instruction copy macros change the allocation priorities) */
    register u8 *th __asm__("$17") = _opp750_func_002B3888(0x400);
    register OppRes750 *r __asm__("$18");
    register u8 *base __asm__("$21");
    register OppM64 *m __asm__("$19");
    register s16 *seq __asm__("$20");
    s32 i;
    register u8 *sub __asm__("$16");
    u32 c;
    register OppM64 *src __asm__("$6");
    OppM64 *p4010;

    __asm__ volatile("" : "+r"(th));
    {
        /* DEBT(ORDER): address halves written apart to keep the original instruction order */
        register u8 *z __asm__("$3");
        register u8 *tab __asm__("$2");
        s32 x = id << 2;
        __asm__ volatile("" : "+r"(x));
        MIPS_LUI_HI(tab, D_0054D5E8);
        __asm__ volatile("" : "+r"(tab));
        z = th + 0x210;
        __asm__ volatile("" : "+r"(z));
        MIPS_ADDIU_LO(tab, tab, D_0054D5E8);
        x += (s32)tab;
        r = *(OppRes750 **)x;
        base = r->p20;
        MMI_SQ_ZERO(0, z);
    }
    if ((_opp_D_00764990[0] & _opp_D_00764990[1]) || _opp_Sg_GetCurExecFrames() == 0) {
        *(s16 *)(th + 0x212) = 1;
    } else {
        *(s16 *)(th + 0x212) = 0;
    }
    if (_opp_MsBattleChrStart()) {
        th[0x21E] = 1;
    }
    OPP_M_COPY(th + 0x280, &_opp_D_004F3FD0);
    MIPS_LUI_HI(src, D_004F4010);
    __asm__ volatile("" : "+r"(src));
    m = (OppM64 *)(th + 0x2C0);
    __asm__ volatile("" : "+r"(m));
    MIPS_ADDIU_LO(src, src, D_004F4010);
    OPP_M_COPY(m, src);
    {
        s32 h = *(s16 *)(th + 0x218);
        seq = r->p1C;
        i = seq[h];
    }
    if (i >= 0) {
        p4010 = src;
        do {
        s32 n;
        *(s16 *)(th + 0x214) = i;
        {
            register s32 off __asm__("$2") = i << 8;
            sub = base + off;
        }
        __asm__ volatile("" : "+r"(sub));
        *(u8 **)(th + 0x220) = sub;
        if (sub[0x19] & 0x80) {
            OPP_M_COPY(m, &_opp_D_004F4050);
        }
        c = sub[0xBB];
        if (c & 0x80) {
            register u8 *p50 __asm__("$5") = r->p50;
            register void (**tb)(u8 *, OppRes750 *) __asm__("$2");
            c &= 0x7F;
            tb = *(void (***)(u8 *, OppRes750 *))(p50 + 0x78);
            tb[c](th, r);
        } else {
            _opp_D_003736C0[c](th, r);
            /* DEBT(REG): no code; extra references that give the hoisted table address its original priority */
            __asm__("" : : "r"(_opp_D_003736C0));
            __asm__("" : : "r"(_opp_D_003736C0));
            __asm__("" : : "r"(_opp_D_003736C0));
            __asm__("" : : "r"(_opp_D_003736C0));
            __asm__("" : : "r"(_opp_D_003736C0));
        }
        n = *(u16 *)(th + 0x218) + 1;
        *(s16 *)(th + 0x218) = n;
        if (sub[0x19] & 0x80) {
            OPP_M_COPY(m, p4010);
        }
        i = seq[(s16)n];
        } while (i >= 0);
    }
    _opp750_func_002B39C0(0x400);
}


extern u8 _anm_drawoff[] __asm__("owu_chr_drawoff_back");
void _anm_func_002B5880(void *dst, void *m, void *src) __asm__("func_002B5880");
void _anm_func_002B52C0(void *a, void *b, void *c) __asm__("func_002B52C0");
void _anm_op_rot_m_z(void *a, void *b, float f) __asm__("op_rot_m_z");
void _anm_func_002B56D8(void *a, void *b, void *c) __asm__("func_002B56D8");
void _anm_op_m_copy(void *a, void *b) __asm__("op_m_copy");
void _anm_opus_draw_off(void *o, s32 id) __asm__("opus_draw_off");
s32 _anm_func_002CD590(void *a, void *b) __asm__("func_002CD590");

/* one float of the sub, clamped to 0..255 and stored as a byte (alpha); a plain block, not do/while(0): a loop end
 * would get an 8-byte label alignment */
#define ANM_CLAMP_BYTE(src_, off_, dst_) \
    { \
        register u32 v_ __asm__("$2"); \
        register u32 k_ __asm__("$3"); \
        MIPS_ASM_LW(v_, off_, src_); \
        k_ = 0x437F0000; \
        VU0_QMTC2_NI(31, v_); \
        VU0_CTC2_NI(21, k_); \
        VU0_OP("vsub.xyzw $vf30, $vf0, $vf0"); \
        VU0_OP("vminii.xyzw $vf31, $vf31, I"); \
        VU0_OP("vmax.xyzw $vf31, $vf31, $vf30"); \
        VU0_OP("vftoi0.xyzw $vf31, $vf31"); \
        VU0_QMFC2_NI(v_, 31); \
        MIPS_ASM_SB(v_, 7, dst_); \
    }

void opp_anm(u8 *th, u8 *b)
{
    /* DEBT(REG): callee-saved registers pinned as in the original */
    register u8 *sub __asm__("$17") = *(u8 **)(th + 0x220);
    /* DEBT(REG): destination operand of the original asm blocks, prepared at function entry */
    register u8 *dst __asm__("$5") = th;
    register s8 *t __asm__("$16");
    float f0;
    register s32 c __asm__("$4"); /* DEBT(REG) */
    float rot;
    register u8 *m80 __asm__("$19");
    register u8 *m80b __asm__("$22");
    register u8 *p __asm__("$16");
    register u8 *m2C0 __asm__("$20");

    *(u32 *)(th + 4) = *(u32 *)(sub + 0xC8);
    {
        register s32 h __asm__("$2") = *(s16 *)(sub + 0xF2);
        t = (s8 *)(sub + 0xA8);
        c = t[0];
        f0 = (float)h;
        h = *(s16 *)(sub + 0xF4);
        rot = (float)h;
    }
    switch (c) {
    case 1:
        f0 = *(float *)(sub + 0x3C);
        break;
    case 2:
        ANM_CLAMP_BYTE(sub, 0x3C, dst)
        break;
    }
    switch (t[1]) {
    case 1:
        f0 = *(float *)(sub + 0x4C);
        break;
    case 2:
        ANM_CLAMP_BYTE(sub, 0x4C, dst)
        break;
    }
    m80 = th + 0x80;
    {
        register u32 c0 __asm__("$3") = *(u16 *)(sub + 0xC0); /* DEBT(REG) */
        register u32 d0 __asm__("$2") = *(u32 *)(sub + 0xD0);
        *(u16 *)(th + 2) = c0;
        *(u32 *)(th + 8) = d0;
    }
    m80b = m80;
    op_unit_m_scale(m80, f0 * 0.000244140625f);
    if (t[2] != 0) {
        _anm_func_002B52C0(m80, m80, sub + 0x30);
    } else if (rot != 0.0f) {
        _anm_op_rot_m_z(m80, m80, rot);
    }
    MMI_ASM_LQ(2, 0x90, sub);
    MMI_ASM_SQ(2, 0x40, th);
    {
        /* DEBT(REG): the result is moved to its argument register first */
        register void *l __asm__("$5") = opus_local_get((ScriptThread *)th, (ScriptSub *)sub);
        __asm__ volatile("" : "+r"(l));
        _anm_func_002B5880(th + 0xB0, l, th + 0x40);
    }
    __asm__ volatile(""); /* DEBT(ORDER) */
    p = th + 0xC0;
    if (*(u16 *)(sub + 0xC0) & 0x100) {
        float k = 0.0625f;
        float x = *(float *)(th + 0xB0);
        float y = *(float *)(th + 0xB4);
        float z = *(float *)(th + 0xB8);
        *(float *)(th + 0xB0) = x + *(float *)(sub + 0x30) * k;
        *(float *)(th + 0xB4) = y + *(float *)(sub + 0x34) * k;
        *(float *)(th + 0xB8) = z + *(float *)(sub + 0x38) * k;
    }
    m2C0 = th + 0x2C0;
    {
        /* DEBT(REG): third argument loaded first */
        register u8 *a2 __asm__("$6") = m80b;
        __asm__ volatile("" : "+r"(a2));
        _anm_func_002B56D8(p, m2C0, a2);
    }
    {
        register u32 v __asm__("$3") = *(u32 *)(b + 0x54); /* DEBT(REG) */
        *(u8 **)(th + 0x10) = p;
        *(u32 *)(th + 0x14) = v;
    }
    p = th + 0x100;
    if (*(s16 *)(sub + 0xC6) != 0) {
        {
            register u8 *a1 __asm__("$5") = m80; /* DEBT(REG): second argument loaded first */
            __asm__ volatile("" : "+r"(a1));
            *(u8 **)(th + 0x1C) = p;
            _anm_op_m_copy(p, a1);
        }
        *(float *)(th + 0x138) += (float)*(s16 *)(sub + 0xC6) * 0.0625f;
        _anm_func_002B56D8(p, m2C0, p);
    } else {
        *(u8 **)(th + 0x1C) = 0;
    }
    *(u16 *)(th + 0xC) = *(u16 *)(sub + 0xC4);
    if (*(s16 *)(th + 0x212) == 0) {
        u8 *a = *(u8 **)(sub + 0xE0);
        *(u16 *)(sub + 0xEE) -= *(u16 *)(sub + 0xF0);
        if (*(s16 *)(sub + 0xEE) == 0) {
            register s32 n1 __asm__("$2") = *(u16 *)(sub + 0xEC) + 1; /* DEBT(REG) */
            u32 n;
            register s16 *e __asm__("$2"); /* DEBT(REG) */
            *(u16 *)(sub + 0xEC) = n1;
            n = n1 & 0xFFFF;
            if ((s32)n >= *(s16 *)(a + 4)) {
                if (*(s8 *)(a + ((n - 1) & 0xFFFF) * 8 + 0x14) & 0x80) {
                    *(u16 *)(sub + 0xEC) = 0;
                zero:
                    n = 0;
                } else {
                    if (*(u16 *)(sub + 0xC0) & 0x8000) {
                        *(u16 *)(sub + 0xEC) = 0;
                        goto zero;
                    }
                    _anm_opus_draw_off(b, *(s16 *)(th + 0x214));
                    --*(u16 *)(th + 0x218);
                    *(u16 *)(sub + 0xB0) |= 0x8000;
                    return;
                }
            }
            e = (s16 *)(a + (n * 8 + 0x10));
            __asm__ volatile("" : "+r"(e));
            *(s16 **)(sub + 0xE4) = e;
            *(s32 *)(sub + 0xE8) = e[0] + (s32)a;
            __asm__ volatile(""); /* DEBT(ORDER) */
            {
                register u32 w __asm__("$2") = (u16)e[1]; /* DEBT(REG) */
                *(u16 *)(sub + 0xEE) = w;
            }
        }
    }
    if (!(_anm_drawoff[sub[0x18]] & sub[0xB3])) {
        *(s32 *)(b + 0x54) = _anm_func_002CD590(*(void **)(sub + 0xE8), th);
    }
}


extern u8 _acd_drawoff[] __asm__("owu_chr_drawoff_back");
void _acd_func_002B5880(void *dst, void *m, void *src) __asm__("func_002B5880");
void _acd_func_002B56D8(void *a, void *b, void *c) __asm__("func_002B56D8");
void _acd_op_m_copy(void *a, void *b) __asm__("op_m_copy");
u8 *_acd_func_002CD590(u32 a, void *b) __asm__("func_002CD590");

/* DEBT(FAKE): values the original keeps in stack slots (spilled by its register allocator) and reloads at each use.
 * Not volatile: the epilogue sharing of the early returns depends on plain memory accesses. */
typedef struct {
    u8 *b;
    u8 *dst;
    u8 *base;
    void *l;
    s32 i;
    s32 j;
    u32 k;
    s32 n;
} AcdSpill;
/* DEBT(FAKE): empty asm statement that makes the compiler forget the spill-slot contents (forces the reload) */
#define ACD_MEM() __asm__ volatile("" : : : "memory")
/* DEBT(FAKE): one union type for the type-punned accesses the original does not disambiguate */
typedef union {
    s16 h;
    u8 *p;
} AcdAny;
/* DEBT(FAKE): volatile read of a spill slot (reload at this use) */
#define ACD_V(T, x) (*(T volatile *)&(x))
/* DEBT(ORDER): empty asm statement, a scheduling barrier */
#define ACD_SEQ() __asm__ volatile("")
/* DEBT(FAKE): assembler directives only (no instruction). The original asm block was written in noreorder mode and
 * its `b` has the `vdiv` of the other path in the delay slot (so vdiv also runs, harmlessly, on the zero path). */
#define ACD_NOREORDER() __asm__ volatile(".set noreorder")
#define ACD_REORDER() __asm__ volatile(".set reorder")

void func_002ACD20(u8 *th_, u8 *b_)
{
    AcdSpill sp;
    /* DEBT(REG): long-lived values pinned to the registers of the original */
    register u8 *th __asm__("$17") = th_;
    register u8 *sub __asm__("$20");
    register u8 *res __asm__("$22");
    register u8 *w __asm__("$19");
    register s32 n0 __asm__("$16");
    register u8 *m100 __asm__("$16");
    register u8 *m2C0 __asm__("$18");
    register u32 idx __asm__("$21");
    register s32 s7 __asm__("$23");
    u8 *pkt; /* not pinned: $30 (frame pointer) liveness is not tracked for explicit register variables */
    register float t __asm__("$f20");
    register float dt __asm__("$f21");
    register u8 *other __asm__("$7");
    register s32 a2 __asm__("$6");
    register s32 a1 __asm__("$5");
    register float f3 __asm__("$f3");
    register u32 cnt __asm__("$4");
    register u8 *rv __asm__("$2");

    sub = *(u8 **)(th + 0x220);
    sp.b = b_;
    {
        register u32 m __asm__("$5") = sub[0xB3];
        register u32 ix __asm__("$3") = sub[0x18];
        register u8 *tb __asm__("$4");
        MIPS_LUI_HI(tb, owu_chr_drawoff_back);
        MIPS_ADDIU_LO(tb, tb, owu_chr_drawoff_back);
        if (*(u8 *)(ix + (u32)tb) & m) {
            return;
        }
    }
    res = *(u8 **)(sub + 0xBC);
    {
        register u32 k __asm__("$2");
        register u8 *bb __asm__("$4");
        register u8 *bs __asm__("$5");
        register u8 *o __asm__("$3");
        register u32 h __asm__("$2");
        k = 0x70000000;
        ACD_SEQ();
        sp.k = k;
        ACD_MEM();
        bb = sp.b;
        ACD_SEQ();
        bs = res + 0x10;
        ACD_SEQ();
        k |= 0x3F00;
        ACD_SEQ();
        o = *(u8 **)(bb + 0x20);
        ACD_SEQ();
        sp.base = bs;
        sp.k = k;
        h = *(u16 *)(res + 0xA);
        ACD_SEQ();
        cnt = *(u16 *)(res + 8);
        ACD_SEQ();
        h <<= 8;
        other = o + h;
    }
    if (cnt == 0) {
        return;
    }
    f3 = *(float *)(sub + 0x30);
    a2 = (s32)f3;
    if (a2 <= 0) {
        return;
    }
    a1 = (s32)*(float *)(sub + 0x4C);
    {
        register s32 nv __asm__("$2") = a2 - a1;
        sp.n = nv;
        n0 = nv;
        if (nv <= 0) {
            return;
        }
    }
    {
        register u32 x __asm__("$2");
        register u32 dv __asm__("$3");
        register float s __asm__("$f1");
        register float k __asm__("$f0");
        register float zero __asm__("$f4");
        register float f2 __asm__("$f2");
        register u32 r __asm__("$4");
        register u8 *bp __asm__("$4");
        register u8 *p __asm__("$3");
        register float f1 __asm__("$f1");
        register float fa __asm__("$f2");
        register float f0 __asm__("$f0");
        register u32 e4 __asm__("$2");

        x = *(u16 *)(res + 6);
        w = th + 0x140;
        dv = *(u16 *)(res + 4);
        x -= cnt;
        s = *(float *)(sub + 0x34);
        x += 1;
        k = 0.00390625f;
        x &= 0xFFFF;
        r = x % dv;
        __asm__("" : "+r"(r)); /* DEBT(REG): non-volatile empty asm, keeps the value in its pinned register */
        dt = s * k;
        zero = 0.0f;
        t = dt * f3;
        x = r << 4;
        __asm__("" : "+r"(x));
        __asm__("lw %0, %1" : "=r"(bp) : "m"(sp.base)); /* DEBT(FAKE): reload of the spilled base pointer */
        p = bp + x;
        __asm__("" : "+r"(p));
        f2 = *(float *)(p + 0xC);
        if (zero < dt) {
            if (f2 < t) {
                dt = f2 / f3;
            }
        } else {
            dt = zero;
        }
        f1 = *(float *)(other + 0x3C);
        ACD_SEQ();
        fa = (float)a1;
        ACD_SEQ();
        f0 = *(float *)(sub + 0x3C);
        e4 = *(u32 *)(sub + 0xE4);
        ACD_SEQ();
        f1 -= f0;
        ACD_SEQ();
        *(u32 *)(w + 8) = e4;
        ACD_SEQ();
        f1 /= f3;
        ACD_SEQ();
        *(float *)(w + 4) = f1;
        ACD_SEQ();
        f1 *= fa;
        ACD_SEQ();
        f0 = *(float *)(other + 0x3C);
        ACD_SEQ();
        f0 -= f1;
        ACD_SEQ();
        *(float *)(w + 0) = f0;
    }
    {
        register u32 c0 __asm__("$2");
        register u32 c1 __asm__("$3");
        ACD_SEQ();
        c0 = *(u32 *)(other + 0xC8);
        c1 = *(u32 *)(sub + 0xC8);
        ACD_SEQ();
        *(u32 *)(w + 0x10) = c0;
        MMI_OP2Z("pextlb", c0, c0);
        MMI_OP2Z("pextlh", c0, c0);
        MMI_OP2Z("pextlb", c1, c1);
        MMI_OP2Z("pextlh", c1, c1);
        VU0_QMTC2_NI(29, a2);
        VU0_QMTC2_NI(30, c1);
        VU0_QMTC2_NI(31, c0);
        VU0_OP("vitof0.xyzw $vf29, $vf29");
        VU0_OP("vitof0.xyzw $vf30, $vf30");
        VU0_OP("vitof0.xyzw $vf31, $vf31");
        VU0_OP("vdiv Q, $vf0w, $vf29x");
        VU0_OP("vsub.xyzw $vf28, $vf30, $vf31");
        VU0_QMTC2_NI(27, a1);
        VU0_OP("vitof0.xyzw $vf27, $vf27");
        VU0_OP("vwaitq");
        VU0_OP("vmulq.xyzw $vf28, $vf28, Q");
        VU0_SQC2(28, 0x20, w);
        VU0_OP("vmulx.xyzw $vf28, $vf28, $vf27x");
        VU0_OP("vadd.xyzw $vf31, $vf31, $vf28");
        VU0_SQC2(31, 0x10, w);
    }
    sp.dst = th;
    t = 0.0f;
    {
        register void *l __asm__("$2");
        register u32 c80 __asm__("$2");
        register u8 *m80 __asm__("$3");
        register u32 c4 __asm__("$2");
        register u8 *bb __asm__("$5");
        l = opus_local_get((ScriptThread *)th, (ScriptSub *)sub);
        ACD_SEQ();
        sp.l = l;
        {
            register u8 *m40 __asm__("$4") = th + 0x40;
            __asm__ volatile("" : "+r"(m40));
            sp.i = 0;
            ACD_SEQ();
            sp.j = 0;
            _acd_op_m_copy(m40, l);
        }
        *(u32 *)(th + 8) = 0;
        ACD_SEQ();
        c80 = 0x80;
        ACD_SEQ();
        *(u16 *)(th + 2) = c80;
        ACD_SEQ();
        m80 = th + 0x80;
        __asm__ volatile("" : "+r"(m80));
        c4 = *(u32 *)(sub + 0xC4);
        ACD_SEQ();
        th[0x18] = 0;
        ACD_SEQ();
        *(u8 **)(th + 0x10) = m80;
        ACD_SEQ();
        *(u32 *)(th + 0xC) = c4;
        ACD_SEQ();
        idx = *(u16 *)(res + 6);
        ACD_SEQ();
        bb = ACD_V(u8 *, sp.b);
        ACD_SEQ();
        pkt = *(u8 **)(bb + 0x54);
    }
    if (n0 > 0) {
        register u32 d __asm__("$5");
        register u32 a0 __asm__("$4");
        register u8 *base __asm__("$3");
        register u8 *q __asm__("$6");

        d = *(u16 *)(res + 4);
        ACD_SEQ();
        s7 = idx - 1;
        goto top;
    next:
        d = *(u16 *)(res + 4);
        goto top;
    skip:
        s7 = a0 - 1;
    top:
        __asm__ volatile("" : "+r"(s7));
        a0 = s7 & 0xFFFF;
        {
            register u32 r __asm__("$2") = a0 % d;
            base = ACD_V(u8 *, sp.base);
            ACD_SEQ();
            r <<= 4;
            q = base + r;
        }
        {
            register float fq __asm__("$f2") = *(float *)(q + 0xC);
            if (!(t <= fq)) {
                goto other_path;
            }
        }
        {
            register u32 r __asm__("$2") = idx % d;
            register u32 kk __asm__("$4") = ACD_V(u32, sp.k);
            register u8 *p __asm__("$3");
            register long z __asm__("$2");
            ACD_SEQ();
            r <<= 4;
            p = base + r;
            VU0_LQC2_IN3(31, 0, p, q, kk);
            VU0_LQC2(30, 0, q);
            MIPS_MFC1(z, t);
            VU0_QMTC2_NI(28, z);
            VU0_OP("vsub.xyz $vf26, $vf30, $vf31");
            VU0_OP("vmul.xyz $vf29, $vf26, $vf26");
            VU0_OP("vaddy.x $vf29, $vf29, $vf29y");
            VU0_OP("vaddz.x $vf29, $vf29, $vf29z");
            VU0_OP("vsqrt Q, $vf29x");
            VU0_OP("vsubw.x $vf27, $vf28, $vf31w");
            VU0_OP("vwaitq");
            VU0_OP("vaddq.x $vf29, $vf0, Q");
            VU0_QMFC2_NI(z, 29);
            if ((s32)z != 0) {
                goto nz;
            }
            VU0_OP("vmove.xyzw $vf26, $vf0");
            ACD_NOREORDER();
            goto join;
        nz:
            VU0_OP("vdiv Q, $vf27x, $vf29x");
            ACD_REORDER();
            VU0_OP("vwaitq");
            VU0_OP("vmulq.xyz $vf26, $vf26, Q");
        join:
            VU0_OP("vadd.xyz $vf26, $vf26, $vf31");
            VU0_SQC2(26, 0xF0, th);
            MIPS_NOP();
        }
        m100 = th + 0x100;
        m2C0 = th + 0x2C0;
        op_unit_m_scale(m100, *(float *)w * 0.000244140625f);
        _acd_func_002B5880(th + 0x130, ACD_V(void *, sp.l), th + 0xF0);
        {
            register u8 *m80a __asm__("$4") = th;
            m80a += 0x80;
            __asm__ volatile("" : "+r"(m80a));
            _acd_func_002B56D8(m80a, m2C0, m100);
        }
        {
            register u8 *a0m __asm__("$4") = m100;
            if (((AcdAny *)(sub + 0xC6))->h != 0) {
                register float k16 __asm__("$f0");
                register float cv __asm__("$f2");
                __asm__ volatile("" : "+r"(a0m));
                ((AcdAny *)(th + 0x1C))->p = m100;
                {
                    register u8 *a1m __asm__("$5");
                    register u8 *a2m __asm__("$6");
                    register s32 h __asm__("$2");
                    register float f1v __asm__("$f1");
                    k16 = 0.0625f;
                    __asm__ volatile("" : "+f"(k16));
                    a1m = m2C0;
                    ACD_SEQ();
                    h = ((AcdAny *)(sub + 0xC6))->h;
                    ACD_SEQ();
                    a2m = a0m;
                    __asm__ volatile("" : "+r"(a2m));
                    f1v = *(float *)(th + 0x138);
                    __asm__ volatile("" : "+f"(f1v));
                    cv = (float)h;
                    *(float *)(th + 0x138) = f1v + cv * k16;
                    _acd_func_002B56D8(a0m, a1m, a2m);
                }
            } else {
                *(u8 **)(th + 0x1C) = 0;
            }
        }
        *(u8 **)(th + 0x14) = pkt;
        ACD_SEQ();
        {
            register u32 md __asm__("$3");
            register u8 *dst __asm__("$4");
            register u32 c __asm__("$2");
            {
                register u32 fr __asm__("$2") = *(u32 *)(w + 8);
                register u32 dv __asm__("$3") = *(u16 *)(sub + 0xE8);
                register u32 *tbl __asm__("$3");
                register u32 r __asm__("$4");
                fr >>= 8;
                r = fr % dv;
                tbl = *(u32 **)(sub + 0xE0);
                md = *(u32 *)((r << 2) + (u32)tbl);
            }
            ACD_SEQ();
            dst = ACD_V(u8 *, sp.dst);
            VU0_LQC2_OFF_IN3(31, 0x10, 0, w, dst, md);
            VU0_LQC2(30, 0x20, w);
            VU0_OP("vftoi0.xyzw $vf29, $vf31");
            VU0_OP("vadd.xyzw $vf28, $vf31, $vf30");
            VU0_QMFC2_NI(c, 29);
            MMI_OP2Z("ppach", c, c);
            MMI_OP2Z("ppacb", c, c);
            MIPS_ASM_SW(c, 4, dst);
            VU0_SQC2(28, 0x10, w);
            {
                register u32 a0p __asm__("$4") = md;
                __asm__ volatile("" : "+r"(a0p));
                rv = _acd_func_002CD590(a0p, th);
            }
        }
        ACD_SEQ();
        t += dt;
        ACD_SEQ();
        {
            register s32 i __asm__("$5");
            register s32 nn __asm__("$6");
            register float f2 __asm__("$f2");
            register float f0 __asm__("$f0");
            register float f1 __asm__("$f1");
            register float f3t __asm__("$f3");
            register s32 sh __asm__("$2");
            register u32 e __asm__("$3");
            register s32 lt __asm__("$4");
            i = ACD_V(s32, sp.i);
            pkt = rv;
            i += 1;
            sp.i = i;
            ACD_SEQ();
            f2 = *(float *)(sub + 0x38);
            f0 = *(float *)(w + 0);
            MIPS_CVT_W_S(f3t, f2);
            MIPS_MFC1(sh, f3t);
            f1 = *(float *)(w + 4);
            e = *(u32 *)(w + 8);
            f0 -= f1;
            ACD_SEQ();
            nn = ACD_V(s32, sp.n);
            sh <<= 1;
            e -= sh;
            lt = i < nn;
            ACD_SEQ();
            *(u32 *)(w + 8) = e;
            *(float *)(w + 0) = f0;
            if (lt) {
                goto next;
            }
        }
        goto done;
    other_path:
        {
            register u32 j __asm__("$2") = sp.j;
            register u32 j1 __asm__("$3");
            register u32 lim __asm__("$2");
            idx = a0;
            ACD_SEQ();
            j1 = j + 1;
            ACD_SEQ();
            lim = *(u16 *)(res + 8);
            ACD_SEQ();
            j1 &= 0xFFFF;
            sp.j = j1;
            if (j1 < lim) {
                goto skip;
            }
        }
    }
done:
    {
        register s32 f __asm__("$2") = *(u16 *)(sub + 0xC0) & 0x4000;
        *(u16 *)(sub + 0xC0) = f;
        if (f == 0) {
            *(u32 *)(sub + 0xE4) += 0x200;
        }
    }
    {
        register u8 *bb __asm__("$3") = ACD_V(u8 *, sp.b);
        *(u8 **)(bb + 0x54) = pkt;
    }
}


extern u8 _yod_drawoff[] __asm__("owu_chr_drawoff_back");
void _yod_func_002B5880(void *dst, void *m, void *src) __asm__("func_002B5880");
void _yod_func_002B56D8(void *a, void *b, void *c) __asm__("func_002B56D8");
void _yod_func_002B5978(void *dst, void *src, float s) __asm__("func_002B5978");
void _yod_op_m_copy(void *a, void *b) __asm__("op_m_copy");
u8 *_yod_func_002CD590(u32 a, void *b) __asm__("func_002CD590");
u8 *_yod_opus_no_get(void *o, void *sub, s32 id) __asm__("opus_no_get");
float _yod_MsGetChrGround(s32 id) __asm__("MsGetChrGround");

/* DEBT(FAKE): values the original keeps in stack slots (spilled by its register allocator) and reloads at each use */
typedef struct {
    u8 *b;
    u8 *other;
    u8 *dst;
    u8 *pkt;
    void *l;
    s32 j;
    u8 *m40;
    s32 n;
    s32 s7;
} YodSpill;
/* DEBT(FAKE): volatile read of a spill slot (reload at this use) */
#define YOD_V(T, x) (*(T volatile *)&(x))
/* DEBT(ORDER): empty asm statement, a scheduling barrier */
#define YOD_SEQ() __asm__ volatile("")
/* DEBT(FAKE): empty asm statement that makes the compiler forget the spill-slot contents (forces the reload) */
#define YOD_MEM() __asm__ volatile("" : : : "memory")
/* DEBT(FAKE): assembler directives only (no instruction). The original asm blocks were written in noreorder mode:
 * no nop between an FPU compare and its branch, and a `b` with the `vdiv` of the other path in its delay slot. */
#define YOD_NOREORDER() __asm__ volatile(".set noreorder")
#define YOD_REORDER() __asm__ volatile(".set reorder")
/* DEBT(FAKE): one union type for the type-punned accesses the original does not disambiguate */
typedef union {
    s16 h;
    u8 *p;
} YodAny;

void opp_anm_yodare(u8 *th_, u8 *b_)
{
    YodSpill sp;
    /* DEBT(REG): long-lived values pinned to the registers of the original */
    register u8 *th __asm__("$17") = th_;
    register u8 *sub __asm__("$21");
    register u8 *res __asm__("$23");
    register u8 *s3 __asm__("$19");
    register u8 *base __asm__("$16");
    register u8 *m100 __asm__("$16");
    register u8 *w __asm__("$18");
    register s32 n0 __asm__("$20");
    register u8 *m2C0 __asm__("$20");
    register u32 idx __asm__("$22");
    s32 i; /* not pinned: $30 liveness is not tracked for explicit register variables */
    register float lim __asm__("$f20");
    register float t __asm__("$f21");
    register float dt __asm__("$f22");
    register float f3 __asm__("$f3");
    register u32 a2 __asm__("$6");
    register u32 a1 __asm__("$5");
    register u8 *pB0 __asm__("$4");
    register u8 *rv __asm__("$2");
    register float big __asm__("$f0");

    sub = *(u8 **)(th + 0x220);
    sp.b = b_;
    {
        register u32 m __asm__("$5") = sub[0xB3];
        register u32 ix __asm__("$3") = sub[0x18];
        register u8 *tb __asm__("$4");
        MIPS_LUI_HI(tb, owu_chr_drawoff_back);
        MIPS_ADDIU_LO(tb, tb, owu_chr_drawoff_back);
        if (*(u8 *)(ix + (u32)tb) & m) {
            return;
        }
    }
    YOD_MEM();
    {
        register s32 id __asm__("$6") = *(s16 *)(sub + 0xA8);
        register u8 *a1v __asm__("$5");
        __asm__ volatile("" : "+r"(id));
        a1v = sub;
        __asm__ volatile("" : "+r"(a1v));
        sp.other = _yod_opus_no_get(sp.b, a1v, id);
    }
    {
        register s32 h __asm__("$2") = *(s16 *)(sub + 0xAA);
        __asm__ volatile("" : "+r"(h));
        big = 10000.0f;
        __asm__ volatile("" : "+f"(big));
        lim = (float)h;
    }
    res = *(u8 **)(sub + 0xBC);
    if (big <= lim) {
        lim = 65536.0f;
    } else {
        register float g __asm__("$f0") = _yod_MsGetChrGround(sub[0x18]);
        register float pr __asm__("$f1") = lim * 0.0625f;
        lim = g + pr;
    }
    {
        register u32 c __asm__("$2") = *(u16 *)(res + 4);
        register u8 *m40 __asm__("$3");
        register u8 *a0 __asm__("$4");
        register u8 *o __asm__("$6");
        register u8 *o40 __asm__("$5");
        register float f1 __asm__("$f1");
        register float f2 __asm__("$f2");
        register float f0 __asm__("$f0");
        register float f12 __asm__("$f12");
        __asm__ volatile("" : "+r"(c));
        m40 = th + 0x40;
        YOD_SEQ();
        sp.m40 = m40;
        YOD_SEQ();
        a0 = m40;
        YOD_SEQ();
        f1 = (float)(s32)c;
        f2 = 0.0625f;
        YOD_SEQ();
        f0 = *(float *)(sub + 0x4C);
        YOD_SEQ();
        c <<= 5;
        YOD_SEQ();
        o = YOD_V(u8 *, sp.other);
        YOD_SEQ();
        s3 = res + c;
        __asm__ volatile("" : "+r"(s3));
        f0 /= f1;
        f12 = 0.00390625f;
        YOD_SEQ();
        idx = *(u16 *)(res + 6);
        YOD_SEQ();
        o40 = o + 0x40;
        YOD_SEQ();
        base = res + 0x10;
        YOD_SEQ();
        t = 0.0f;
        __asm__ volatile("" : "+f"(t));
        dt = f0 * f2;
        _yod_func_002B5978(a0, o40, f12);
    }
    *(u32 *)(th + 0x50) = 0;
    YOD_SEQ();
    a2 = *(u16 *)(res + 4);
    {
        register u32 r __asm__("$2");
        register u32 ro __asm__("$5");
        register u8 *pp __asm__("$3");
        r = idx % a2;
        __asm__("" : "+r"(r)); /* DEBT(REG): non-volatile empty asm, keeps the value in its pinned register */
        ro = r << 4;
        __asm__("" : "+r"(ro));
        pp = base + ro;
        __asm__("" : "+r"(pp));
        *(u_long128 *)s3 = *(u_long128 *)pp;
    }
    YOD_MEM();
    {
        float y = *(float *)(s3 + 4);
        *(float *)(s3 + 0xC) = t;
        if (lim <= y) {
            *(float *)(s3 + 4) = lim;
            YOD_SEQ();
            *(u32 *)(th + 0x50) += 1;
            YOD_SEQ();
            a2 = *(u16 *)(res + 4);
        }
    }
    YOD_MEM();
    i = 1;
    s3 -= 0x10;
    t = dt + t;
    if (i < (s32)a2) {
        {
            register u8 *o __asm__("$2") = YOD_V(u8 *, sp.other);
            pB0 = sub + 0xB0;
            a1 = *(u16 *)(res + 4);
            __asm__("" : "+r"(a1)); /* DEBT(REG) */
            f3 = *(float *)(o + 0x30);
        }
        do {
            register u32 v __asm__("$2");
            register float f12 __asm__("$f12");
            VU0_LQC2(16, 0x10, s3);
            VU0_LQC2(17, 0, s3);
            VU0_LQC2(18, 0x40, th);
            VU0_OP("vadd.xyzw $vf31, $vf17, $vf18");
            VU0_OP("vsub.xyzw $vf31, $vf31, $vf16");
            VU0_OP("vmul.xyz $vf30, $vf31, $vf31");
            VU0_OP("vaddy.x $vf30, $vf30, $vf30y");
            VU0_OP("vaddz.x $vf30, $vf30, $vf30z");
            VU0_OP("vsqrt Q, $vf30x");
            VU0_OP("vwaitq");
            VU0_OP("vaddq.x $vf30, $vf0, Q");
            VU0_OP("vdiv Q, $vf0w, $vf30x");
            VU0_OP("vwaitq");
            VU0_OP("vmulq.xyz $vf29, $vf31, Q");
            MIPS_MFC1(v, dt);
            VU0_QMTC2_NI(31, v);
            VU0_OP("vmulx.xyz $vf29, $vf29, $vf31x");
            VU0_OP("vadd.xyz $vf29, $vf29, $vf16");
            VU0_SQC2(29, 0, s3);
            MIPS_ASM_SWC1(t, 0xC, s3);
            MIPS_ASM_LWC1(f12, 4, s3);
            YOD_NOREORDER();
            if (!(lim <= f12)) {
                goto no_hit;
            }
            MIPS_NOP();
            YOD_REORDER();
            MIPS_ASM_SWC1(lim, 4, s3);
            MIPS_ASM_LWU(v, 0x50, th);
            MIPS_ASM_ADDIU(v, 0x1);
            MIPS_ASM_SW(v, 0x50, th);
        no_hit:
            MIPS_ASM_ADDIU(i, 0x1);
            t += dt;
            MIPS_ASM_ADDIU(s3, -0x10);
        } while (i < (s32)a2);
    } else {
        register u8 *o __asm__("$3") = YOD_V(u8 *, sp.other);
        pB0 = sub + 0xB0;
        a1 = *(u16 *)(res + 4);
        __asm__("" : "+r"(a1)); /* DEBT(REG) */
        f3 = *(float *)(o + 0x30);
    }
    {
        register u32 v __asm__("$2");
        register s32 fl __asm__("$3");
        YOD_SEQ();
        MIPS_ASM_LW(v, 0x50, th);
        if (v != a1) {
            goto no_flag;
        }
        MIPS_ASM_LH(fl, 0, pB0);
        MIPS_ASM_ORI(fl, 0x1);
        MIPS_ASM_SH(fl, 0, pB0);
    no_flag:
        YOD_MEM();
    }
    {
        register s32 c1 __asm__("$5");
        register s32 c0 __asm__("$4");
        c1 = (s32)f3;
        if (c1 <= 0) {
            return;
        }
        c0 = (s32)*(float *)(sp.other + 0x4C);
        {
            register s32 nv __asm__("$2") = c1 - c0;
            sp.n = nv;
            n0 = nv;
            if (nv <= 0) {
                return;
            }
        }
        {
            register u8 *o __asm__("$3");
            register u32 x __asm__("$2");
            register float k __asm__("$f1");
            register float f0 __asm__("$f0");
            register float zero __asm__("$f2");
            register float lim2 __asm__("$f20");
            register float tt __asm__("$f21");
            register u8 *o2 __asm__("$6");
            register float fa __asm__("$f2");
            register float f1 __asm__("$f1");
            register u32 e4 __asm__("$2");

            o = YOD_V(u8 *, sp.other);
            YOD_SEQ();
            x = a2 << 4;
            YOD_SEQ();
            k = 0.0625f;
            __asm__ volatile("" : "+f"(k));
            s3 = base + x;
            __asm__ volatile("" : "+r"(s3));
            f0 = *(float *)(o + 0x34);
            YOD_SEQ();
            w = th + 0x140;
            YOD_SEQ();
            zero = 0.0f;
            __asm__ volatile("" : "+f"(zero));
            f0 /= f3;
            YOD_SEQ();
            lim2 = *(float *)(s3 + 0xC);
            __asm__ volatile("" : "+f"(lim2));
            dt = f0 * k;
            tt = dt * f3;
            if (zero < dt) {
                if (lim2 < tt) {
                    dt = lim2 / f3;
                }
            } else {
                dt = zero;
            }
            o2 = sp.other;
            __asm__ volatile("" : "+r"(o2));
            fa = (float)c0;
            YOD_SEQ();
            f1 = *(float *)(sub + 0x3C);
            f0 = *(float *)(o2 + 0x3C);
            e4 = *(u32 *)(sub + 0xE4);
            YOD_SEQ();
            f1 -= f0;
            YOD_SEQ();
            *(u32 *)(w + 8) = e4;
            YOD_SEQ();
            f1 /= f3;
            YOD_SEQ();
            *(float *)(w + 4) = f1;
            YOD_SEQ();
            f1 *= fa;
            YOD_SEQ();
            f0 = *(float *)(sub + 0x3C);
            YOD_SEQ();
            f0 -= f1;
            YOD_SEQ();
            *(float *)(w + 0) = f0;
            {
                register u32 q0 __asm__("$2");
                register u32 q1 __asm__("$3");
                YOD_SEQ();
                q0 = *(u32 *)(sub + 0xC8);
                q1 = *(u32 *)(o2 + 0xC8);
                YOD_SEQ();
                *(u32 *)(w + 0x10) = q0;
                MMI_OP2Z("pextlb", q0, q0);
                MMI_OP2Z("pextlh", q0, q0);
                MMI_OP2Z("pextlb", q1, q1);
                MMI_OP2Z("pextlh", q1, q1);
                VU0_QMTC2_NI(29, c1);
                VU0_QMTC2_NI(30, q1);
                VU0_QMTC2_NI(31, q0);
                VU0_OP("vitof0.xyzw $vf29, $vf29");
                VU0_OP("vitof0.xyzw $vf30, $vf30");
                VU0_OP("vitof0.xyzw $vf31, $vf31");
                VU0_OP("vdiv Q, $vf0w, $vf29x");
                VU0_OP("vsub.xyzw $vf28, $vf30, $vf31");
                VU0_QMTC2_NI(27, c0);
                VU0_OP("vitof0.xyzw $vf27, $vf27");
                VU0_OP("vwaitq");
                VU0_OP("vmulq.xyzw $vf28, $vf28, Q");
                VU0_SQC2(28, 0x20, w);
                VU0_OP("vmulx.xyzw $vf28, $vf28, $vf27x");
                VU0_OP("vadd.xyzw $vf31, $vf31, $vf28");
                VU0_SQC2(31, 0x10, w);
            }
        }
    }
    sp.dst = th;
    t = 0.0f;
    {
        register void *l __asm__("$2");
        register u32 c80 __asm__("$3");
        register u8 *m80 __asm__("$2");
        register u32 c4 __asm__("$3");
        register u32 x __asm__("$2");
        register u8 *bb __asm__("$2");
        register u8 *pk __asm__("$2");
        l = opus_local_get((ScriptThread *)th, (ScriptSub *)sub);
        i = 0;
        YOD_SEQ();
        sp.l = l;
        YOD_SEQ();
        {
            register u8 *m40 __asm__("$4") = YOD_V(u8 *, sp.m40);
            YOD_SEQ();
            sp.j = 0;
            _yod_op_m_copy(m40, l);
        }
        c80 = 0x80;
        YOD_SEQ();
        th[0x18] = 0;
        YOD_SEQ();
        *(u16 *)(th + 2) = c80;
        YOD_SEQ();
        m80 = th + 0x80;
        __asm__ volatile("" : "+r"(m80));
        *(u8 **)(th + 0x10) = m80;
        YOD_SEQ();
        c4 = *(u16 *)(res + 4);
        __asm__("" : "+r"(c4)); /* DEBT(FAKE): hides the zero-extension, the original masks the value again */
        YOD_SEQ();
        *(u32 *)(th + 8) = 0;
        YOD_SEQ();
        a2 = c4 & 0xFFFF;
        YOD_SEQ();
        *(u32 *)(th + 0xC) = 0;
        YOD_SEQ();
        x = a2 << 4;
        YOD_SEQ();
        c4 -= 1;
        YOD_SEQ();
        s3 = base + x;
        YOD_SEQ();
        idx = c4 & 0xFFFF;
        YOD_SEQ();
        bb = YOD_V(u8 *, sp.b);
        YOD_SEQ();
        pk = *(u8 **)(bb + 0x54);
        sp.pkt = pk;
    }
    if (n0 > 0) {
        register u32 a0 __asm__("$4");
        register u8 *q __asm__("$7");

        {
            register s32 s7i __asm__("$3") = idx - 1;
            sp.s7 = s7i;
        }
        goto top;
        /* DEBT(FAKE): an empty loop construct in front of the label gives it the 8-byte loop alignment of the
         * original (which was a real loop statement) */
        do {
        } while (0);
        for (;;) {
        next:
            a2 = *(u16 *)(res + 4);
            goto top;
        skip:
            a0 -= 1;
            sp.s7 = a0;
        top:
            {
                register u32 sv __asm__("$2") = YOD_V(s32, sp.s7);
                register u32 r __asm__("$2");
                a0 = sv & 0xFFFF;
                r = a0 % a2;
                r <<= 4;
                q = s3 + r;
            }
            lim = *(float *)(q + 0xC);
            if (!(t <= lim)) {
                goto other_path;
            }
            {
                register u32 kk __asm__("$2");
                register u32 r __asm__("$3");
                register u32 ro __asm__("$5");
                register u8 *p __asm__("$3");
                register long z __asm__("$2");
                kk = 0x70003F00;
                r = idx % a2;
                __asm__("" : "+r"(r)); /* DEBT(REG) */
                ro = r << 4;
                __asm__("" : "+r"(ro));
                p = s3 + ro;
                VU0_LQC2_IN3(31, 0, p, q, kk);
                VU0_LQC2(30, 0, q);
                MIPS_MFC1(z, t);
                VU0_QMTC2_NI(28, z);
                VU0_OP("vsub.xyz $vf26, $vf30, $vf31");
                VU0_OP("vmul.xyz $vf29, $vf26, $vf26");
                VU0_OP("vaddy.x $vf29, $vf29, $vf29y");
                VU0_OP("vaddz.x $vf29, $vf29, $vf29z");
                VU0_OP("vsqrt Q, $vf29x");
                VU0_OP("vsubw.x $vf27, $vf28, $vf31w");
                VU0_OP("vwaitq");
                VU0_OP("vaddq.x $vf29, $vf0, Q");
                VU0_QMFC2_NI(z, 29);
                if ((s32)z != 0) {
                    goto nz;
                }
                VU0_OP("vmove.xyzw $vf26, $vf0");
                YOD_NOREORDER();
                goto join;
            nz:
                VU0_OP("vdiv Q, $vf27x, $vf29x");
                YOD_REORDER();
                VU0_OP("vwaitq");
                VU0_OP("vmulq.xyz $vf26, $vf26, Q");
            join:
                VU0_OP("vadd.xyz $vf26, $vf26, $vf31");
                VU0_SQC2(26, 0xF0, th);
                MIPS_NOP();
            }
            m100 = th + 0x100;
            m2C0 = th + 0x2C0;
            op_unit_m_scale(m100, *(float *)w * 0.000244140625f);
            _yod_func_002B5880(th + 0x130, YOD_V(void *, sp.l), th + 0xF0);
            {
                register u8 *m80a __asm__("$4") = th;
                m80a += 0x80;
                __asm__ volatile("" : "+r"(m80a));
                _yod_func_002B56D8(m80a, m2C0, m100);
            }
            {
                register u8 *a0m __asm__("$4") = m100;
                if (((YodAny *)(sub + 0xC6))->h != 0) {
                    register float k16 __asm__("$f0");
                    register float cv __asm__("$f20");
                    register u8 *a1m __asm__("$5");
                    register u8 *a2m __asm__("$6");
                    register s32 h __asm__("$2");
                    register float f1v __asm__("$f1");
                    __asm__ volatile("" : "+r"(a0m));
                    ((YodAny *)(th + 0x1C))->p = m100;
                    k16 = 0.0625f;
                    __asm__ volatile("" : "+f"(k16));
                    a1m = m2C0;
                    YOD_SEQ();
                    h = ((YodAny *)(sub + 0xC6))->h;
                    YOD_SEQ();
                    a2m = a0m;
                    __asm__ volatile("" : "+r"(a2m));
                    f1v = *(float *)(th + 0x138);
                    __asm__ volatile("" : "+f"(f1v));
                    cv = (float)h;
                    *(float *)(th + 0x138) = f1v + cv * k16;
                    _yod_func_002B56D8(a0m, a1m, a2m);
                } else {
                    *(u8 **)(th + 0x1C) = 0;
                }
            }
            *(u8 **)(th + 0x14) = sp.pkt;
            YOD_SEQ();
            {
                register u32 md __asm__("$3");
                register u8 *dst __asm__("$4");
                register u32 c __asm__("$2");
                {
                    register u32 fr __asm__("$2") = *(u32 *)(w + 8);
                    register u32 dv __asm__("$3") = *(u16 *)(sub + 0xE8);
                    register u32 *tbl __asm__("$3");
                    register u32 r __asm__("$4");
                    fr >>= 8;
                    r = fr % dv;
                    tbl = *(u32 **)(sub + 0xE0);
                    md = *(u32 *)((r << 2) + (u32)tbl);
                }
                YOD_SEQ();
                dst = YOD_V(u8 *, sp.dst);
                VU0_LQC2_OFF_IN3(31, 0x10, 0, w, dst, md);
                VU0_LQC2(30, 0x20, w);
                VU0_OP("vftoi0.xyzw $vf29, $vf31");
                VU0_OP("vadd.xyzw $vf28, $vf31, $vf30");
                VU0_QMFC2_NI(c, 29);
                MMI_OP2Z("ppach", c, c);
                MMI_OP2Z("ppacb", c, c);
                MIPS_ASM_SW(c, 4, dst);
                VU0_SQC2(28, 0x10, w);
                {
                    register u32 a0p __asm__("$4") = md;
                    __asm__ volatile("" : "+r"(a0p));
                    rv = _yod_func_002CD590(a0p, th);
                }
            }
            YOD_SEQ();
            i += 1;
            {
                register u8 *o __asm__("$6");
                register float f2 __asm__("$f2");
                register float f0 __asm__("$f0");
                register float f1 __asm__("$f1");
                register float f3t __asm__("$f3");
                register s32 sh __asm__("$5");
                register s32 nn __asm__("$2");
                register u32 e __asm__("$3");
                register s32 lt __asm__("$4");
                register s32 sh2 __asm__("$2");
                o = YOD_V(u8 *, sp.other);
                YOD_SEQ();
                t += dt;
                YOD_SEQ();
                f2 = *(float *)(o + 0x38);
                YOD_SEQ();
                sp.pkt = rv;
                YOD_SEQ();
                MIPS_CVT_W_S(f3t, f2);
                MIPS_MFC1(sh, f3t);
                nn = YOD_V(s32, sp.n);
                YOD_SEQ();
                f0 = *(float *)(w + 0);
                f1 = *(float *)(w + 4);
                YOD_SEQ();
                lt = i < nn;
                YOD_SEQ();
                e = *(u32 *)(w + 8);
                YOD_SEQ();
                sh2 = sh << 1;
                YOD_SEQ();
                f0 -= f1;
                YOD_SEQ();
                e -= sh2;
                YOD_SEQ();
                *(u32 *)(w + 8) = e;
                *(float *)(w + 0) = f0;
                if (lt) {
                    goto next;
                }
            }
            goto done;
        other_path:
            {
                register u32 j __asm__("$2") = sp.j;
                register u32 j1 __asm__("$3");
                register u32 lm __asm__("$2");
                idx = a0;
                YOD_SEQ();
                j1 = j + 1;
                YOD_SEQ();
                lm = *(u16 *)(res + 8);
                YOD_SEQ();
                j1 &= 0xFFFF;
                sp.j = j1;
                if (j1 < lm) {
                    goto skip;
                }
            }
            break;
        }
    }
done:
    {
        register s32 f __asm__("$2") = *(u16 *)(sub + 0xC0) & 0x4000;
        *(u16 *)(sub + 0xC0) = f;
        if (f == 0) {
            register u8 *o __asm__("$3") = YOD_V(u8 *, sp.other);
            *(u32 *)(o + 0xE4) += 0x200;
        }
    }
    {
        register u8 *pk __asm__("$6") = YOD_V(u8 *, sp.pkt);
        register u8 *bb __asm__("$4") = YOD_V(u8 *, sp.b);
        *(u8 **)(bb + 0x54) = pk;
    }
}


int func_002B2F30(int, int, u8, u8);

void func_002AD890(AnimCtx *o, void *b)
{
    u8 *t = (u8 *)o->p220;
    int rgba;

    __asm__ volatile(
        "lqc2        $vf31, 0x40(%1)\n"
        "lui         $2, (0x437F0000 >> 16)\n"
        "ctc2.ni     $2, $vi21\n"
        "vsub.xyzw   $vf30, $vf0, $vf0\n"
        "vminii.xyzw $vf31, $vf31, I\n"
        "vmax.xyzw   $vf31, $vf31, $vf30\n"
        "vftoi0.xyzw $vf31, $vf31\n"
        "qmfc2.ni    %0, $vf31\n"
        "ppach       %0, $0, %0\n"
        "ppacb       %0, $0, %0\n"
        : "=&r"(rgba) : "r"(t) : "$2", "$4", "$5", "memory");
    *(int *)((u8 *)b + 0x54) = func_002B2F30(*(int *)((u8 *)b + 0x54), rgba, t[0xA8], t[0xA9]);
}

extern u8 _dtt_drawoff[] __asm__("owu_chr_drawoff_back");
extern u8 _dtt_gsenv[] __asm__("D_006F2CE0");
void _dtt_func_002B5880(void *dst, void *m, void *src) __asm__("func_002B5880");
void _dtt_op_unit_m(void *m) __asm__("op_unit_m");
void _dtt_func_002B52C0(void *a, void *b, void *c) __asm__("func_002B52C0");
void _dtt_func_002830A0(void *a) __asm__("func_002830A0");
int _dtt_func_002832F0(void *a) __asm__("func_002832F0");
void _dtt_func_002B2AD8(void *p, s32 n, s32 a, s32 b) __asm__("func_002B2AD8");

/* DEBT(ORDER): empty asm statement, a scheduling barrier */
#define DTT_SEQ() __asm__ volatile("")

void opp_dtt(u8 *th, u8 *b)
{
    u8 *sub = *(u8 **)(th + 0x220);
    u16 *tp;
    u8 *g;
    u8 *w;
    u8 *m80;
    register u8 *m40 __asm__("$16");
    u8 *pkt;
    float one;
    float k;
    float fx, fy;
    s32 fl;
    register u32 c __asm__("$2");
    u_long128 q;

    if (_dtt_drawoff[sub[0x18]] & sub[0xB3]) {
        return;
    }
    tp = *(u16 **)(sub + 0xA8);
    g = _dtt_gsenv;
    w = th + 0x100;
    MMI_SQ_ZERO(0, w);
    one = 1.0f;
    {
        /* DEBT(REG)/DEBT(ORDER): both operands of the original asm block are prepared before the store */
        register u8 *dst __asm__("$5") = th + 0x110;
        register u8 *src __asm__("$4") = sub + 0xC8;
        __asm__ volatile("" : : "r"(dst), "r"(src));
        *(float *)(w + 0xC) = one;
        MIPS_ASM_LW(c, 0, src);
        MMI_OP2Z("pextlb", c, c);
        MMI_OP2Z("pextlh", c, c);
        VU0_QMTC2_NI(31, c);
        VU0_OP("vitof0.xyzw $vf31, $vf31");
        VU0_SQC2(31, 0, dst);
    }
    k = 0.0625f;
    m80 = th + 0x80;
    op_unit_m_scale(m80, k);
    *(u_long128 *)(th + 0x40) = *(u_long128 *)(sub + 0x90);
    DTT_SEQ();
    {
        void *l = opus_local_get((ScriptThread *)th, (ScriptSub *)sub);
        m40 = th + 0x40;
        _dtt_func_002B5880(th + 0xB0, l, m40);
    }
    q = *(u_long128 *)(th + 0xB0);
    *(float *)(w + 0xC) = one;
    *(u_long128 *)(th + 0x100) = q;
    _dtt_op_unit_m(th);
    _dtt_func_002B52C0(th, th, sub + 0x30);
    MMI_SQ_ZERO(0x40, th);
    *(float *)(th + 0x48) = *(float *)(sub + 0x4C) * k;
    _dtt_func_002B5880(m40, th, m40);
    MMI_SQ_ZERO(0xB0, th);
    _dtt_func_002B5880(th, m80, m40);
    {
        /* DEBT(REG)/DEBT(ORDER): this block follows the original instruction order with pinned temporaries */
        register u8 *v0p __asm__("$2");
        register u64 v0q __asm__("$2");
        register u32 v1 __asm__("$3");
        register float f0 __asm__("$f0");
        register float f1 __asm__("$f1");
        register float f2 __asm__("$f2");
        register float f3 __asm__("$f3");
        register float f4 __asm__("$f4");

        v0p = th + 0x2C0;
        DTT_SEQ();
        v1 = tp[1];
        DTT_SEQ();
        *(u8 **)(w + 0x28) = v0p;
        DTT_SEQ();
        *(u8 **)(w + 0x20) = v0p;
        DTT_SEQ();
        f2 = (float)(s32)v1;
        DTT_SEQ();
        f4 = 0.00390625f;
        DTT_SEQ();
        f0 = *(float *)(th + 0);
        DTT_SEQ();
        f2 *= k;
        DTT_SEQ();
        v1 = tp[2];
        DTT_SEQ();
        *(float *)(w + 0x30) = f0;
        DTT_SEQ();
        f1 = (float)(s32)v1;
        DTT_SEQ();
        v0q = *(u64 *)(g + 0x20);
        DTT_SEQ();
        f0 = *(float *)(th + 4);
        DTT_SEQ();
        v0q &= 0x1FF;
        DTT_SEQ();
        v1 = tp[0];
        DTT_SEQ();
        *(float *)(w + 0x34) = f0;
        DTT_SEQ();
        f1 *= k;
        DTT_SEQ();
        fl = (s32)v0q;
        __asm__ volatile("" : "+r"(fl));
        f3 = *(float *)(th + 8);
        DTT_SEQ();
        *(u32 *)(w + 0x3C) = 0;
        DTT_SEQ();
        *(float *)(w + 0x38) = f3;
        DTT_SEQ();
        f0 = *(float *)(sub + 0x3C);
        DTT_SEQ();
        f2 *= f0;
        DTT_SEQ();
        f2 *= f4;
        DTT_SEQ();
        *(float *)(w + 0x58) = f2;
        DTT_SEQ();
        f0 = *(float *)(sub + 0x3C);
        DTT_SEQ();
        f1 *= f0;
        DTT_SEQ();
        f1 *= f4;
        DTT_SEQ();
        *(float *)(w + 0x5C) = f1;
        if (v1 != 0) {
            if (fl == 0) {
                fl = 0xD00;
            } else {
                fl = 0;
            }
        } else {
            if (fl != 0) {
                fl = 0xD00;
            }
        }
    }
    {
        register u64 bits __asm__("$2") = 0x24020000;
        register u64 hi __asm__("$5") = 0x200000000ULL;
        bits = fl | bits;
        pkt = *(u8 **)(b + 0x54);
        {
            register u8 *wa __asm__("$4") = w;
            register u8 *e __asm__("$3");
            register u64 q50 __asm__("$2");
            register u64 q40 __asm__("$3");
            __asm__ volatile("" : "+r"(wa));
            bits |= hi;
            DTT_SEQ();
            e = pkt + 0x10;
            DTT_SEQ();
            *(u64 *)(w + 0x40) = bits;
            DTT_SEQ();
            *(u8 **)(w + 0x24) = e;
            DTT_SEQ();
            q50 = *(u64 *)(g + 0x50);
            DTT_SEQ();
            *(u64 *)(w + 0x48) = q50;
            DTT_SEQ();
            q40 = *(u64 *)(g + 0x40);
            __asm__ volatile("" : "+r"(q40));
            *(u64 *)(w + 0x50) = q40;
            _dtt_func_002830A0(wa);
        }
    }
    if (_dtt_func_002832F0(w)) {
        u8 *e = *(u8 **)(w + 0x24);
        *(u8 **)(b + 0x54) = e;
        _dtt_func_002B2AD8(pkt, (s32)(e - pkt) >> 4, *(s32 *)(w + 0x2C) / 0x3000, 0);
    }
}


extern u8 _amm_drawoff[] __asm__("owu_chr_drawoff_back");
extern u8 *(*_amm_D_00373728[])(u8 *, u8 *, u8 *, u8 *) __asm__("D_00373728");
extern float _amm_sin[] __asm__("eff_sin_t");
extern u8 *_amm_chr_hd[] __asm__("owu_chr_hd");
void _amm_func_002B5880(void *dst, void *m, void *src) __asm__("func_002B5880");
void _amm_func_002B56D8(void *a, void *b, void *c) __asm__("func_002B56D8");
void _amm_func_002B5978(void *dst, void *src, float s) __asm__("func_002B5978");
void _amm_op_m_copy(void *a, void *b) __asm__("op_m_copy");
u8 *_amm_func_002CD590(u8 *a, void *b) __asm__("func_002CD590");
s32 _amm_func_00107428(void *chr, s32 bone, void *in, void *out) __asm__("func_00107428");
float _amm_func_00110AF0(void *chr) __asm__("func_00110AF0");
void _amm_opus_chara_root_m_get(void *m, void *chr) __asm__("opus_chara_root_m_get");
void _amm_opus_get_bone_matrix(void *m, void *chr, s32 bone) __asm__("opus_get_bone_matrix");

/* DEBT(FAKE): values the original keeps in stack slots (spilled by its register allocator) and reloads at each use */
typedef struct {
    u8 *b;
    u8 *pkt;
    s32 n;
} AmmSpill;
#define AMM_V(T, x) (*(T volatile *)&(x))
/* DEBT(ORDER): empty asm statement, a scheduling barrier */
#define AMM_SEQ() __asm__ volatile("")
/* DEBT(FAKE): empty asm statement that makes the compiler forget memory contents (forces a reload) */
#define AMM_MEM() __asm__ volatile("" : : : "memory")

void opp_anmm(u8 *th_, u8 *b_)
{
    AmmSpill sp;
    /* DEBT(REG): long-lived values pinned to the registers of the original */
    register u8 *th __asm__("$21") = th_;
    register u8 *hd __asm__("$22");
    register u8 *e __asm__("$20");
    register u8 *r __asm__("$23");
    u8 *next; /* not pinned: $30 liveness is not tracked for explicit register variables */
    register u8 *m100 __asm__("$16");
    register u8 *mC0 __asm__("$17");
    register u8 *m140 __asm__("$18");
    register u8 *chr __asm__("$19");
    register s32 n __asm__("$5");
    register u32 cnt __asm__("$4");
    register u8 *pc __asm__("$6");
    register float *sin3 __asm__("$11");

    /* DEBT(ORDER): two empty statements (no instruction): the first "sets" e at function entry and the second lists
     * it as an input. This gives the prologue's save of $s4 the same scheduling priority as the save of $s5 and so
     * the original order (sd s5, sd s4, move s5,a0, ...).
     * DEBT(REG): the second one also keeps the argument copy in the pinned register. */
    __asm__("" : "=r"(e));
    __asm__ volatile("" : "+r"(th) : "r"(e));
    sp.b = b_;
    {
        u8 *sub = *(u8 **)(th + 0x220);
        hd = *(u8 **)(sub + 0xA8);
        th[0x210] = 0;
        e = hd + 0x20;
        {
            /* DEBT(ORDER): pinned argument, set before the other one as in the original */
            register void *lm __asm__("$5") = opus_local_get((ScriptThread *)th_, (ScriptSub *)sub);
            __asm__ volatile("" : "+r"(lm));
            _amm_op_m_copy(th + 0x40, lm);
        }
    }
    {
        register u32 c80 __asm__("$2");
        register u8 *m80 __asm__("$3");
        register u32 h4 __asm__("$2");
        register u8 *bb __asm__("$2");
        register u8 *pk __asm__("$2");
        *(u32 *)(th + 8) = 0;
        AMM_SEQ();
        c80 = 0x80;
        AMM_SEQ();
        *(u16 *)(th + 2) = c80;
        AMM_SEQ();
        m80 = th + 0x80;
        __asm__ volatile("" : "+r"(m80));
        h4 = *(u32 *)(hd + 4);
        AMM_SEQ();
        n = 0;
        __asm__ volatile("" : "+r"(n));
        th[0x18] = 0;
        AMM_SEQ();
        *(u8 **)(th + 0x1C) = m80;
        AMM_SEQ();
        *(u8 **)(th + 0x10) = m80;
        AMM_SEQ();
        *(u32 *)(th + 0xC) = h4;
        AMM_SEQ();
        bb = AMM_V(u8 *, sp.b);
        AMM_SEQ();
        cnt = *(u16 *)(hd + 0);
        AMM_SEQ();
        pk = *(u8 **)(bb + 0x54);
        sp.pkt = pk;
    }
    if (cnt == 0) {
        goto out;
    }
    /* DEBT(FAKE): an empty loop construct in front of the label gives it the 8-byte loop alignment of the original */
    do {
    } while (0);
top:
    pc = *(u8 **)(e + 0);
    {
        register u8 *bb __asm__("$3") = sp.b;
        if (pc == 0) {
            goto empty;
        }
        {
            register u32 h __asm__("$2") = *(u16 *)(e + 0x4C);
            register u8 *o __asm__("$4");
            register s32 f212 __asm__("$3");
            AMM_SEQ();
            o = *(u8 **)(bb + 0x20);
            AMM_SEQ();
            h <<= 8;
            f212 = *(s16 *)(th + 0x212);
            r = o + h;
            if (f212 != 0) {
                register u32 c __asm__("$2") = *(u32 *)(e + 0x1C);
                *(u32 *)(th + 4) = c;
                VU0_LQC2(16, 0x10, e);
                n += 1;
                next = e + 0x50;
                sp.n = n;
                goto dispatch;
            }
        }
    }
    {
        register u32 c __asm__("$2") = e[9];
        register u32 c8 __asm__("$3");
        c -= 1;
        c8 = c & 0xFF;
        e[9] = c;
        if (c8 == 0) {
            /* DEBT(REG): the `lui` half of the callback table address, kept in $s0 across the loop as in the original */
            register u8 *tblhi __asm__("$16");
            n += 1;
            MIPS_LUI_HI(tblhi, D_00373728);
            sp.n = n;
            next = e + 0x50;
        again:
            {
                register u32 op __asm__("$2") = *(u16 *)pc;
                register u8 *tbl __asm__("$7");
                register u8 *slot __asm__("$3");
                register u8 *bb __asm__("$5");
                register u8 *a0v __asm__("$4");
                MIPS_ADDIU_LO(tbl, tblhi, D_00373728);
                a0v = th;
                __asm__ volatile("" : "+r"(a0v));
                slot = (u8 *)(op & 0xFF);
                AMM_SEQ();
                *(u16 *)(th + 0x21A) = op;
                AMM_SEQ();
                slot = (u8 *)((u32)slot << 2);
                slot += (u32)tbl;
                __asm__ volatile("" : "+r"(slot));
                bb = AMM_V(u8 *, sp.b);
                __asm__ volatile("" : "+r"(bb));
                pc = (*(u8 *(**)(u8 *, u8 *, u8 *, u8 *))slot)(a0v, bb, pc, e);
            }
            {
                register u32 fl __asm__("$3") = th[0x210];
                if (fl == 0) {
                    goto again;
                }
                e[9] = fl;
                *(u8 **)(e + 0) = pc;
                th[0x210] = 0;
                if (pc == 0) {
                    goto cont_reload;
                }
            }
        } else {
            n += 1;
            next = e + 0x50;
            sp.n = n;
        }
    }
    {
        register s32 h0 __asm__("$2");
        register s32 h1 __asm__("$3");
        register u32 w0 __asm__("$4");
        register u32 w1 __asm__("$5");
        register s32 g0 __asm__("$6");
        register s32 g1 __asm__("$7");
        AMM_SEQ();
        VU0_LQC2(16, 0x10, e);
        VU0_LQC2(17, 0x20, e);
        VU0_LQC2(18, 0x30, e);
        MIPS_ASM_LH(h0, 0xC, e);
        MIPS_ASM_LH(h1, 0xE, e);
        MIPS_ASM_LWU(w0, 0x1C, e);
        MIPS_ASM_LWU(w1, 0x2C, e);
        MIPS_ASM_LH(g0, 0x3C, e);
        MIPS_ASM_LH(g1, 0x3E, e);
        VU0_OP("vadd.xyzw $vf17, $vf17, $vf18");
        VU0_OP("vadd.xyzw $vf16, $vf16, $vf17");
        MIPS_ADD(h0, h0, h1);
        MMI_OP3V("paddb", w0, w0, w1);
        MIPS_ADD(g0, g0, g1);
        VU0_SQC2(17, 0x20, e);
        VU0_SQC2(16, 0x10, e);
        MIPS_ASM_SH(h0, 0xC, e);
        MIPS_ASM_SW(w0, 0x1C, e);
        MIPS_ASM_SW(w0, 0x4, th);
        MIPS_ASM_SW(w1, 0x2C, e);
        MIPS_ASM_SH(g0, 0x3C, e);
    }
dispatch:
    switch (e[0x4E]) {
    case 0:
        {
            register u32 k __asm__("$2") = 0x3D800000;
            VU0_QMTC2_NI(31, k);
            VU0_OP("vmulx.xyzw $vf16, $vf16, $vf31x");
        }
        sin3 = _amm_sin;
        break;
    case 2:
        {
            register u32 a __asm__("$3");
            register u32 k __asm__("$2");
            float *tb;
            register u32 ix __asm__("$2");
            register float f0 __asm__("$f0");
            register float f1 __asm__("$f1");
            MIPS_ASM_LW(a, 0x18, e);
            VU0_QMTC2_NI(31, a);
            VU0_OP("vftoi0.xyzw $vf31, $vf31");
            VU0_QMFC2_NI(a, 31);
            tb = _amm_sin;
            /* DEBT(FAKE): hides the table address so that only its `lui` half is shared with the reload below */
            __asm__("" : "+r"(tb));
            a &= 0xFFF;
            ix = a << 2;
            AMM_SEQ();
            f0 = *(float *)(e + 0x10);
            AMM_SEQ();
            ix += (u32)tb;
            AMM_SEQ();
            a += 0x400;
            AMM_SEQ();
            f1 = *(float *)ix;
            AMM_SEQ();
            a &= 0xFFF;
            AMM_SEQ();
            ix = a << 2;
            AMM_SEQ();
            f0 = f1 * f0;
            AMM_SEQ();
            ix += (u32)tb;
            AMM_SEQ();
            *(float *)(th + 0xC0) = f0;
            AMM_SEQ();
            f1 = *(float *)ix;
            AMM_SEQ();
            f0 = *(float *)(e + 0x10);
            f0 = f1 * f0;
            *(float *)(th + 0xC8) = f0;
            f1 = *(float *)(e + 0x14);
            *(float *)(th + 0xC4) = f1;
            AMM_SEQ();
            k = 0x3D800000;
            VU0_QMTC2_NI(31, k);
            VU0_LQC2(16, 0xC0, th);
            VU0_LQC2(30, 0x40, e);
            VU0_OP("vadd.xyz $vf16, $vf16, $vf30");
            VU0_OP("vmulx.xyzw $vf16, $vf16, $vf31x");
        }
        sin3 = _amm_sin;
        break;
    case 3:
        {
            register u32 a __asm__("$3");
            register u32 k __asm__("$2");
            float *tb;
            register u32 ix __asm__("$2");
            register float f0 __asm__("$f0");
            register float f1 __asm__("$f1");
            MIPS_ASM_LW(a, 0x18, e);
            VU0_QMTC2_NI(31, a);
            VU0_OP("vftoi0.xyzw $vf31, $vf31");
            VU0_QMFC2_NI(a, 31);
            tb = _amm_sin;
            /* DEBT(FAKE): hides the table address so that only its `lui` half is shared with the reload below */
            __asm__("" : "+r"(tb));
            a &= 0xFFF;
            ix = a << 2;
            AMM_SEQ();
            f0 = *(float *)(e + 0x10);
            AMM_SEQ();
            ix += (u32)tb;
            AMM_SEQ();
            a += 0x400;
            AMM_SEQ();
            f1 = *(float *)ix;
            AMM_SEQ();
            a &= 0xFFF;
            AMM_SEQ();
            ix = a << 2;
            AMM_SEQ();
            f0 = f1 * f0;
            AMM_SEQ();
            ix += (u32)tb;
            AMM_SEQ();
            *(float *)(th + 0xC0) = f0;
            AMM_SEQ();
            f1 = *(float *)ix;
            AMM_SEQ();
            f0 = *(float *)(e + 0x10);
            f0 = f1 * f0;
            *(float *)(th + 0xC8) = f0;
            f1 = *(float *)(e + 0x14);
            *(float *)(th + 0xC4) = f1;
            AMM_SEQ();
            k = 0x3D800000;
            VU0_QMTC2_NI(31, k);
            VU0_LQC2(16, 0xC0, th);
            VU0_OP("vmulx.xyzw $vf16, $vf16, $vf31x");
        }
        sin3 = _amm_sin;
        break;
    case 4:
        chr = _amm_chr_hd[r[0x18]];
        _amm_func_00107428(chr, (s32)*(float *)(e + 0x40), 0, th + 0xC0);
        _amm_func_00107428(chr, (s32)*(float *)(e + 0x44), 0, th + 0xD0);
        {
            register u32 k7 __asm__("$8") = 0x70000000;
            register u32 k __asm__("$2") = 0x3D800000;
            __asm__ volatile("" : "+r"(k7));
            VU0_QMTC2_NI(27, k);
            VU0_OP("vmulx.xyzw $vf16, $vf16, $vf27x");
            VU0_LQC2(29, 0x40, e);
            VU0_LQC2(30, 0xC0, th);
            VU0_LQC2(31, 0xD0, th);
            VU0_OP("vsub.xyz $vf31, $vf31, $vf30");
            VU0_OP("vmulz.xyz $vf31, $vf31, $vf29z");
            VU0_OP("vadd.xyz $vf31, $vf31, $vf30");
            VU0_OP("vadd.xyz $vf16, $vf31, $vf16");
        }
        sin3 = _amm_sin;
        break;
    case 5:
        {
            register u32 ci __asm__("$8");
            float len;
            VU0_SQC2(16, 0xC0, th);
            ci = r[0x18];
            m100 = th + 0x100;
            m140 = th + 0x140;
            mC0 = th + 0xC0;
            chr = _amm_chr_hd[ci];
            len = _amm_func_00110AF0(chr);
            _amm_opus_chara_root_m_get(m100, chr);
            _amm_opus_get_bone_matrix(m140, chr, (s32)*(float *)(e + 0x40));
            _amm_func_002B56D8(m100, m100, m140);
            _amm_func_002B5978(mC0, mC0, 10.0f / len);
            _amm_func_002B5880(mC0, m100, mC0);
            VU0_LQC2(16, 0xC0, th);
        }
        sin3 = _amm_sin;
        break;
    default:
        sin3 = _amm_sin;
        break;
    }
    {
        register u32 v0 __asm__("$2");
        register u32 v1 __asm__("$3");
        register u32 a0 __asm__("$4");
        register u32 a1 __asm__("$5");
        register s32 a2 __asm__("$6");
        register u32 a3 __asm__("$7");
        register u32 t0 __asm__("$8");
        register u32 t1 __asm__("$9");
        register long t2 __asm__("$10");
        register float f13 __asm__("$f13");
        register float f14 __asm__("$f14");
        MMI_OP3ZZ("paddw", v0);
        v0 = 0x3F800000;
        __asm__ volatile("" : "+r"(v0));
        MMI_OP3_Z2("pextlw", v1, v0);
        MMI_OP2Z("pextlw", a0, v1);
        MMI_OP3_Z2("pextlw", a1, v1);
        MIPS_ADDI0(t2, -0x1);
        MIPS_ASM_DSRL32(t2, 0);
        MIPS_ASM_LH(a2, 0x3C, e);
        MIPS_ASM_DSLL(a2, 2);
        MIPS_ASM_ANDI(a2, 0x3FFC);
        MIPS_ADD(a3, a2, sin3);
        MIPS_ASM_LWU(a3, 0, a3);
        MIPS_ASM_MTC1_ZERO(f14);
        MIPS_ASM_MTC1(f13, a3);
        MIPS_ASM_FPU_OP3("sub.s", f13, f14, f13);
        MIPS_MFC1(t0, f13);
        MIPS_ASM_AND(t0, t0, t2);
        MIPS_ADDI(a2, 0x1000);
        MIPS_ASM_ANDI(a2, 0x3FFC);
        MIPS_ADD(t1, a2, sin3);
        MIPS_ASM_LWU(t1, 0, t1);
        MMI_OP3V("pextlw", v0, a3, t1);
        MMI_OP3V("pextlw", v1, t1, t0);
        MIPS_ASM_LH(a2, 0xC, e);
        a3 = 0x39800000;
        __asm__ volatile("" : "+r"(a3));
        VU0_QMTC2_NI(26, a2);
        VU0_QMTC2_NI(27, a3);
        VU0_QMTC2_NI(20, v0);
        VU0_QMTC2_NI(21, v1);
        VU0_QMTC2_NI(22, a0);
        VU0_QMTC2_NI(23, a1);
        VU0_OP("vitof0.xyzw $vf26, $vf26");
        VU0_LQC2(28, 0x40, th);
        VU0_LQC2(29, 0x50, th);
        VU0_LQC2(30, 0x60, th);
        VU0_LQC2(31, 0x70, th);
        VU0_OP("vmulx.x $vf26, $vf26, $vf27x");
        VU0_LQC2(12, 0x2C0, th);
        VU0_LQC2(13, 0x2D0, th);
        VU0_LQC2(14, 0x2E0, th);
        VU0_LQC2(15, 0x2F0, th);
        VU0_OP("vmulx.xyzw $vf20, $vf20, $vf26x");
        VU0_OP("vmulx.xyzw $vf21, $vf21, $vf26x");
        VU0_OP("vmulx.xyzw $vf22, $vf22, $vf26x");
        VU0_OP("vmulax.xyzw ACC, $vf28, $vf16x");
        VU0_OP("vmadday.xyzw ACC, $vf29, $vf16y");
        VU0_OP("vmaddaz.xyzw ACC, $vf30, $vf16z");
        VU0_OP("vmaddw.xyzw $vf23, $vf31, $vf0w");
        VU0_OP("vmulax.xyzw ACC, $vf12, $vf20x");
        VU0_OP("vmadday.xyzw ACC, $vf13, $vf20y");
        VU0_OP("vmaddaz.xyzw ACC, $vf14, $vf20z");
        VU0_OP("vmaddw.xyzw $vf20, $vf15, $vf20w");
        VU0_OP("vmulax.xyzw ACC, $vf12, $vf21x");
        VU0_OP("vmadday.xyzw ACC, $vf13, $vf21y");
        VU0_OP("vmaddaz.xyzw ACC, $vf14, $vf21z");
        VU0_OP("vmaddw.xyzw $vf21, $vf15, $vf21w");
        VU0_OP("vmulax.xyzw ACC, $vf12, $vf22x");
        VU0_OP("vmadday.xyzw ACC, $vf13, $vf22y");
        VU0_OP("vmaddaz.xyzw ACC, $vf14, $vf22z");
        VU0_OP("vmaddw.xyzw $vf22, $vf15, $vf22w");
        VU0_OP("vmulax.xyzw ACC, $vf12, $vf23x");
        VU0_OP("vmadday.xyzw ACC, $vf13, $vf23y");
        VU0_OP("vmaddaz.xyzw ACC, $vf14, $vf23z");
        VU0_OP("vmaddw.xyzw $vf23, $vf15, $vf23w");
        VU0_SQC2(20, 0x80, th);
        VU0_SQC2(21, 0x90, th);
        VU0_SQC2(22, 0xA0, th);
        VU0_SQC2(23, 0xB0, th);
    }
    {
        register s32 f212 __asm__("$12") = *(s16 *)(th + 0x212);
        u8 *an;
        register u8 *tha __asm__("$5");
        if (f212 == 0) {
            /* DEBT(FAKE): keeps the known-zero register from being reused as the constant 0 below */
            __asm__ volatile("" : "+r"(f212));
            an = *(u8 **)(e + 4);
            if (an == 0) {
                goto cont_reload;
            }
            {
                /* DEBT(REG): temporaries pinned to the registers of the original */
                register u32 c __asm__("$2");
                register u32 kb __asm__("$3");
                register u8 *q __asm__("$2");
                register s32 t __asm__("$2");
                c = e[0xA];
                c -= 1;
                kb = c & 0xFF;
                e[0xA] = c;
                if (kb == 0) {
                    c = e[0xB];
                    c += 1;
                    e[0xB] = c;
                    AMM_SEQ();
                    kb = c & 0xFF;
                    t = *(s16 *)(an + 4);
                    t = (s32)kb < t;
                    if (t == 0) {
                        c = an[4];
                        c -= 1;
                        kb = c & 0xFF;
                        kb <<= 3;
                        q = (u8 *)(kb + (u32)an);
                        __asm__ volatile("" : "+r"(q));
                        t = *(s8 *)(q + 0x14);
                        t &= 0x80;
                        if (t != 0) {
                            e[0xB] = 0;
                        zero:
                            kb = 0;
                        } else {
                            t = e[8];
                            t &= 0x80;
                            if (t != 0) {
                                e[0xB] = 0;
                                goto zero;
                            }
                            /* DEBT(FAKE): keeps the known-zero register from being reused as the constant 0 below */
                            __asm__ volatile("" : "+r"(t));
                            *(u8 **)(e + 0) = 0;
                            goto cont_reload;
                        }
                    }
                    q = (u8 *)(kb << 3);
                    q += (u32)an;
                    {
                        register s32 d __asm__("$3") = *(s16 *)(q + 0x12);
                        e[0xA] = d / 512;
                    }
                }
            }
        }
        if (_amm_drawoff[r[0x18]] & r[0xB3]) {
            goto cont_reload;
        }
        an = *(u8 **)(e + 4);
        tha = th;
        if (an == 0) {
            goto cont_reload;
        }
        {
            register u8 *a __asm__("$4");
            register u8 *pk __asm__("$2");
            a = (u8 *)(s32) * (s16 *)(an + e[0xB] * 8 + 0x10);
            __asm__ volatile("" : "+r"(a));
            pk = AMM_V(u8 *, sp.pkt);
            __asm__ volatile("" : "+r"(pk));
            a = (u8 *)((s32)a + (s32)an);
            *(u8 **)(th + 0x14) = pk;
            sp.pkt = _amm_func_002CD590(a, tha);
        }
        goto cont_reload;
    }
empty:
    n += 1;
    next = e + 0x50;
    sp.n = n;
    goto cont;
cont_reload:
    cnt = *(u16 *)(hd + 0);
cont:
    n = AMM_V(s32, sp.n);
    e = next;
    if (n < (s32)cnt) {
        goto top;
    }
out:
    {
        register u8 *pk __asm__("$2") = AMM_V(u8 *, sp.pkt);
        register u8 *bb __asm__("$3");
        __asm__ volatile("" : "+r"(pk));
        bb = AMM_V(u8 *, sp.b);
        *(u8 **)(bb + 0x54) = pk;
    }
}


typedef struct {
    u16 op;
    s16 arg;
} OppCmd16;

typedef struct {
    u16 op;
    u16 lo;
    u16 hi;
} OppCmdRgba;

typedef struct {
    u16 op;
    u8 dst;
    u8 src;
} OppCmdCopy;

typedef struct {
    u8 pad0[0x10];
    s32 tbl_off;
} OppAnmBlk;

typedef struct {
    u8 pad0[0x18];
    u8 chr_id;
    u8 pad19[5];
    u8 blk_idx;
    u8 pad1F[0x94];
    u8 bB3;
    u8 padB4[0x4C];
} OppSubRec;

typedef struct {
    u8 pad0[0xC0];
    float scale[4];
    u8 padD0[0x140];
    u8 b210;
    u8 pad211[9];
    u16 h21A;
    u8 pad21C[2];
    s8 b21E;
    u8 pad21F;
    OppSubRec *sub;
} OppAnimCtx;

s32 func_002AE200(u8 *a) {
    a[0x210] = 0xFF; /* DEBT(CAST): record type unknown, raw byte offset */
    return 0;
}

u16 *func_002AE210(AnimCtx *o, int b, u16 *p)
{
    o->b210 = o->h21A >> 8;
    return p + 1;
}

char *func_002AE228(s32 a, s32 b, s16 *p) {
    return (char *)p + p[1]; /* DEBT(CAST): s16 table whose second entry is a byte offset */
}

u8 *func_002AE238(AnimCtx *o, int b, u8 *p)
{
    register int v __asm__("$8") = o->h21A >> 8;
    register int out __asm__("$9");

    __asm__ volatile(
        "qmtc2.ni    %1, $vf30\n"
        "lui         $3, (0x3F800000 >> 16)\n"
        "lui         $5, (0x3FF19120 >> 16)\n"
        "ori         $5, $5, (0x3FF19120 & 0xFFFF)\n"
        "vrnext.xyzw $vf31, R\n"
        "vitof0.x    $vf30, $vf30\n"
        "qmtc2.ni    $3, $vf29\n"
        "qmtc2.ni    $5, $vf27\n"
        "vsub.x      $vf31, $vf31, $vf29\n"
        "vsubx.w     $vf25, $vf31, $vf27x\n"
        "vmul.x      $vf30, $vf31, $vf30\n"
        "vftoi0.x    $vf30, $vf30\n"
        "qmfc2.ni    %0, $vf30\n"
        "vrinit      R, $vf25w\n"
        : "=r"(out) : "r"(v) : "$2", "$3", "$4", "$5");
    o->b210 = out;
    return p + 2;
}

OppCmd16 *opp_anmm_anm(AnimCtx *o, G4AnimRes *r, OppCmd16 *p, G4AnimWork *w)
{
    OppSubRec *sub = &((OppSubRec *)r->p20)[w->h4C];
    OppAnmBlk *blk = (OppAnmBlk *)r->p60[sub->blk_idx];

    w->w4 = ((int *)(blk->tbl_off + (s32)blk))[p->arg];
    w->w8 = 0xFF010000;
    *(u8 *)&w->w8 = sub->bB3;
    w->wC = 0x100;
    w->w1C = 0x80808080;
    w->w2C = 0;
    w->w3C = 0;
    return p + 1;
}

u8 *opp_anmm_f(AnimCtx *o, int b, u8 *p, AnimWork *w)
{
    if ((s16)o->h21A & 0xF000) {
    } else {
        w->b08 |= 0x80;
    }
    return p + 2;
}

INCLUDE_ASM("build/ee_asm/game/op/opp_2AC750", opp_anmm_v);

INCLUDE_ASM("build/ee_asm/game/op/opp_2AC750", func_002AE3E0);

INCLUDE_ASM("build/ee_asm/game/op/opp_2AC750", opp_anmm_vr);

OppCmd16 *opp_anmm_scale(AnimCtx *o, int b, OppCmd16 *p, u8 *w)
{
    u16 v = p->arg;

    *(u16 *)(w + D_00373720[(o->h21A & 0x7000) >> 12]) = v;
    return p + 1;
}

OppCmd16 *func_002AE620(AnimCtx *o, int b, OppCmd16 *p, u8 *w)
{
    register u32 idx __asm__("$9") = o->h21A & 0x7000;
    register s16 *tbl __asm__("$10") = D_00373720;
    register s32 arg __asm__("$11") = p->arg;
    register u32 c2 __asm__("$3");
    register u32 c3 __asm__("$4");
    register u32 c4 __asm__("$5");
    register s64 r __asm__("$8");
    register s32 rv __asm__("$8");
    u16 *dst;

    __asm__("" : "+r"(idx), "+r"(tbl), "+r"(arg));
    VU0_QMTC2_NI(30, arg);
    c2 = 0x40000000;
    __asm__ volatile("" : "+r"(c2));
    c3 = 0x40400000;
    __asm__ volatile("" : "+r"(c3));
    c4 = 0x3FF19120;
    __asm__ volatile("" : "+r"(c4));
    VU0_OP("vrnext.xyzw $vf31, R");
    VU0_OP("vitof0.xyzw $vf30, $vf30");
    VU0_QMTC2_NI(29, c2);
    VU0_QMTC2_NI(28, c3);
    VU0_QMTC2_NI(27, c4);
    VU0_OP("vmul.x $vf31, $vf31, $vf29");
    VU0_OP("vsubx.w $vf25, $vf31, $vf27x");
    VU0_OP("vsub.x $vf31, $vf31, $vf28");
    VU0_OP("vmul.x $vf30, $vf31, $vf30");
    VU0_OP("vftoi0.x $vf30, $vf30");
    VU0_QMFC2_NI(r, 30);
    VU0_OP("vrinit R, $vf25w");
    rv = r;
    __asm__("" : "+r"(idx) : "r"(rv));
    idx >>= 11;
    rv = (s16)rv;
    {
        register s32 off __asm__("$4");
        register OppCmd16 *p6 __asm__("$6") = p;
        register OppCmd16 *ret __asm__("$2");
        idx += (u32)tbl;
        off = *(s16 *)idx;
        __asm__("" : "+r"(p6) : "r"(off));
        ret = p6 + 1;
        __asm__("" : "+r"(off) : "r"(ret));
        dst = (u16 *)(w + off);
        rv += *dst;
        *dst = rv;
        return ret;
    }
}

OppCmdRgba *opp_anmm_rgba(AnimCtx *o, int b, OppCmdRgba *p, AnimWork *w)
{
    if (o->h21A & 0x1000) {
        w->h2C = p->lo;
        w->h2E = p->hi;
    } else {
        w->h1C = p->lo;
        w->h1E = p->hi;
    }
    return p + 1;
}

u16 *opp_anmm_fin(AnimCtx *o, int b, u16 *p, AnimWork *w)
{
    w->b4E = (s16)o->h21A >> 12;
    if (w->b4E == 2) {
        w->f40 = w->f10;
        w->f44 = w->f14;
        w->f48 = w->f18;
    }
    return p + 1;
}

u16 *func_002AE728(AnimCtx *o, int b, u16 *p, AnimWork *w)
{
    u8 *q = (u8 *)&w->h1C;
    u16 mask = 0x1000;
    int i;

    p++;
    for (i = 0; i < 4; i++) {
        if ((s16)o->h21A & mask) {
            q[i] = *(u8 *)p;
            p++;
        }
        mask <<= 1;
    }
    return p;
}

u8 *func_002AE770(s32 a, s32 b, u8 *p, u8 *q) {
    q[0x4F] = p[2]; /* DEBT(CAST): record types unknown, raw byte offset */
    return p + 4;
}

u8 *opp_anmm_jloop(AnimCtx *o, int b, OppCmd16 *p, AnimWork *w)
{
    if (--w->b4F != 0) {
        return (u8 *)p + p->arg;
    }
    return (u8 *)(p + 1);
}

OppCmd16 *func_002AE7B0(AnimCtx *o, int b, OppCmd16 *p, u8 *w)
{
    register u32 idx __asm__("$9") = o->h21A & 0x7000;
    register s16 *tbl __asm__("$10") = D_00373720;
    register s32 arg __asm__("$11") = p->arg;
    register u32 c2 __asm__("$3");
    register u32 c3 __asm__("$4");
    register u32 c4 __asm__("$5");
    register s64 r __asm__("$8");
    register s32 rv __asm__("$8");
    u16 *dst;

    __asm__("" : "+r"(idx), "+r"(tbl), "+r"(arg));
    VU0_QMTC2_NI(30, arg);
    c2 = 0x40000000;
    __asm__ volatile("" : "+r"(c2));
    c3 = 0x40400000;
    __asm__ volatile("" : "+r"(c3));
    c4 = 0x3FF19120;
    __asm__ volatile("" : "+r"(c4));
    VU0_OP("vrnext.xyzw $vf31, R");
    VU0_OP("vitof0.xyzw $vf30, $vf30");
    VU0_QMTC2_NI(29, c2);
    VU0_QMTC2_NI(28, c3);
    VU0_QMTC2_NI(27, c4);
    VU0_OP("vmul.x $vf31, $vf31, $vf29");
    VU0_OP("vsubx.w $vf25, $vf31, $vf27x");
    VU0_OP("vsub.x $vf31, $vf31, $vf28");
    VU0_OP("vmul.x $vf30, $vf31, $vf30");
    VU0_OP("vftoi0.x $vf30, $vf30");
    VU0_QMFC2_NI(r, 30);
    VU0_OP("vrinit R, $vf25w");
    rv = r;
    __asm__("" : "+r"(idx) : "r"(rv));
    idx >>= 11;
    rv = (s16)rv;
    {
        register s32 off __asm__("$4");
        register OppCmd16 *p6 __asm__("$6") = p;
        register OppCmd16 *ret __asm__("$2");
        idx += (u32)tbl;
        off = *(s16 *)idx;
        __asm__("" : "+r"(p6) : "r"(off));
        ret = p6 + 1;
        __asm__("" : "+r"(off) : "r"(ret));
        dst = (u16 *)(w + off);
        rv += *dst;
        *dst = rv;
        return ret;
    }
}

#include "vu0.h"

u8 *func_002AE840(AnimCtx *o, int b, u8 *p, AnimWork *w)
{
    register s32 n256 __asm__("$7") = 0x100;
    register u32 c2 __asm__("$3");
    register u32 c3 __asm__("$4");
    register u32 c4 __asm__("$5");
    register s64 r __asm__("$6");
    register s32 lim __asm__("$8");
    s32 rv;
    register int off __asm__("$2");

    VU0_QMTC2_NI(30, n256);
    c2 = 0x40000000;
    __asm__ volatile("" : "+r"(c2));
    c3 = 0x40400000;
    __asm__ volatile("" : "+r"(c3));
    c4 = 0x3FF19120;
    VU0_OP("vrnext.xyzw $vf31, R");
    VU0_OP("vitof0.xyzw $vf30, $vf30");
    VU0_QMTC2_NI(29, c2);
    VU0_QMTC2_NI(28, c3);
    VU0_QMTC2_NI(27, c4);
    VU0_OP("vmul.x $vf31, $vf31, $vf29");
    VU0_OP("vsubx.w $vf25, $vf31, $vf27x");
    VU0_OP("vsub.x $vf31, $vf31, $vf28");
    VU0_OP("vmul.x $vf30, $vf31, $vf30");
    VU0_OP("vftoi0.x $vf30, $vf30");
    VU0_QMFC2_NI(r, 30);
    VU0_OP("vrinit R, $vf25w");
    rv = r;
    lim = *(s16 *)(p + 2);
    off = 6;
    if ((s16)rv < lim) {
        off = *(u16 *)(p + 4);
    }
    return p + off;
}

u8 *opp_anmm_rgba3(AnimCtx *o, int b, u8 *p, AnimWork *w)
{
    s16 off = *(s16 *)(p + 2);
    u8 target = p[4];
    s8 step = p[5];
    u8 *curp;
    int diff;

    ((s8 *)w)[off + 0x2C] = step;
    if (step == 0) {
        step = 1;
    }
    curp = (u8 *)w + (off + 0x1C);
    if (step < 0) {
        step = -step;
    }
    diff = target - *curp;
    if (diff < 0) {
        diff = -diff;
    }
    *((u8 *)o + 0x210) = diff / (u8)step;
    return p + 6;
}

OppCmdCopy *func_002AE930(AnimCtx *o, AnimRes *r, OppCmdCopy *p, AnimWork *w)
{
    *(float *)((u8 *)w + p->dst) = *(float *)(r->p20 + (w->h4C << 8) + p->src);
    return p + 1;
}

OppCmdCopy *func_002AE960(OppAnimCtx *o, s32 arg1, OppCmdCopy *p, u8 *w) {
    float *dst;
    float scale;
    u8 off = p->dst;

    MsGetChrScale(o->sub->chr_id, o->scale);
    scale = o->scale[1];
    if (scale < 0.0f) {
        scale = -scale;
    }
    dst = (float *)(w + off);
    *dst *= scale;
    return p + 1;
}

s16 *func_002AE9E0(void *o, void *r, s16 *p, u8 *w)
{
    register s16 *t0 __asm__("$8") = p;
    register u8 *a3 __asm__("$7") = w;
    register int cnt __asm__("$6");
    register int base __asm__("$9");
    register u8 *p4 __asm__("$3");

    __asm__("" : "+r"(t0));
    cnt = t0[2];
    __asm__("" : "+r"(t0) : "r"(cnt));
    base = t0[1];
    __asm__("" : "+r"(a3) : "r"(base));
    p4 = *(u8 **)(a3 + 4);
    if (cnt == -1) {
        register int n __asm__("$2") = *(u16 *)(p4 + 4);
        n -= base;
        cnt = (s16)n;
    }
    if (cnt != 0) {
        register u32 c1 __asm__("$3");
        register u32 c2 __asm__("$5");
        register s32 res __asm__("$10");
        VU0_QMTC2_NI(30, cnt);
        c1 = 0x3F800000;
        __asm__ volatile("" : "+r"(c1));
        c2 = 0x3FF19120;
        __asm__ volatile("" : "+r"(c2));
        VU0_OP("vrnext.xyzw $vf31, R");
        VU0_OP("vitof0.x $vf30, $vf30");
        VU0_QMTC2_NI(29, c1);
        VU0_QMTC2_NI(27, c2);
        VU0_OP("vsub.x $vf31, $vf31, $vf29");
        VU0_OP("vsubx.w $vf25, $vf31, $vf27x");
        VU0_OP("vmul.x $vf30, $vf31, $vf30");
        VU0_OP("vftoi0.x $vf30, $vf30");
        VU0_QMFC2_NI(res, 30);
        VU0_OP("vrinit R, $vf25w");
        cnt = res;
        __asm__("" : "+r"(cnt));
        cnt = (s16)cnt;
    }
    {
        register int one __asm__("$2") = 1;
        register int sum __asm__("$3");
        __asm__("" : "+r"(one));
        sum = base + cnt;
        a3[0xA] = one;
        __asm__("" : "+r"(sum) : "r"(one));
        {
            register s16 *ret __asm__("$2") = t0 + 3;
            __asm__("" : "+r"(a3) : "r"(ret));
            a3[0xB] = sum;
            return ret;
        }
    }
}

int _m2c_opp_anmm_fin_en_bone5_func_002B3D68(int n) __asm__("func_002B3D68");
float _m2c_opp_anmm_fin_en_bone5_func_002B3DF8(float range) __asm__("func_002B3DF8");
OppCmd16 *opp_anmm_fin_en_bone5(s32 arg0, AnimRes *r, OppCmd16 *p, AnimWork *w) {
    float parent_f;
    s16 *tbl;
    s16 count;
    s32 parent;
    s16 idx;
    OppSubRec *sub;

    tbl = (s16 *)((u8 *)p + p->arg);
    count = *tbl;
    sub = &((OppSubRec *)r->p20)[w->h4C];
    idx = _m2c_opp_anmm_fin_en_bone5_func_002B3D68(count);
    if (idx >= count) {
        idx = count - 1;
    }
    count = tbl[idx + 1];
    parent = (s16)Ch_ElemGetParent(owu_chr_hd[sub->chr_id], count);
    parent_f = (float)((parent <= -1) ? 0 : parent);
    w->f40 = (float)count;
    w->f44 = parent_f;
    func_002B2298();
    w->f48 = _m2c_opp_anmm_fin_en_bone5_func_002B3DF8(1.0f);
    w->b4E = 4;
    return p + 1;
}

OppCmd16 *opp_anmm_fin_en_bone3x(AnimCtx *o, int b, OppCmd16 *p, AnimWork *w)
{
    w->f40 = p->arg;
    w->b4E = 5;
    return p + 1;
}

float opus_cscale_get(int id, int flag);
float opus_cwidth_scale_get(int id, int v);

float opus_cscale_get(int id, int flag);
float opus_cwidth_scale_get(int id, int v);

s16 *opp_anmm_scale_cscale(OppAnimCtx *o, AnimRes *r, s16 *p, AnimWork *w)
{
    OppSubRec *sub = &((OppSubRec *)r->p20)[w->h4C];
    int mode = o->h21A & 0xE00;
    s16 *dst = (s16 *)((u8 *)w + D_00373720[(o->h21A & 0x7000) >> 12]);
    s16 v = *dst;
    float f = v;

    switch (mode) {
    case 0:
        f *= opus_cscale_get(sub->chr_id, o->b21E);
        break;
    case 0x400:
        f *= opus_cwidth_scale_get(sub->chr_id, o->b21E);
        break;
    case 0x800:
        MsGetChrScale(sub->chr_id, o->scale);
        f *= o->scale[1];
        if (f < 0.0f) {
            f = -f;
        }
        break;
    }
    v = f;
    if (v < p[1]) {
        v = p[1];
    }
    if (p[2] < v) {
        v = p[2];
    }
    *dst = v;
    return p + 3;
}

u8 *func_002AECB8(AnimCtx *o, R6Obj *r, u8 *p, AnimWork *w)
{
    int i = opus_get_weapon_index_by_chrid(((ScriptSub *)((u8 *)r->p20 + (w->h4C << 8)))->b18); /* DEBT(CAST): 0x100-byte sub records */
    int v;

    if (!(o->h21A & 0x1000)) {
        v = D_00703E20.b6C[i] + 1;
        if (v >= 0x7F) {
            v = 0x7F;
        }
    } else {
        v = D_00703E20.b6C[i] - 1;
        if (v <= 0) {
            v = 0;
        }
    }
    D_00703E20.b6C[i] = v;
    return p + 2;
}

float opus_cwidth_scale_get(int id, int v);

u8 *opp_anmm_gw_wscale(ScriptThread *o, AnimRes *r, u8 *p, AnimWork *w)
{
    u8 ofs = p[2];

    *(float *)((u8 *)w + ofs) *= opus_cwidth_scale_get(((ScriptSub *)(r->p20 + (w->h4C << 8)))->b18, o->b21E);
    return p + 4;
}

extern u8 _opp_gsenv2[] __asm__("D_006F2CE0");
void _opp_func_002B2A80(u8 *p, int n, int a, int b) __asm__("func_002B2A80");

/* DEBT(ORDER) */
#define OPP2_SEQ() __asm__ volatile("")
#define OPP2_KEEP(x) __asm__ volatile("" : "+r"(x))

void func_002AEDC0(AnimCtx *o, void *b)
{
    /* DEBT(REG): the packet is built with every temporary in the register the original code used */
    register u8 *t __asm__("$12");
    u8 *g = (u8 *)&_opp_gsenv2;
    u8 *p;
    u64 fl;
    register u64 v0 __asm__("$2");
    register u64 v1 __asm__("$3");
    register u64 a0 __asm__("$4");
    register u64 a1 __asm__("$5");
    register u64 a2 __asm__("$6");
    register s32 a3 __asm__("$7");
    register u64 t0 __asm__("$8");
    register u64 t1 __asm__("$9");
    register u32 t2 __asm__("$10");
    register s32 k13 __asm__("$2");
    register u32 w0 __asm__("$2");
    register u32 k42 __asm__("$4");
    register u32 t3 __asm__("$11");
    register float f0 __asm__("$f0");
    register float f1 __asm__("$f1");
    register float f2 __asm__("$f2");

    v0 = *(u64 *)(g + 0x20) & 0x1FF;
    OPP2_KEEP(v0);
    p = *(u8 **)((u8 *)b + 0x54);
    OPP2_SEQ();
    fl = v0 & 0xFFFF;
    t = (u8 *)o->p220;
    if (fl == 0) {
        fl = 0xD00;
    } else {
        fl = 0;
    }
    v0 = 0x5000000000000001ULL;
    OPP2_SEQ();
    v1 = 0xEEEEEEEEEEULL;
    OPP2_SEQ();
    *(u64 *)(p + 0x10) = v0;
    OPP2_SEQ();
    a0 = 5;
    OPP2_SEQ();
    a1 = 8;
    OPP2_SEQ();
    a2 = 0x3000D;
    OPP2_SEQ();
    t0 = 0x47;
    OPP2_SEQ();
    *(u64 *)(p + 0x18) = v1;
    OPP2_SEQ();
    *(u64 *)(p + 0x40) = a0;
    OPP2_SEQ();
    k13 = 0xD;
    OPP2_KEEP(k13);
    *(u64 *)(p + 0x48) = a1;
    OPP2_SEQ();
    a3 = *(s32 *)(t + 0x34);
    VU0_QMTC2_NI(31, a3);
    VU0_OP("vftoi0.xyzw $vf31, $vf31");
    VU0_QMFC2_NI(a3, 31);
    *(u64 *)(p + 0x20) = a2;
    OPP2_SEQ();
    a3 = a3 * k13;
    OPP2_SEQ();
    *(u64 *)(p + 0x28) = t0;
    OPP2_SEQ();
    t1 = 0x3B;
    OPP2_SEQ();
    f0 = 1.0f;
    OPP2_SEQ();
    v1 = 0x264120000ULL;
    OPP2_SEQ();
    v0 = t[0xCB];
    OPP2_SEQ();
    v1 = fl | v1;
    OPP2_SEQ();
    *(u64 *)(p + 0x38) = t1;
    OPP2_SEQ();
    k42 = 0x42;
    OPP2_KEEP(k42);
    *(u64 *)(p + 0x30) = v0;
    OPP2_SEQ();
    t3 = 0x8000;
    OPP2_SEQ();
    f1 = 0.8125f;
    OPP2_SEQ();
    {
        register s32 w __asm__("$6");
        register s32 x __asm__("$3");
        register s32 y __asm__("$2");
        register s32 xr __asm__("$4");
        register s32 yb __asm__("$5");
        register u32 c __asm__("$2");
        register u_long128 q __asm__("$2");
        register u_long128 e __asm__("$3");

        w = *(s32 *)(t + 0x30);
        VU0_QMTC2_NI(31, w);
        VU0_OP("vftoi0.xyzw $vf31, $vf31");
        VU0_QMFC2_NI(w, 31);
        w0 = t[0xC2];
        OPP2_SEQ();
        a1 = 6;
        OPP2_SEQ();
        f2 = 16.0f;
        OPP2_SEQ();
        w <<= 4;
        OPP2_SEQ();
        *(u32 *)(p + 0x60) = w0;
        OPP2_SEQ();
        t2 = 0xF;
        OPP2_SEQ();
        t0 = 0x602B400000008001ULL;
        OPP2_SEQ();
        t1 = 0xE42412;
        OPP2_SEQ();
        w0 = t[0xC3];
        OPP2_SEQ();
        *(float *)(p + 0xB4) = f1;
        OPP2_SEQ();
        *(float *)(p + 0xB8) = f0;
        OPP2_SEQ();
        *(float *)(p + 0x88) = f0;
        OPP2_SEQ();
        *(float *)(p + 0xB0) = f0;
        OPP2_SEQ();
        *(u32 *)(p + 0x80) = 0;
        OPP2_SEQ();
        *(u32 *)(p + 0x84) = 0;
        OPP2_SEQ();
        *(u32 *)(p + 0x64) = w0;
        OPP2_SEQ();
        f0 = *(float *)(t + 0x90);
        OPP2_SEQ();
        f1 = *(float *)(t + 0x94);
        OPP2_SEQ();
        f0 = f0 * f2;
        OPP2_SEQ();
        *(u64 *)(p + 0x50) = v1;
        OPP2_SEQ();
        f1 = f1 * f2;
        OPP2_SEQ();
        *(u32 *)(p + 0x68) = k42;
        OPP2_SEQ();
        *(u64 *)(p + 0x58) = a1;
        OPP2_SEQ();
        x = (s32)f0;
        OPP2_SEQ();
        *(u64 *)(p + 0x70) = t0;
        OPP2_SEQ();
        y = (s32)f1;
        OPP2_SEQ();
        *(u64 *)(p + 0x78) = t1;
        OPP2_SEQ();
        *(u32 *)(p + 0xC8) = t2;
        OPP2_SEQ();
        x += t3;
        OPP2_SEQ();
        *(u32 *)(p + 0xA8) = t2;
        OPP2_SEQ();
        y += t3;
        OPP2_SEQ();
        xr = x + w;
        OPP2_SEQ();
        yb = y + a3;
        OPP2_SEQ();
        x -= w;
        OPP2_SEQ();
        y -= a3;
        OPP2_SEQ();
        *(s32 *)(p + 0xA0) = x;
        OPP2_SEQ();
        *(s32 *)(p + 0xA4) = y;
        OPP2_SEQ();
        *(s32 *)(p + 0xC0) = xr;
        OPP2_SEQ();
        *(s32 *)(p + 0xC4) = yb;
        OPP2_SEQ();
        *(u32 *)(p + 0xAC) = 0;
        OPP2_SEQ();
        *(u32 *)(p + 0xCC) = 0;
        OPP2_SEQ();
        c = *(u32 *)(t + 0xC8);
        MMI_OP2Z("pextlb", q, c);
        MMI_OP2Z("pextlh", q, q);
        *(u_long128 *)(p + 0x90) = q;
        OPP2_SEQ();
        e = *(u_long128 *)(g + 0x60);
        OPP2_SEQ();
        {
            register u8 *pa __asm__("$4") = p;
            register int n __asm__("$5");
            register int z __asm__("$6");
            OPP2_KEEP(pa);
            n = 0xE;
            OPP2_KEEP(n);
            z = 0;
            OPP2_KEEP(z);
            *(u_long128 *)(p + 0xD0) = e;
            _opp_func_002B2A80(pa, n, z, 0);
        }
    }
    p += 0xE0;
    *(u8 **)((u8 *)b + 0x54) = p;
}


extern void *_opp_D_003F395C __asm__("D_003F395C");
u8 *_opp_func_002B3888(int n) __asm__("func_002B3888");
int _opp_func_002DA610(int a, int b) __asm__("func_002DA610");
void _opp_func_002DBA28(void *a, int b) __asm__("func_002DBA28");
void _opp_func_002B39C0(int n) __asm__("func_002B39C0");

/* DEBT(ORDER): empty asm statement, a scheduling barrier that keeps the statement order of the original code */
#define OPP_SEQ() __asm__ volatile("")
/* DEBT(ORDER): same, and keeps the value x in its register (no constant propagation) */
#define OPP_KEEP(x) __asm__ volatile("" : "+r"(x))

void func_002AEFB8(W10Actor *a)
{
    /* DEBT(REG): the packet is built with every temporary in the register the original code used */
    u8 *t = (u8 *)a;
    register u8 *r __asm__("$2") = _opp_func_002B3888(0xE0);
    register u8 *gh __asm__("$3");
    register u8 *g __asm__("$12");
    u8 *p;
    u64 fl;
    register u64 v0 __asm__("$2");
    register u64 v1 __asm__("$3");
    register u64 a0 __asm__("$4");
    register u64 a1 __asm__("$5");
    register u64 a2 __asm__("$6");
    register s32 a3 __asm__("$7");
    register u64 t0 __asm__("$8");
    register u64 t1 __asm__("$9");
    register u32 t2 __asm__("$10");
    register s32 k13 __asm__("$2");
    register u32 w0 __asm__("$2");
    register u32 k42 __asm__("$4");
    register u32 t3 __asm__("$11");
    register float f0 __asm__("$f0");
    register float f1 __asm__("$f1");
    register float f2 __asm__("$f2");

    MIPS_LUI_HI(gh, D_006F2CE0);
    p = r;
    MIPS_ADDIU_LO(g, gh, D_006F2CE0);
    v0 = *(u64 *)(g + 0x20) & 0x1FF;
    OPP_KEEP(v0);
    fl = v0 & 0xFFFF;
    if (fl != 0) {
        fl = 0;
    } else {
        fl = 0xD00;
    }
    v0 = 0x5000000000000001ULL;
    OPP_SEQ();
    v1 = 0xEEEEEEEEEEULL;
    OPP_SEQ();
    *(u64 *)(p + 0x10) = v0;
    OPP_SEQ();
    a0 = 5;
    OPP_SEQ();
    a1 = 8;
    OPP_SEQ();
    a2 = 0x3000D;
    OPP_SEQ();
    t0 = 0x47;
    OPP_SEQ();
    *(u64 *)(p + 0x18) = v1;
    OPP_SEQ();
    *(u64 *)(p + 0x40) = a0;
    OPP_SEQ();
    k13 = 0xD;
    OPP_KEEP(k13);
    *(u64 *)(p + 0x48) = a1;
    OPP_SEQ();
    a3 = *(s32 *)(t + 0x34);
    VU0_QMTC2_NI(31, a3);
    VU0_OP("vftoi0.xyzw $vf31, $vf31");
    VU0_QMFC2_NI(a3, 31);
    *(u64 *)(p + 0x20) = a2;
    OPP_SEQ();
    a3 = a3 * k13;
    OPP_SEQ();
    *(u64 *)(p + 0x28) = t0;
    OPP_SEQ();
    t1 = 0x3B;
    OPP_SEQ();
    f0 = 1.0f;
    OPP_SEQ();
    v1 = 0x264120000ULL;
    OPP_SEQ();
    v0 = t[0xCB];
    OPP_SEQ();
    v1 = fl | v1;
    OPP_SEQ();
    *(u64 *)(p + 0x38) = t1;
    OPP_SEQ();
    k42 = 0x42;
    OPP_KEEP(k42);
    *(u64 *)(p + 0x30) = v0;
    OPP_SEQ();
    t3 = 0x8000;
    OPP_SEQ();
    f1 = 0.8125f;
    OPP_SEQ();
    a1 = 6;
    OPP_SEQ();
    w0 = t[0xC2];
    OPP_SEQ();
    {
        register s32 w __asm__("$6");
        register s32 x __asm__("$3");
        register s32 y __asm__("$2");
        register s32 xr __asm__("$4");
        register s32 yb __asm__("$5");
        register u32 c __asm__("$2");
        register u_long128 q __asm__("$2");
        register u_long128 e __asm__("$3");

        w = *(s32 *)(t + 0x30);
        VU0_QMTC2_NI(31, w);
        VU0_OP("vftoi0.xyzw $vf31, $vf31");
        VU0_QMFC2_NI(w, 31);
        f2 = 16.0f;
        OPP_SEQ();
        w <<= 4;
        OPP_SEQ();
        *(u32 *)(p + 0x60) = w0;
        OPP_SEQ();
        t2 = 0xF;
        OPP_SEQ();
        t0 = 0x602B400000008001ULL;
        OPP_SEQ();
        t1 = 0xE42412;
        OPP_SEQ();
        w0 = t[0xC3];
        OPP_SEQ();
        *(float *)(p + 0xB4) = f1;
        OPP_SEQ();
        *(float *)(p + 0xB8) = f0;
        OPP_SEQ();
        *(float *)(p + 0x88) = f0;
        OPP_SEQ();
        *(float *)(p + 0xB0) = f0;
        OPP_SEQ();
        *(u32 *)(p + 0x80) = 0;
        OPP_SEQ();
        *(u32 *)(p + 0x84) = 0;
        OPP_SEQ();
        *(u32 *)(p + 0x64) = w0;
        OPP_SEQ();
        f0 = *(float *)(t + 0x90);
        OPP_SEQ();
        f1 = *(float *)(t + 0x94);
        OPP_SEQ();
        f0 = f0 * f2;
        OPP_SEQ();
        *(u64 *)(p + 0x50) = v1;
        OPP_SEQ();
        f1 = f1 * f2;
        OPP_SEQ();
        *(u32 *)(p + 0x68) = k42;
        OPP_SEQ();
        *(u64 *)(p + 0x58) = a1;
        OPP_SEQ();
        x = (s32)f0;
        OPP_SEQ();
        *(u64 *)(p + 0x70) = t0;
        OPP_SEQ();
        y = (s32)f1;
        OPP_SEQ();
        *(u64 *)(p + 0x78) = t1;
        OPP_SEQ();
        *(u32 *)(p + 0xC8) = t2;
        OPP_SEQ();
        x += t3;
        OPP_SEQ();
        *(u32 *)(p + 0xA8) = t2;
        OPP_SEQ();
        y += t3;
        OPP_SEQ();
        xr = x + w;
        OPP_SEQ();
        yb = y + a3;
        OPP_SEQ();
        x -= w;
        OPP_SEQ();
        y -= a3;
        OPP_SEQ();
        *(s32 *)(p + 0xA0) = x;
        OPP_SEQ();
        *(s32 *)(p + 0xA4) = y;
        OPP_SEQ();
        *(s32 *)(p + 0xC0) = xr;
        OPP_SEQ();
        *(s32 *)(p + 0xC4) = yb;
        OPP_SEQ();
        *(u32 *)(p + 0xAC) = 0;
        OPP_SEQ();
        *(u32 *)(p + 0xCC) = 0;
        OPP_SEQ();
        c = *(u32 *)(t + 0xC8);
        MMI_OP2Z("pextlb", q, c);
        MMI_OP2Z("pextlh", q, q);
        *(u_long128 *)(p + 0x90) = q;
        OPP_SEQ();
        e = *(u_long128 *)(g + 0x60);
        OPP_SEQ();
        *(u64 *)p = 0x7000000D;
        OPP_SEQ();
        {
            register int z __asm__("$4") = 0;
            OPP_KEEP(z);
            *(u_long128 *)(p + 0xD0) = e;
            _opp_func_002DA610(z, 0);
        }
    }
    _opp_func_002DBA28(_opp_D_003F395C, (u32)p | 0x80000000);
    _opp_func_002DA610(0, 0);
    _opp_func_002B39C0(0xE0);
}

