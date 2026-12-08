/* tu_324 0x2af1d0-0x2b0fc0: low; ~opp (config/tu_map.tsv) */
/* DEBT(NAME): module and names guessed: animation data readers (see w10.h). */
#define func_002B06B0 _hdr_func_002B06B0
#include "common.h"
#include "ffx/q7.h"
#include "ffx/w10.h"
#include "ffx/r6.h"
#include "ffx/v6.h"
#include "ffx/g4.h"
#undef func_002B06B0

void func_002AF1D0(AnimCtx *o, int b)
{
    AnimTgt *t = o->p220;
    s16 k = *t->pA8;

    switch (k) {
    case 1:
        opp_dbg_draw_spl(o, b);
        break;
    case 2:
        func_002AF368(o, b);
        break;
    case 3:
        func_002AF648(o, b);
        break;
    case 4:
        func_002AF828(o, b);
        break;
    case 5:
        opp_dbg_draw_line_circle(o, b);
        break;
    }
}

extern HwRegs2008250 D_2008250;
extern char D_00575AA8[];
void func_002B41B0(char *);
AnimTgt *opus_no_get(int, AnimTgt *, s16);
void op_spline_draw_path3(int, int, s16, AnimCtx *, int);

void opp_dbg_draw_spl(AnimCtx *o, int b)
{
    AnimTgt *t = o->p220;
    s16 idx = t->pA8[1];
    AnimTgt *tgt;
    s8 *spl;
    void *loc;

    if (idx == 0) {
        tgt = t;
    } else {
        tgt = opus_no_get(b, t, idx);
    }
    spl = *(s8 **)((u8 *)tgt + 0xBC);
    if (spl == 0) {
        if (D_2008250.b2 != 0) {
            func_002B41B0(D_00575AA8);
        }
        return;
    }
    loc = (void *)opus_local_get((void *)o, (void *)t);
    if (spl[7] != 0) {
        op_unit_m_scale(o, 0.0625f);
        func_002DCE38(o, loc, o);
        func_002DCE38(o, (u8 *)o + 0x2C0, o);
    } else {
        func_002DCE38(o, (u8 *)o + 0x2C0, loc);
    }
    op_spline_draw_path3(*(int *)(spl + 8), *(int *)(spl + 0xC), *(s16 *)spl, o, *(int *)(b + 0x28));
}

extern u_long128 D_006F2CE0[];
extern void func_002B2A80(void *, s32, s32, s32);

void func_002AF368(AnimCtx *o, int b)
{
    u8 *bptr = (u8 *)b;
    u8 *pkt = *(u8 **)(bptr + 0x54);
    u8 *t = (u8 *)o->p220;
    u8 *p = *(u8 **)(t + 0xA8);
    u16 *src = (u16 *)(p + *(s16 *)(p + 2));

    *(u64 *)(pkt + 0x10) = 0x800B400000008001ULL;
    *(u64 *)(pkt + 0x18) = 0x00000000E42412EEULL;
    *(u16 *)(pkt + 0x20) = src[0];
    *(u16 *)(pkt + 0x22) = src[1];
    *(u16 *)(pkt + 0x24) = src[2];
    *(u16 *)(pkt + 0x26) = src[3];
    *(u64 *)(pkt + 0x28) = 6ULL;
    *(u64 *)(pkt + 0x30) = 1ULL;
    *(u64 *)(pkt + 0x38) = 0x14ULL;
    *(u_long128 *)(pkt + 0x40) = (u_long128)0x000000003F8000000000000000000000;
    *(u_long128 *)(pkt + 0x50) = (u_long128)0x00000080000000800000008000000080;
    *(u_long128 *)(pkt + 0x60) = (u_long128)0x00000000FFFFFFFE0000780000007200;
    *(u_long128 *)(pkt + 0x70) = (u_long128)0x000000003F8000003F8000003F800000;
    *(u_long128 *)(pkt + 0x80) = (u_long128)0x00000000FFFFFFFE0000880000008000;
    {
        register u_long128 *gs __asm__("$6") = D_006F2CE0;
        *(u_long128 *)(pkt + 0x90) = gs[7];
    }
    func_002B2A80(pkt, 0xA, 0, 0);
    *(u8 **)(bptr + 0x54) = pkt + 0xA0;
}

#include "vu0.h"

extern void *D_003F395C;

void func_002AF4B8(u16 *src)
{
    u_long128 q[16];
    u8 *pkt = (u8 *)q;

    *(u64 *)(pkt + 0x10) = 0x900B400000008001ULL;
    *(u64 *)(pkt + 0x18) = 0x0000000E42412EEEULL;
    *(u16 *)(pkt + 0x20) = src[0];
    *(u16 *)(pkt + 0x22) = src[1];
    *(u16 *)(pkt + 0x24) = src[2];
    *(u16 *)(pkt + 0x26) = src[3];
    *(u64 *)(pkt + 0x28) = 6ULL;
    *(u64 *)(pkt + 0x30) = 1ULL;
    *(u64 *)(pkt + 0x38) = 0x14ULL;
    *(u32 *)(pkt + 0x40) = 0xC8;
    *(u32 *)(pkt + 0x44) = 0x80;
    *(u64 *)(pkt + 0x48) = 0x42ULL;
    *(u_long128 *)(pkt + 0x50) = (u_long128)0x000000003F8000000000000000000000;
    *(u_long128 *)(pkt + 0x60) = (u_long128)0x00000080000000800000008000000080;
    *(u_long128 *)(pkt + 0x70) = (u_long128)0x00000000FFFFFFFE0000780000007200;
    *(u_long128 *)(pkt + 0x80) = (u_long128)0x000000003F8000003F8000003F800000;
    *(u_long128 *)(pkt + 0x90) = (u_long128)0x00000000FFFFFFFE0000880000008000;
    *(u_long128 *)(pkt + 0xA0) = D_006F2CE0[7];
    MMI_SQ_ZERO(0x0, pkt);
    *(u32 *)(pkt + 0x0) = 0x7000000A;
    func_002F8660(0);
    func_002DA610(0, 0);
    func_002DBA28(D_003F395C, (int)pkt);
    func_002DA610(0, 0);
}

#include "vu0.h"

typedef union U64Alias0 {
    u64 q;
    u8 b[8];
} U64Alias0;

void func_002B5978(void *, void *, float);
void opus_chara_root_m_get(void *, void *);
void opus_get_bone_matrix(void *, void *, int);
void func_002B5880(void *, void *, void *);
void func_002B58B0(void *, void *, void *);
void func_002B2AD8(void *, s32, s32, s32);
void _opp_func_002B56D8(void *, void *, void *) __asm__("func_002B56D8");
void *_opp_opus_local_get(void *, void *) __asm__("opus_local_get");

void func_002AF648(AnimCtx *o, int b)
{
    volatile int b_slot;
    register u8 *arg0 __asm__("$16") = (u8 *)o;
    u8 *t = (u8 *)o->p220;
    register u8 *s0 __asm__("$18");
    register void *chr __asm__("$17");
    int bone;
    float sc;
    register u8 *pC0 __asm__("$23") = arg0 + 0xC0;
    register u8 *p40 __asm__("$21") = arg0 + 0x40;
    register u8 *p90 __asm__("$22") = arg0 + 0x90;
    register u_long128 *p80 __asm__("$30") = (u_long128 *)(arg0 + 0x80);
    register u_long128 *p30 __asm__("$3");
    void *loc;
    u_long128 c;

    __asm__("" : "+r"(pC0), "+r"(p40), "+r"(p90), "+r"(p80));
    __asm__("" : "+r"(b) : "r"(t));
    b_slot = b;
    {
        register u32 idx __asm__("$2") = *(u8 *)(t + 0x18);
        float f40;
        __asm__("" : "+r"(idx));
        f40 = *(float *)(t + 0x40);
        __asm__("" : "+f"(f40) : "r"(idx));
        idx <<= 2;
        __asm__("" : "+r"(idx) : "f"(f40));
        __asm__("" : "+r"(b) : "r"(idx));
        s0 = *(u8 **)((u8 *)b + 0x54);
        __asm__("" : "+r"(s0) : "r"(idx));
        {
            register u8 *ptr __asm__("$2") = (u8 *)owu_chr_hd + idx;
            __asm__("" : "+r"(ptr) : "r"(s0));
            chr = *(void **)ptr;
        }
        __asm__("" : "+f"(f40) : "r"(chr));
        bone = (int)f40;
    }
    sc = 10.0f / func_00110AF0((Chr *)chr);
    func_002B5978(pC0, t + 0x30, sc);
    opus_chara_root_m_get(arg0, chr);
    opus_get_bone_matrix(p40, chr, bone);
    _opp_func_002B56D8(arg0, arg0, p40);
    p30 = (u_long128 *)(arg0 + 0x30);
    __asm__("" : "+r"(p30));
    *p80 = *p30;
    __asm__ volatile("" : : : "memory");
    func_002B5880(p90, arg0, pC0);
    loc = _opp_opus_local_get(arg0, t);
    _opp_func_002B56D8(arg0, arg0 + 0x2C0, loc);
    *(u64 *)(s0 + 0x10) = 0x5024C00000008001ULL;
    *(u64 *)(s0 + 0x18) = 0x4141EULL;
    *(s8 *)(s0 + 0x20) = -0x78;
    ((U64Alias0 *)(s0 + 0x28))->q = 0x42ULL;
    s0[0x34] = 0;
    {
        u32 w = 0xF0F0F0F0;
        MMI_OP2Z("pextlb", c, w);
        MMI_OP2Z("pextlh", c, c);
    }
    *(u_long128 *)(s0 + 0x30) = c;
    {
        register void *a2 __asm__("$6") = p80;
        register void *a0 __asm__("$4");
        __asm__ volatile("" : "+r"(a2) : : "memory");
        a0 = s0 + 0x40;
        __asm__ volatile("" : "+r"(a0) : "r"(a2));
        func_002B58B0(a0, arg0, a2);
    }
    {
        u32 w = 0xF00000F0;
        MMI_OP2Z("pextlb", c, w);
        MMI_OP2Z("pextlh", c, c);
    }
    *(u_long128 *)(s0 + 0x50) = c;
    func_002B58B0(s0 + 0x60, arg0, p90);
    s0 += 0x70;
    {
        register u8 *bp __asm__("$2") = (u8 *)b_slot;
        register u8 *bp3 __asm__("$3");
        func_002B2AD8(*(void **)(bp + 0x54), (s32)(s0 - *(u8 **)(bp + 0x54)) / 16, 0, 0);
        bp3 = (u8 *)b_slot;
        *(u8 **)(bp3 + 0x54) = s0;
    }
}

void func_002AF828(AnimCtx *o, int b)
{
    u8 *arg0 = (u8 *)o;
    u8 *t = (u8 *)o->p220;
    u8 *s0 = *(u8 **)((u8 *)b + 0x54);
    s16 *pA8 = *(s16 **)(t + 0xA8);
    s16 idx1 = pA8[1];
    s16 idx2 = pA8[2];
    u8 *t1 = (u8 *)opus_no_get(b, (AnimTgt *)t, idx1);
    u8 *t2 = (u8 *)opus_no_get(b, (AnimTgt *)t, idx2);
    void *loc = _opp_opus_local_get(arg0, t);
    u_long128 c;

    _opp_func_002B56D8(arg0, arg0 + 0x2C0, loc);
    *(u64 *)(s0 + 0x10) = 0x5024C00000008001ULL;
    *(u64 *)(s0 + 0x18) = 0x4141EULL;
    *(s8 *)(s0 + 0x20) = -0x78;
    ((U64Alias0 *)(s0 + 0x28))->q = 0x42ULL;
    s0[0x34] = 0;
    {
        u32 w = 0xF0F0F0F0;
        MMI_OP2Z("pextlb", c, w);
        MMI_OP2Z("pextlh", c, c);
    }
    *(u_long128 *)(s0 + 0x30) = c;
    func_002B58B0(s0 + 0x40, arg0, t1 + 0x90);
    {
        u32 w = 0xF00000F0;
        MMI_OP2Z("pextlb", c, w);
        MMI_OP2Z("pextlh", c, c);
    }
    *(u_long128 *)(s0 + 0x50) = c;
    func_002B58B0(s0 + 0x60, arg0, t2 + 0x90);
    s0 += 0x70;
    func_002B2AD8(*(void **)((u8 *)b + 0x54), (s32)(s0 - *(u8 **)((u8 *)b + 0x54)) / 16, 0, 0);
    *(u8 **)((u8 *)b + 0x54) = s0;
}

extern u32 D_00551BD0;
void func_002B64B0(void *, void *, void *, float);
s32 op_point_get_line_circle(void *, void *, float, float, float, float, float, float, float);

void opp_dbg_draw_line_circle(AnimCtx *o, int b)
{
#define arg0 ((u8 *)o)
    /* DEBT(REG): register layout of the original pinned */
    register u8 *t __asm__("$16") = (u8 *)o->p220;
    s16 *pA8 = *(s16 **)(t + 0xA8);
    s16 idx2 = pA8[2];
    s16 idx3 = pA8[3];
    u8 *tg[3];
    u8 *t390;
    register u8 *t3 __asm__("$20");
    void *loc;
    register u8 *s0 __asm__("$16");
    u_long128 c;
    float ang;
    register u8 *p100 __asm__("$21");
    register u8 *pt __asm__("$18");
    register int i __asm__("$17");
    register int n __asm__("$20");
    register int col __asm__("$23");

    tg[0] = (u8 *)opus_no_get(b, (AnimTgt *)t, pA8[1]);
    __asm__ volatile(""); /* DEBT(ORDER) */
    {
        /* DEBT(REG): second argument register loaded first */
        register u8 *a1 __asm__("$5") = t;
        register int a2 __asm__("$6");
        __asm__ volatile("" : "+r"(a1));
        a2 = idx2;
        tg[1] = (u8 *)opus_no_get(b, (AnimTgt *)a1, a2);
    }
    __asm__ volatile(""); /* DEBT(ORDER) */
    {
        register u8 *a1 __asm__("$5") = t;
        register int a2 __asm__("$6");
        register u8 *r __asm__("$2");
        __asm__ volatile("" : "+r"(a1));
        a2 = idx3;
        r = (u8 *)opus_no_get(b, (AnimTgt *)a1, a2);
        a1 = t;
        t3 = r;
        loc = _opp_opus_local_get(arg0, a1);
    }
    _opp_func_002B56D8(arg0, arg0 + 0x2C0, loc);
    s0 = *(u8 **)((u8 *)b + 0x54);
    *(u64 *)(s0 + 0x10) = 0x5024C00000008001ULL;
    *(u64 *)(s0 + 0x18) = 0x4141EULL;
    *(s8 *)(s0 + 0x20) = -0x78;
    ((U64Alias0 *)(s0 + 0x28))->q = 0x42ULL;
    s0[0x34] = 0;
    {
        u32 w = 0xF0F0F0F0;
        MMI_OP2Z("pextlb", c, w);
        MMI_OP2Z("pextlh", c, c);
    }
    *(u_long128 *)(s0 + 0x30) = c;
    __asm__ volatile(""); /* DEBT(ORDER) */
    {
        register u8 *g __asm__("$2") = tg[0]; /* DEBT(REG) */
        func_002B58B0(s0 + 0x40, arg0, g + 0x90);
    }
    {
        u32 w = 0xF00000F0;
        MMI_OP2Z("pextlb", c, w);
        MMI_OP2Z("pextlh", c, c);
    }
    *(u_long128 *)(s0 + 0x50) = c;
    __asm__ volatile(""); /* DEBT(ORDER) */
    {
        register u8 *g __asm__("$2") = tg[1]; /* DEBT(REG) */
        func_002B58B0(s0 + 0x60, arg0, g + 0x90);
    }
    s0 += 0x70;
    func_002B2AD8(*(void **)((u8 *)b + 0x54), (s32)(s0 - *(u8 **)((u8 *)b + 0x54)) / 16, 0, 0);
    {
        /* DEBT(FAKE)/DEBT(ORDER): the high half of &D_00551BD0 is loaded before the store and reused by both reads */
        register u32 *hi __asm__("$4");
        register u32 dv __asm__("$2");
        register float four __asm__("$f0");
        float tf;
        MIPS_LUI_HI(hi, D_00551BD0);
        __asm__ volatile("" : "+r"(hi));
        *(u8 **)((u8 *)b + 0x54) = s0;
        __asm__ volatile("");
        MIPS_ASM_LW(dv, %%lo(D_00551BD0), hi);
        tf = (float)dv;
        MIPS_ASM_LW(dv, %%lo(D_00551BD0), hi);
        four = 4.0f;
        __asm__ volatile("" : "+f"(four));
        dv &= 0x1F;
        __asm__ volatile("" : "+r"(dv));
        ang = tf * four;
        __asm__ volatile("" : "+f"(ang));
        {
            /* DEBT(FAKE): the original computes this blink condition and then uses the same colour either way */
            register int blink __asm__("$2") = (s32)dv < 0x10;
            __asm__("" : : "r"(blink));
        }
    }
    s0 = *(u8 **)((u8 *)b + 0x54);
    {
        /* DEBT(REG)/DEBT(ORDER): loop set-up in the original's registers and order */
        register u8 *a __asm__("$4") = arg0 + 0x110;
        register u64 k __asm__("$2");
        register u64 k2 __asm__("$3");
        register float sc __asm__("$f22");
        register float step __asm__("$f21");
        tg[2] = a;
        __asm__ volatile("");
        k = 0x4003400000008040ULL;
        __asm__ volatile("" : "+r"(k));
        *(u64 *)(s0 + 0x10) = k;
        __asm__ volatile("");
        k2 = 0x441EULL;
        __asm__ volatile("" : "+r"(k2));
        sc = 0.0625f;
        __asm__ volatile("" : "+f"(sc));
        t390 = t3 + 0x90;
        __asm__ volatile("" : "+r"(t390));
        pt = *(u8 *volatile *)&tg[2];
        __asm__ volatile("" : "+r"(pt));
        p100 = arg0 + 0x100;
        __asm__ volatile("" : "+r"(p100));
        *(u64 *)(s0 + 0x18) = k2;
        __asm__ volatile("");
        col = 0x40;
        __asm__ volatile("" : "+r"(col));
        step = 64.0f;
        __asm__ volatile("" : "+f"(step));
        s0 += 0x20;
        __asm__ volatile("" : "+r"(s0));
        i = 0x3F;
        do {
            MMI_SQ_ZERO(0x100, arg0);
            *(float *)(arg0 + 0x100) = *(float *)(t3 + 0x90);
            *(u32 *)(arg0 + 0x104) = 0;
            *(float *)(arg0 + 0x108) = *(float *)(t3 + 0x98) + *(float *)(t3 + 0x3C) * sc;
            func_002B37A0();
            {
                register u8 *x0 __asm__("$4") = pt;
                register u8 *x1 __asm__("$5") = t390;
                register u8 *x2 __asm__("$6") = p100;
                func_002B64B0(x0, x1, x2, ang);
            }
            __asm__ volatile("");
            i--;
            func_002B37A8();
            {
                register s32 kk __asm__("$2");
                register u64 kq __asm__("$2");
                register u8 *x0 __asm__("$4");
                register u8 *x1 __asm__("$5");
                register u8 *x2 __asm__("$6");
                kk = -0x78;
                __asm__ volatile("" : "+r"(kk));
                s0[0x34] = 0;
                __asm__ volatile("");
                *(s8 *)(s0 + 0x0) = kk;
                __asm__ volatile("");
                x0 = s0 + 0x20;
                __asm__ volatile("" : "+r"(x0));
                kq = 0x42;
                __asm__ volatile("" : "+r"(kq));
                s0[0x14] = col;
                __asm__ volatile("");
                *(u64 *)(s0 + 0x8) = kq;
                __asm__ volatile("");
                x1 = arg0;
                __asm__ volatile("" : "+r"(x1));
                kk = -0x80;
                __asm__ volatile("" : "+r"(kk));
                s0[0x18] = col;
                __asm__ volatile("");
                *(s8 *)(s0 + 0x10) = kk;
                __asm__ volatile("");
                x2 = pt;
                __asm__ volatile("" : "+r"(x2));
                s0[0x1C] = col;
                func_002B58B0(x0, x1, x2);
            }
            *(u_long128 *)(s0 + 0x30) = *(u_long128 *)(s0 + 0x20);
            __asm__ volatile("");
            {
                register s32 x __asm__("$3");
                register s32 y __asm__("$2");
                register s32 xm __asm__("$4");
                register s32 ym __asm__("$5");
                x = *(s32 *)(s0 + 0x20);
                __asm__ volatile("" : "+r"(x));
                ang += step;
                __asm__ volatile("" : "+f"(ang));
                y = *(s32 *)(s0 + 0x24);
                __asm__ volatile("" : "+r"(y));
                xm = x - 0x10;
                __asm__ volatile("" : "+r"(xm));
                ym = y - 0x10;
                __asm__ volatile("" : "+r"(ym));
                x += 0x10;
                __asm__ volatile("" : "+r"(x));
                y += 0x10;
                __asm__ volatile("" : "+r"(y));
                *(s32 *)(s0 + 0x30) = x;
                *(s32 *)(s0 + 0x20) = xm;
                *(s32 *)(s0 + 0x34) = y;
                *(s32 *)(s0 + 0x24) = ym;
            }
            s0 += 0x40;
        } while (i >= 0);
    }
    func_002B2AD8(*(void **)((u8 *)b + 0x54), (s32)(s0 - *(u8 **)((u8 *)b + 0x54)) / 16, 0, 0);
    pt = p100;
    __asm__ volatile("" : "+r"(pt) : "r"(t390)); /* DEBT(REG): also keeps t390 allocated behind `b` ($22) */
    {
        /* DEBT(REG)/DEBT(ORDER): argument preparation order of the original */
        register u8 *a1 __asm__("$5") = *(u8 *volatile *)&tg[2];
        register u8 *a0 __asm__("$4");
        register u8 *g __asm__("$2");
        register float f0v __asm__("$f0");
        register float f12v __asm__("$f12");
        register float f13v __asm__("$f13");
        register float f14v __asm__("$f14");
        register float f15v __asm__("$f15");
        register float f16v __asm__("$f16");
        register float f17v __asm__("$f17");
        register float f18v __asm__("$f18");
        __asm__ volatile("" : "+r"(a1));
        a0 = p100;
        __asm__ volatile("" : "+r"(a0));
        *(u8 **)((u8 *)b + 0x54) = s0;
        f0v = *(float *)(t3 + 0x3C);
        __asm__ volatile("" : "+f"(f0v));
        g = tg[0];
        __asm__ volatile("" : "+r"(g));
        f14v = 0.0625f;
        __asm__ volatile("" : "+f"(f14v));
        f16v = *(float *)(g + 0x98);
        __asm__ volatile("" : "+f"(f16v));
        g = tg[1];
        __asm__ volatile("" : "+r"(g));
        f14v = f0v * f14v;
        __asm__ volatile("" : "+f"(f14v));
        f13v = *(float *)(t3 + 0x98);
        __asm__ volatile("" : "+f"(f13v));
        f18v = *(float *)(g + 0x98);
        __asm__ volatile("" : "+f"(f18v));
        g = tg[0];
        __asm__ volatile("" : "+r"(g));
        f12v = *(float *)(t3 + 0x90);
        __asm__ volatile("" : "+f"(f12v));
        f15v = *(float *)(g + 0x90);
        __asm__ volatile("" : "+f"(f15v));
        g = tg[1];
        __asm__ volatile("" : "+r"(g));
        f17v = *(float *)(g + 0x90);
        n = op_point_get_line_circle(a0, a1, f12v, f13v, f14v, f15v, f16v, f17v, f18v);
    }
    s0 = *(u8 **)((u8 *)b + 0x54);
    *(u64 *)(s0 + 0x10) = (u64)(n | 0x8000) | 0x4003400000000000ULL;
    *(u64 *)(s0 + 0x18) = 0x441EULL;
    s0 += 0x20;
    if (n > 0) {
        /* DEBT(REG)/DEBT(ORDER): second loop in the original's registers and order */
        u64 k42;
        register s32 m80 __asm__("$23");
        register s32 m10 __asm__("$21");
        __asm__ volatile("" : : "r"(t390)); /* DEBT(REG): keeps t390 allocated behind `b` ($22) */
        k42 = 0x42ULL;
        __asm__ volatile("" : "+r"(k42));
        m80 = -0x80;
        __asm__ volatile("" : "+r"(m80));
        m10 = -0x10;
        __asm__ volatile("" : "+r"(m10));
        i = n;
        do {
            {
                register s32 m78 __asm__("$4") = -0x78;
                __asm__ volatile("" : "+r"(m78));
                s0[0x34] = 0;
                __asm__ volatile("");
                *(s8 *)(s0 + 0x0) = m78;
                __asm__ volatile("");
            }
            {
                register u8 *x1 __asm__("$5") = arg0;
                register u8 *x0 __asm__("$4");
                register u8 *x2 __asm__("$6");
                __asm__ volatile("" : "+r"(x1));
                *(u64 *)(s0 + 0x8) = k42;
                x0 = s0 + 0x20;
                __asm__ volatile("" : "+r"(x0));
                *(s8 *)(s0 + 0x10) = m80;
                x2 = pt;
                __asm__ volatile("" : "+r"(x2));
                *(s8 *)(s0 + 0x14) = m80;
                *(s8 *)(s0 + 0x18) = m10;
                *(s8 *)(s0 + 0x1C) = m10;
                func_002B58B0(x0, x1, x2);
            }
            *(u_long128 *)(s0 + 0x30) = *(u_long128 *)(s0 + 0x20);
            __asm__ volatile("");
            {
                register s32 x __asm__("$3");
                register s32 y __asm__("$2");
                register s32 xm __asm__("$4");
                register s32 ym __asm__("$5");
                x = *(s32 *)(s0 + 0x20);
                __asm__ volatile("" : "+r"(x));
                pt += 0x10;
                __asm__ volatile("" : "+r"(pt));
                y = *(s32 *)(s0 + 0x24);
                __asm__ volatile("" : "+r"(y));
                i--;
                __asm__ volatile("" : "+r"(i));
                xm = x - 0x40;
                __asm__ volatile("" : "+r"(xm));
                ym = y - 0x40;
                __asm__ volatile("" : "+r"(ym));
                x += 0x40;
                __asm__ volatile("" : "+r"(x));
                y += 0x40;
                __asm__ volatile("" : "+r"(y));
                *(s32 *)(s0 + 0x30) = x;
                *(s32 *)(s0 + 0x20) = xm;
                *(s32 *)(s0 + 0x34) = y;
                *(s32 *)(s0 + 0x24) = ym;
            }
            s0 += 0x40;
        } while (i != 0);
    }
    if (n != 0) {
        func_002B2AD8(*(void **)((u8 *)b + 0x54), (s32)(s0 - *(u8 **)((u8 *)b + 0x54)) / 16, 0, 0);
        *(u8 **)((u8 *)b + 0x54) = s0;
    }
#undef arg0
}


#include "vu0.h"

extern u8 owu_chr_drawoff_back[];
void func_002B5348(void *, void *, void *, void *);
s32 op1_md_draw(s32, void *);

void func_002AFDC0(AnimCtx *o, int b)
{
    u8 *arg0 = (u8 *)o;
    u8 *t = (u8 *)o->p220;
    u8 *p80;
    u8 *pC0;
    float sc;
    s8 *mode;
    /* DEBT(REG): scratch registers named by the original VU0 sequences */
    register u8 *d __asm__("$4");
    register u32 v0 __asm__("$2");
    register u32 v1 __asm__("$3");
    register u8 *a1 __asm__("$5"); /* DEBT(REG)/DEBT(ORDER): argument register prepared early */

    if (owu_chr_drawoff_back[t[0x18]] & t[0xB3]) {
        return;
    }
    d = arg0;
    *(u64 *)(arg0 + 0x10) = 0;
    *(u32 *)(arg0 + 0x18) = *(u32 *)(t + 0xC8);
    sc = 256.0f;
    mode = (s8 *)(t + 0xA8);
    switch (mode[0]) {
    case 1:
        sc = *(float *)(t + 0x3C);
        break;
    case 2:
        MIPS_ASM_LW(v0, 0x3C, t);
        v1 = 0x437F0000;
        VU0_QMTC2_NI(31, v0);
        VU0_CTC2_NI(21, v1);
        VU0_OP("vsub.xyzw $vf30, $vf0, $vf0");
        VU0_OP("vminii.xyzw $vf31, $vf31, I");
        VU0_OP("vmax.xyzw $vf31, $vf31, $vf30");
        VU0_OP("vftoi0.xyzw $vf31, $vf31");
        VU0_QMFC2_NI(v0, 31);
        MIPS_ASM_SB(v0, 0x1B, d);
        break;
    case 3:
        MIPS_ASM_LW(v0, 0x3C, t);
        VU0_QMTC2_NI(31, v0);
        VU0_OP("vftoi0.xyzw $vf31, $vf31");
        VU0_QMFC2_NI(v0, 31);
        MIPS_ASM_DSLL(v0, 16);
        MIPS_ASM_SW(v0, 0x10, d);
        break;
    case 4:
        MIPS_ASM_LW(v0, 0x3C, t);
        VU0_QMTC2_NI(31, v0);
        VU0_OP("vftoi0.xyzw $vf31, $vf31");
        VU0_QMFC2_NI(v0, 31);
        MIPS_ASM_DSLL(v0, 16);
        MIPS_ASM_SW(v0, 0x14, d);
        break;
    }
    switch (mode[1]) {
    case 1:
        sc = *(float *)(t + 0x4C);
        break;
    case 2:
        MIPS_ASM_LW(v0, 0x4C, t);
        v1 = 0x437F0000;
        VU0_QMTC2_NI(31, v0);
        VU0_CTC2_NI(21, v1);
        VU0_OP("vsub.xyzw $vf30, $vf0, $vf0");
        VU0_OP("vminii.xyzw $vf31, $vf31, I");
        VU0_OP("vmax.xyzw $vf31, $vf31, $vf30");
        VU0_OP("vftoi0.xyzw $vf31, $vf31");
        VU0_QMFC2_NI(v0, 31);
        MIPS_ASM_SB(v0, 0x1B, d);
        break;
    case 3:
        MIPS_ASM_LW(v0, 0x4C, t);
        VU0_QMTC2_NI(31, v0);
        VU0_OP("vftoi0.xyzw $vf31, $vf31");
        VU0_QMFC2_NI(v0, 31);
        MIPS_ASM_DSLL(v0, 16);
        MIPS_ASM_SW(v0, 0x10, d);
        break;
    case 4:
        MIPS_ASM_LW(v0, 0x4C, t);
        VU0_QMTC2_NI(31, v0);
        VU0_OP("vftoi0.xyzw $vf31, $vf31");
        VU0_QMFC2_NI(v0, 31);
        MIPS_ASM_DSLL(v0, 16);
        MIPS_ASM_SW(v0, 0x14, d);
        break;
    }
    p80 = arg0 + 0x80;
    *(u16 *)(arg0 + 0x8) = *(u16 *)(t + 0xC2);
    pC0 = arg0 + 0xC0;
    *(u32 *)(arg0 + 0x0) = *(u16 *)(t + 0xC0);
    *(u32 *)(arg0 + 0xC) = *(u32 *)(t + 0xD0);
    op_unit_m_scale(p80, sc * (1.0f / 2097152.0f));
    func_002B5348(p80, p80, t + 0x30, t + 0x90);
    a1 = _opp_opus_local_get(arg0, t);
    __asm__ volatile("" : "+r"(a1));
    _opp_func_002B56D8(p80, a1, p80);
    _opp_func_002B56D8(pC0, arg0 + 0x2C0, p80);
    /* DEBT(ORDER): empty asm statements keep the store order */
    v1 = *(u32 *)((u8 *)b + 0x28);
    a1 = arg0;
    __asm__ volatile("" : "+r"(a1), "+r"(v1) : : "memory");
    *(u32 *)(arg0 + 0x1C) = 0;
    __asm__ volatile("" : : : "memory");
    *(u32 *)(arg0 + 0x4) = v1;
    v0 = *(u32 *)(t + 0xC4);
    __asm__ volatile("" : "+r"(v0) : : "memory");
    v1 = *(u32 *)((u8 *)b + 0x54);
    __asm__ volatile("" : "+r"(v0), "+r"(v1) : : "memory");
    *(u32 *)(arg0 + 0x40) = v0;
    __asm__ volatile("" : : : "memory");
    *(u8 **)(arg0 + 0x20) = pC0;
    __asm__ volatile("" : : : "memory");
    *(u8 **)(arg0 + 0x30) = p80;
    __asm__ volatile("" : : : "memory");
    *(u32 *)(arg0 + 0x34) = v1;
    __asm__ volatile("" : : : "memory");
    *(u64 *)(arg0 + 0x38) = 0;
    __asm__ volatile("" : : : "memory");
    *(u32 *)(arg0 + 0x44) = 0;
    *(s32 *)((u8 *)b + 0x54) = op1_md_draw(*(s32 *)(t + 0xE0), a1);
}


#include "vu0.h"

void func_002B5348(void *, void *, void *, void *);
void func_002B58B0(void *, void *, void *);
void func_002B2AD8(void *, s32, s32, s32);
s32 op1_md_draw(s32, void *);
void *func_002B0178(void *, void *, void *, void *, s32);
void func_002B0400(void *, void *, void *, void *, void *);
void _opp_func_002B56D8(void *, void *, void *) __asm__("func_002B56D8");
void *_opp_opus_local_get(void *, void *) __asm__("opus_local_get");

typedef struct OppCtx0 {
    union {
        u_long128 q;
        s32 w[4];
    } u0;
    u8 pad10[0x20E];
    s8 b21E;
    u8 pad21F;
    void *p220;
} OppCtx0; /* DEBT(NAME) */

void opp_md_point4(void *arg0, void *arg1)
{
    OppCtx0 *o = (OppCtx0 *)arg0;
    void *p80 = (u8 *)arg0 + 0x80;
    void *pC0 = (u8 *)arg0 + 0xC0;
    void *t = o->p220;
    s16 *pA8 = *(s16 **)((u8 *)t + 0xA8);
    s16 *pA8_1 = pA8 + 1;
    register float sc __asm__("$f0") = *(float *)((u8 *)t + 0x3C);
    void *p100;
    s32 ret;

    __asm__ volatile("" : "+f"(sc));
    o->u0.q = *(u_long128 *)((u8 *)t + 0x30);
    __asm__ volatile("" ::: "memory");
    o->u0.w[0] = 0;
    p100 = (u8 *)arg0 + 0x100;
    op_unit_m_scale(p80, sc * (1.0f / 2097152.0f));
    func_002B5348(p80, p80, (u8 *)t + 0x30, (u8 *)t + 0x90);
    _opp_func_002B56D8(pC0, _opp_opus_local_get(arg0, t), p80);
    _opp_func_002B56D8(pC0, (u8 *)arg0 + 0x2C0, pC0);
    ret = (s32)func_002B0178(p100, arg0, arg1, t, pA8[1]);
    *(u32 *)((u8 *)arg0 + 0x100) |= 0x40;
    func_002B0400(p100, arg0, arg1, t, pA8_1);
    *(s32 *)((u8 *)arg1 + 0x54) = op1_md_draw(ret, p100);
}

typedef struct {
    u32 x00;
    u32 x04;
    u16 x08;
    u16 pad0A;
    u32 x0C;
    u64 x10;
    union {
        u32 w;
        u8 b[4];
    } x18;
    union {
        u32 w;
        u8 b[4];
    } x1C;
    void *x20;
    void *x24;
    void *x28;
    void *x2C;
    u32 x30;
    u32 x34;
    u64 x38;
    u32 x40;
    u32 x44;
    u32 x48;
    u8 x4C;
    u8 x4D;
} OppsMdcDraw;

typedef struct {
    u8 pad00[0x28];
    u32 x28;
    u8 pad2C[0x28];
    u32 x54;
    u8 pad58[0x08];
    s32 x60[8];
} OppArg2;

typedef struct {
    u8 pad00[0x18];
    u8 x18;
    u8 pad19[0x05];
    u8 x1E;
    u8 pad1F[0xA1];
    u16 xC0;
    u16 xC2;
    u32 xC4;
    union {
        u32 w;
        u8 b[4];
    } xC8;
} OppArg3;

void *func_002B0178(void *arg0, void *arg1, void *arg2, void *arg3, s32 arg4)
{
    OppsMdcDraw *d = (OppsMdcDraw *)arg0;
    u8 *p1 = (u8 *)arg1;
    OppArg2 *p2 = (OppArg2 *)arg2;
    OppArg3 *p3 = (OppArg3 *)arg3;
    register u32 c80 __asm__("$6") = 0x80;
    register void *pC0 __asm__("$10") = p1 + 0xC0;
    register void *p40 __asm__("$9") = p1 + 0x40;
    register void *p80 __asm__("$7") = p1 + 0x80;
    register u32 v0 __asm__("$2");
    register u32 v1 __asm__("$3");

    __asm__("" : "+r"(pC0) : "r"(c80));
    v0 = p3->xC8.w;
    *(volatile u32 *)&d->x1C.w = 0;
    __asm__("" : "+r"(c80), "+r"(pC0), "+r"(p40), "+r"(p80));
    *(volatile u32 *)&d->x18.w = v0;
    *(volatile u64 *)&d->x10 = 0;
    v0 = p2->x28;
    v1 = p3->xC0;
    __asm__("" : "+r"(v0), "+r"(v1));
    *(volatile u8 *)&d->x4D = c80;
    *(volatile u8 *)&d->x4C = c80;
    *(volatile u32 *)&d->x04 = v0;
    *(volatile u32 *)&d->x00 = v1;
    v0 = *(volatile u32 *)&p2->x54;
    v1 = *(volatile u16 *)&p3->xC2;
    __asm__("" : "+r"(v0), "+r"(v1));
    *(volatile u32 *)&d->x34 = v0;
    *(volatile u16 *)&d->x08 = v1;
    __asm__ volatile("" : : : "memory");
    *(volatile void **)&d->x28 = p40;
    *(volatile void **)&d->x2C = p80;
    *(volatile void **)&d->x20 = pC0;
    __asm__ volatile("" : : : "memory");
    *(volatile u32 *)&d->x44 = 0;
    *(volatile u32 *)&d->x0C = 0;
    *(volatile u32 *)&d->x40 = 0;
    *(volatile u64 *)&d->x38 = 0;
    __asm__ volatile("" : : : "memory");
    d->x24 = p1;
    if (arg4 >= 0) {
        return op_oef2_a_get(p2->x60[p3->x1E], 4, arg4);
    }
    return 0;
}

void func_002B0228(void *arg0, void *arg1, void *arg2, void *arg3, void *arg4)
{
    /* DEBT(REG): same register layout idiom as func_002B0400 (the original is one asm block with these operands) */
    register void *fp __asm__("$30") = arg1;
    register void *s7 __asm__("$23") = arg2;
    register void *s6 __asm__("$22") = arg0;
    register void *s5 __asm__("$21") = arg3;
    register s16 *p __asm__("$19") = (s16 *)arg4 + 1;
    register u8 *s0 __asm__("$16") = *(u8 **)((u8 *)s6 + 0x24);
    register u8 *s1 __asm__("$17") = *(u8 **)((u8 *)s6 + 0x28);
    register u32 s2 __asm__("$18");
    register s32 i __asm__("$20");

    MMI_SQ_ZERO(0x0, s0);
    MMI_SQ_ZERO(0x10, s0);
    MMI_SQ_ZERO(0x20, s0);
    MMI_SQ_ZERO(0x30, s0);
    MMI_SQ_ZERO(0x0, s1);
    MMI_SQ_ZERO(0x10, s1);
    MMI_SQ_ZERO(0x20, s1);
    MMI_SQ_ZERO(0x30, s1);
    s2 = 0x70003F00;
    i = 3;
    __asm__ volatile("" : "+r"(s2), "+r"(fp));
    do {
        if (*p != 0) {
            register u8 *t __asm__("$4") = (u8 *)opus_no_get((int)s7, (AnimTgt *)s5, *p);
            register u32 v0 __asm__("$2");
            register u_long128 q __asm__("$2");
            register s32 zero __asm__("$0");

            VU0_LQC2(31, 0x90, s5);
            VU0_LQC2(30, 0x90, t);
            VU0_OP("vsub.xyzw $vf29, $vf30, $vf31");
            VU0_SQC2(29, 0x0, s1);
            v0 = *(u32 *)(t + 0x4C);
            if (v0 == 0) {
                MIPS_NOP();
                v0 = 0x3F800000;
                VU0_QMTC2_NI(28, v0);
                /* DEBT(FAKE): the original asm block has an explicit (dead) nop after its `b`; an always-taken
                 * branch on $zero (same encoding as `b`) keeps the nop reachable for the compiler */
                if (zero == 0) {
                    goto join;
                }
                MIPS_NOP();
            }
            {
                VU0_OP("vmul.xyz $vf28, $vf29, $vf29");
                VU0_OP("vaddy.x $vf28, $vf28, $vf28y");
                VU0_OP("vaddz.x $vf28, $vf28, $vf28z");
                VU0_OP("vsqrt Q, $vf28x");
                VU0_QMTC2_NI(27, v0);
                VU0_OP("vwaitq");
                VU0_OP("vaddq.x $vf28, $vf0, Q");
                VU0_OP("vdiv Q, $vf27x, $vf28x");
                VU0_OP("vwaitq");
                VU0_OP("vaddq.x $vf28, $vf0, Q");
            }
        join:
            __asm__ volatile("");
            v0 = 0x3B800000;
            VU0_QMTC2_NI(26, v0);
            v0 = *(u32 *)(t + 0x3C);
            VU0_QMTC2_NI(25, v0);
            VU0_OP("vmulx.x $vf28, $vf28, $vf26x");
            VU0_OP("vmulx.x $vf28, $vf28, $vf25x");
            VU0_QMFC2_NI(v0, 28);
            *(u32 *)(s1 + 0xC) = v0;
            v0 = *(u32 *)(t + 0xC8);
            MMI_OP2Z("pextlb", q, v0);
            MMI_OP2Z("pextlh", q, q);
            VU0_QMTC2_NI(31, q);
            VU0_OP("vitof0.xyzw $vf31, $vf31");
            v0 = 0x3C800000;
            VU0_QMTC2_NI(30, v0);
            VU0_OP("vmulx.xyzw $vf31, $vf31, $vf30x");
            VU0_SQC2(31, 0x0, s0);
        }
        s0 += 0x10;
        s1 += 0x10;
        p++;
    } while (--i >= 0);
    __asm__ volatile("" : : "r"(s2), "r"(fp));
    {
        register s32 c80 __asm__("$6") = 0x80;
        register s32 cm1 __asm__("$5") = -1;
        {
            register s32 t __asm__("$7") = (s32)(*(float *)((u8 *)s5 + 0x30));
            register s32 v __asm__("$2") = (u32)t >> 31;
            register s32 r __asm__("$7");
            v = (t + v) >> 1;
            if (v >= 0x80) {
                r = c80;
            } else {
                r = v;
            }
            if (r <= cm1) {
                r = 0;
            }
            __asm__("" : "+r"(r) : "r"(v));
            ((u8 *)s6)[0x4C] = r;
        }
        {
            register s32 t __asm__("$7") = (s32)(*(float *)((u8 *)s5 + 0x4C));
            register s32 v __asm__("$2") = (u32)t >> 31;
            register s32 r __asm__("$7");
            v = (t + v) >> 1;
            if (v >= 0x80) {
                r = c80;
            } else {
                r = v;
            }
            if (r <= cm1) {
                r = 0;
            }
            ((u8 *)s6)[0x4D] = r;
        }
    }
}


void func_002B0400(void *arg0, void *arg1, void *arg2, void *arg3, void *arg4)
{
    register void *s7 __asm__("$23") = arg2;
    register void *s6 __asm__("$22") = arg0;
    register void *s5 __asm__("$21") = arg3;
    register u8 *s0 __asm__("$16") = *(u8 **)((u8 *)s6 + 0x24);
    register u8 *s1 __asm__("$17") = *(u8 **)((u8 *)s6 + 0x28);
    register u32 s2 __asm__("$18");
    register u32 fp __asm__("$30");
    register s16 *p __asm__("$20") = (s16 *)arg4 + 1;
    register s32 i __asm__("$19");

    MMI_SQ_ZERO(0x0, s0);
    MMI_SQ_ZERO(0x10, s0);
    MMI_SQ_ZERO(0x20, s0);
    MMI_SQ_ZERO(0x30, s0);
    MMI_SQ_ZERO(0x0, s1);
    MMI_SQ_ZERO(0x10, s1);
    MMI_SQ_ZERO(0x20, s1);
    MMI_SQ_ZERO(0x30, s1);
    s2 = 0x70003F00;
    fp = 0;
    __asm__ volatile("" : "+r"(s2), "+r"(fp));
    i = 3;
    do {
        if (*p != 0) {
            register u8 *t __asm__("$4") = (u8 *)opus_no_get((int)s7, (AnimTgt *)s5, *p);
            register u32 v0 __asm__("$2");
            register u_long128 q __asm__("$2");

            VU0_LQC2(30, 0x90, t);
            VU0_SQC2(30, 0x0, s1);
            v0 = *(u32 *)(t + 0x4C);
            VU0_QMTC2_NI(28, v0);
            v0 = 0x3D800000;
            VU0_QMTC2_NI(26, v0);
            VU0_OP("vmulx.x $vf28, $vf28, $vf26x");
            VU0_QMFC2_NI(v0, 28);
            *(u32 *)(s1 + 0xC) = v0;
            v0 = *(u32 *)(t + 0xC8);
            MMI_OP2Z("pextlb", q, v0);
            MMI_OP2Z("pextlh", q, q);
            VU0_QMTC2_NI(31, q);
            VU0_OP("vitof0.xyzw $vf31, $vf31");
            v0 = 0x3C800000;
            VU0_QMTC2_NI(30, v0);
            VU0_OP("vmulx.xyzw $vf31, $vf31, $vf30x");
            VU0_SQC2(31, 0x0, s0);
        }
        s0 += 0x10;
        s1 += 0x10;
        p++;
    } while (--i >= 0);
    __asm__ volatile("" : : "r"(s2), "r"(fp));
    {
        register s32 c80 __asm__("$6") = 0x80;
        register s32 cm1 __asm__("$5") = -1;
        {
            register s32 t __asm__("$7") = (s32)(*(float *)((u8 *)s5 + 0x30));
            register s32 v __asm__("$2") = (u32)t >> 31;
            register s32 r __asm__("$7");
            v = (t + v) >> 1;
            if (v >= 0x80) {
                r = c80;
            } else {
                r = v;
            }
            if (r <= cm1) {
                r = 0;
            }
            __asm__("" : "+r"(r) : "r"(v));
            ((u8 *)s6)[0x4C] = r;
        }
        {
            register s32 t __asm__("$7") = (s32)(*(float *)((u8 *)s5 + 0x4C));
            register s32 v __asm__("$2") = (u32)t >> 31;
            register s32 r __asm__("$7");
            v = (t + v) >> 1;
            if (v >= 0x80) {
                r = c80;
            } else {
                r = v;
            }
            if (r <= cm1) {
                r = 0;
            }
            ((u8 *)s6)[0x4D] = r;
        }
    }
}

typedef union U64Alias {
    u64 q;
    u8 b[8];
} U64Alias; /* DEBT(NAME) */

void opp_gline(void *arg0, void *arg1)
{
    u8 *s1 = *(u8 **)((u8 *)arg0 + 0x220);
    u8 *s4 = (u8 *)opus_no_get((int)arg1, (AnimTgt *)s1, *(s16 *)(s1 + 0xA8));
    u8 *s0 = *(u8 **)((u8 *)arg1 + 0x54);
    void *loc = _opp_opus_local_get(arg0, s1);
    u_long128 c;

    _opp_func_002B56D8(arg0, (u8 *)arg0 + 0x2C0, loc);
    *(u64 *)(s0 + 0x10) = 0x5024C00000008001ULL;
    *(u64 *)(s0 + 0x18) = 0x4141EULL;
    s0[0x20] = s1[0xC2];
    {
        u8 c3 = s1[0xC3];
        ((U64Alias *)(s0 + 0x28))->q = 0x42ULL;
        s0[0x34] = c3;
    }
    {
        u32 w = *(u32 *)(s1 + 0xC8);
        MMI_OP2Z("pextlb", c, w);
        MMI_OP2Z("pextlh", c, c);
    }
    *(u_long128 *)(s0 + 0x30) = c;
    func_002B58B0(s0 + 0x40, arg0, s1 + 0x90);
    {
        u32 w = *(u32 *)(s4 + 0xC8);
        MMI_OP2Z("pextlb", c, w);
        MMI_OP2Z("pextlh", c, c);
    }
    *(u_long128 *)(s0 + 0x50) = c;
    func_002B58B0(s0 + 0x60, arg0, s4 + 0x90);
    s0 += 0x70;
    func_002B2AD8(*(void **)((u8 *)arg1 + 0x54), (s32)(s0 - *(u8 **)((u8 *)arg1 + 0x54)) / 16, 0, 0);
    *(u8 **)((u8 *)arg1 + 0x54) = s0;
}

void _m2c_func_002B06B0_func_002B56D8(void *, void *, void *) __asm__("func_002B56D8");
s32 _m2c_func_002B06B0_op1_mdc_draw(s32, void *, void *, void *, void *) __asm__("op1_mdc_draw");
void *_m2c_func_002B06B0_opus_local_get(void *, void *) __asm__("opus_local_get");
void _m2c_func_002B06B0_opus_rt_m_chara(void *, u8, void *, void *, s8, float) __asm__("opus_rt_m_chara");
s32 _m2c_func_002B06B0_rcefChrDraw(void *, void *, void *, void *, s16) __asm__("rcefChrDraw");
/* DEBT(CAST) */
void func_002B06B0(void *arg0) {
    s32 temp_2;
    void *temp_17;
    void *temp_18;
    void *temp_19;
    void *temp_20;
    void *temp_21;
    void *temp_22;

    temp_21 = arg0 + 0x80;
    temp_17 = (*(void **)((u8 *)(arg0) + (0x220)));
    temp_20 = arg0 + 0xC0;
    temp_22 = arg0 + 0x2C0;
    temp_18 = arg0 + 0x100;
    _m2c_func_002B06B0_opus_rt_m_chara(temp_21, (*(u8 *)((u8 *)(temp_17) + (0x18))), temp_17 + 0x30, temp_17 + 0x90, (*(s8 *)((u8 *)(arg0) + (0x21E))), (*(float *)((u8 *)(temp_17) + (0x3C))));
    temp_19 = arg0 + 0x300;
    _m2c_func_002B06B0_func_002B56D8(temp_20, _m2c_func_002B06B0_opus_local_get(arg0, temp_17), temp_21);
    _m2c_func_002B06B0_func_002B56D8(temp_20, temp_22, temp_20);
    _m2c_func_002B06B0_rcefChrDraw(temp_18, arg0, temp_19, temp_17, -1);
    temp_2 = _m2c_func_002B06B0_rcefChrDraw(temp_18, arg0, temp_19, temp_17, (*(s16 *)((u8 *)(temp_17) + (0xA8))));
    (*(u8 *)((u8 *)(temp_18) + (0x4C))) = 0x80;
    (*(s8 *)((u8 *)(temp_18) + (0x4D))) = 0;
    (*(s32 *)((u8 *)(temp_19) + (0x54))) = _m2c_func_002B06B0_op1_mdc_draw(temp_2, temp_18, temp_21, arg0 + 0x280, temp_22);
}

void _opp_func_002B0BF0(void *, void *, void *, void *, void *) __asm__("func_002B0BF0");
void _opp_func_002B0DC8(void *, void *, void *, void *, void *) __asm__("func_002B0DC8");

typedef struct OppCtx {
    union {
        u_long128 q;
        s32 w[4];
    } u0;
    u8 pad10[0x20E];
    s8 b21E;
    u8 pad21F;
    void *p220;
} OppCtx; /* DEBT(NAME) */

/* DEBT(CAST): OppCtx overlays AnimCtx for non-aliasing b21E and 128-bit copy */
/* DEBT(ORDER): barriers keep lw/lq/sq/sw before opus_rt_m_chara */
/* DEBT(REG): pin s2/s3/s4/s6 to match callee-saved register allocation */
void opp_mdc_parallel4(void *arg0, void *arg1)
{
    OppCtx *o = (OppCtx *)arg0;
    register void *p80 __asm__("$20") = (u8 *)arg0 + 0x80;
    register void *pC0 __asm__("$18") = (u8 *)arg0 + 0xC0;
    register void *p100 __asm__("$19") = (u8 *)arg0 + 0x100;
    void *t = o->p220;
    register s16 *pA8 __asm__("$22") = *(s16 **)((u8 *)t + 0xA8);
    s32 ret;

    __asm__ volatile("" : "+r"(pA8), "+r"(pC0), "+r"(p100));
    o->u0.q = *(u_long128 *)((u8 *)t + 0x30);
    __asm__ volatile("" ::: "memory");
    o->u0.w[0] = 0;
    _m2c_func_002B06B0_opus_rt_m_chara(p80, *(u8 *)((u8 *)t + 0x18), arg0, (u8 *)t + 0x90, o->b21E, *(float *)((u8 *)t + 0x3C));
    _m2c_func_002B06B0_func_002B56D8(pC0, _m2c_func_002B06B0_opus_local_get(arg0, t), p80);
    _m2c_func_002B06B0_func_002B56D8(pC0, (u8 *)arg0 + 0x2C0, pC0);
    ret = _m2c_func_002B06B0_rcefChrDraw(p100, arg0, arg1, t, *pA8);
    _opp_func_002B0BF0(p100, arg0, arg1, t, pA8);
    *(s32 *)((u8 *)arg1 + 0x54) = _m2c_func_002B06B0_op1_mdc_draw(ret, p100, p80, (u8 *)arg0 + 0x280, (u8 *)arg0 + 0x2C0);
}

/* DEBT(CAST): OppCtx overlays AnimCtx for non-aliasing b21E and 128-bit copy */
/* DEBT(ORDER): barriers keep lw/lq/sq/sw before opus_rt_m_chara */
/* DEBT(REG): pin s2/s3/s4/s6 to match callee-saved register allocation */
void opp_mdc_point4(void *arg0, void *arg1)
{
    OppCtx *o = (OppCtx *)arg0;
    register void *p80 __asm__("$20") = (u8 *)arg0 + 0x80;
    register void *pC0 __asm__("$18") = (u8 *)arg0 + 0xC0;
    register void *p100 __asm__("$19") = (u8 *)arg0 + 0x100;
    void *t = o->p220;
    register s16 *pA8 __asm__("$22") = *(s16 **)((u8 *)t + 0xA8);
    s32 ret;

    __asm__ volatile("" : "+r"(pA8), "+r"(pC0), "+r"(p100));
    o->u0.q = *(u_long128 *)((u8 *)t + 0x30);
    __asm__ volatile("" ::: "memory");
    o->u0.w[0] = 0;
    _m2c_func_002B06B0_opus_rt_m_chara(p80, *(u8 *)((u8 *)t + 0x18), arg0, (u8 *)t + 0x90, o->b21E, *(float *)((u8 *)t + 0x3C));
    _m2c_func_002B06B0_func_002B56D8(pC0, _m2c_func_002B06B0_opus_local_get(arg0, t), p80);
    _m2c_func_002B06B0_func_002B56D8(pC0, (u8 *)arg0 + 0x2C0, pC0);
    ret = _m2c_func_002B06B0_rcefChrDraw(p100, arg0, arg1, t, *pA8);
    *(u32 *)((u8 *)arg0 + 0x100) |= 0x40;
    _opp_func_002B0DC8(p100, arg0, arg1, t, pA8);
    *(s32 *)((u8 *)arg1 + 0x54) = _m2c_func_002B06B0_op1_mdc_draw(ret, p100, p80, (u8 *)arg0 + 0x280, (u8 *)arg0 + 0x2C0);
}

void *rcefChrDraw(OppsMdcDraw *a0, u8 *a1, u8 *a2, u8 *a3, s32 a4)
{
    register u32 v0 __asm__("$2");
    register u32 c80 __asm__("$10");
    register u8 *r_a1 __asm__("$7");
    register u8 *pC0 __asm__("$13");
    register u8 *p40 __asm__("$11");
    register u32 v1 __asm__("$3");
    register u8 *p80 __asm__("$12");
    register u32 v6 __asm__("$6");
    register s32 neg1 __asm__("$5");
    void *hd;

    v0 = 0x808080;
    c80 = 0x80;
    r_a1 = a1;
    pC0 = r_a1 + 0xC0;
    p40 = r_a1 + 0x40;
    v1 = *(u32 *)(a3 + 0xC8);
    p80 = r_a1 + 0x80;
    *(volatile u32 *)&a0->x18.w = v0;
    *(volatile u32 *)&a0->x1C.w = v1;
    *(volatile u8 *)&a0->x1C.b[3] = 0;
    neg1 = -1;
    v0 = *(u8 *)(a3 + 0xCB);
    *(volatile u64 *)&a0->x10 = 0;
    *(volatile u8 *)&a0->x18.b[3] = v0;
    v0 = *(u16 *)(a3 + 0xC0);
    *(volatile u32 *)&a0->x0C = 0;
    *(volatile u32 *)&a0->x00 = v0;
    v1 = *(u32 *)(a2 + 0x28);
    v6 = *(u32 *)(a3 + 0xC4);
    *(volatile u8 *)&a0->x4D = c80;
    *(volatile u8 *)&a0->x4C = c80;
    *(volatile u32 *)&a0->x04 = v1;
    v1 = *(u16 *)(a3 + 0xC2);
    v0 = *(u32 *)(a2 + 0x54);
    *(volatile u32 *)&a0->x40 = v6;
    *(volatile u32 *)&a0->x34 = v0;
    *(volatile u16 *)&a0->x08 = v1;
    __asm__("" : "+r"(a0));
    *(volatile void **)&a0->x28 = p40;
    *(volatile void **)&a0->x2C = p80;
    *(volatile void **)&a0->x20 = pC0;
    __asm__("" : "+r"(a0));
    *(volatile u32 *)&a0->x44 = 0;
    *(volatile u64 *)&a0->x38 = 0;
    __asm__("" : "+r"(a0));
    *(volatile void **)&a0->x24 = r_a1;
    hd = (void *)owu_chr_hd[*(u8 *)(a3 + 0x18)];
    Ch_TextureLoadImage(hd, neg1);
    func_0010D4D8(hd, -1);
    if (a4 != -1) {
        return (void *)op_oef2_a_get(*(s32 *)(a2 + (*(u8 *)(a3 + 0x1E) << 2) + 0x60), 4, a4);
    }
    return 0;
}

void *opps_mdc_init_notc(OppsMdcDraw *a0, u8 *a1, u8 *a2, u8 *a3, int a4)
{
    register u8 *r_a3 __asm__("$12") = a3;
    register u32 c808080 __asm__("$2");
    register u8 *r_a2 __asm__("$13");
    register u32 v3 __asm__("$3");
    register u32 c80 __asm__("$7");
    register u8 *pC0 __asm__("$11");
    register u8 *p40 __asm__("$9");
    register u8 *p80 __asm__("$10");
    register int r_a4 __asm__("$14");
    register int neg1 __asm__("$8");
    register u32 v6 __asm__("$6");

    __asm__ volatile("" : "+r"(r_a3));
    c808080 = 0x808080;
    __asm__ volatile("" : "+r"(c808080));
    r_a2 = a2;
    v3 = *(u32 *)(r_a3 + 0xC8);
    c80 = 0x80;
    __asm__ volatile("" : "+r"(r_a2), "+r"(v3), "+r"(c80));
    a0->x18.w = c808080;
    pC0 = a1 + 0xC0;
    __asm__ volatile("" : "+r"(pC0) : : "memory");
    a0->x1C.w = v3;
    p40 = a1 + 0x40;
    __asm__ volatile("" : "+r"(p40) : : "memory");
    a0->x1C.b[3] = 0;
    p80 = a1 + 0x80;
    __asm__ volatile("" : "+r"(p80) : : "memory");
    r_a4 = a4;
    v3 = *(u8 *)(r_a3 + 0xCB);
    __asm__ volatile("" : "+r"(r_a4), "+r"(v3));
    neg1 = -1;
    __asm__ volatile("" : "+r"(neg1) : : "memory");
    a0->x10 = 0;
    __asm__ volatile("" : : : "memory");
    a0->x18.b[3] = v3;
    c808080 = *(u16 *)(r_a3 + 0xC0);
    __asm__ volatile("" : "+r"(c808080) : : "memory");
    a0->x0C = 0;
    __asm__ volatile("" : : : "memory");
    a0->x00 = c808080;
    v3 = *(u32 *)(r_a2 + 0x28);
    v6 = *(u32 *)(r_a3 + 0xC4);
    __asm__ volatile("" : "+r"(v3), "+r"(v6) : : "memory");
    a0->x4D = c80;
    __asm__ volatile("" : : : "memory");
    a0->x04 = v3;
    __asm__ volatile("" : : : "memory");
    a0->x4C = c80;
    __asm__ volatile("" : : : "memory");
    a0->x40 = v6;
    c808080 = *(u32 *)(r_a2 + 0x54);
    __asm__ volatile("" : "+r"(c808080) : : "memory");
    v3 = *(u16 *)(r_a3 + 0xC2);
    __asm__ volatile("" : "+r"(v3) : : "memory");
    a0->x34 = c808080;
    a0->x08 = v3;
    a0->x28 = p40;
    a0->x2C = p80;
    a0->x20 = pC0;
    a0->x44 = 0;
    a0->x38 = 0;
    __asm__ volatile("" : : : "memory");
    a0->x24 = a1;
    if (r_a4 != neg1) {
        register u8 *p2 __asm__("$2") = r_a2 + (*(u8 *)(r_a3 + 0x1E) << 2);
        __asm__("" : "+r"(p2));
        return (void *)op_oef2_a_get(*(s32 *)(p2 + 0x60), 4, r_a4);
    }
    return 0;
}

void func_002B0BF0(void *arg0, void *arg1, void *arg2, void *arg3, void *arg4)
{
    /* DEBT(REG): same as func_002B0228 (the original is one asm block with these operands) */
    register void *fp __asm__("$30") = arg1;
    register void *s7 __asm__("$23") = arg2;
    register void *s6 __asm__("$22") = arg0;
    register void *s5 __asm__("$21") = arg3;
    register s16 *p __asm__("$19") = (s16 *)arg4 + 1;
    register u8 *s0 __asm__("$16") = *(u8 **)((u8 *)s6 + 0x24);
    register u8 *s1 __asm__("$17") = *(u8 **)((u8 *)s6 + 0x28);
    register u32 s2 __asm__("$18");
    register s32 i __asm__("$20");

    MMI_SQ_ZERO(0x0, s0);
    MMI_SQ_ZERO(0x10, s0);
    MMI_SQ_ZERO(0x20, s0);
    MMI_SQ_ZERO(0x30, s0);
    MMI_SQ_ZERO(0x0, s1);
    MMI_SQ_ZERO(0x10, s1);
    MMI_SQ_ZERO(0x20, s1);
    MMI_SQ_ZERO(0x30, s1);
    s2 = 0x70003F00;
    i = 3;
    __asm__ volatile("" : "+r"(s2), "+r"(fp));
    do {
        if (*p != 0) {
            register u8 *t __asm__("$4") = (u8 *)opus_no_get((int)s7, (AnimTgt *)s5, *p);
            register u32 v0 __asm__("$2");
            register u_long128 q __asm__("$2");
            register s32 zero __asm__("$0");

            VU0_LQC2(31, 0x90, s5);
            VU0_LQC2(30, 0x90, t);
            VU0_OP("vsub.xyzw $vf29, $vf30, $vf31");
            VU0_SQC2(29, 0x0, s1);
            v0 = *(u32 *)(t + 0x4C);
            if (v0 == 0) {
                MIPS_NOP();
                v0 = 0x3F800000;
                VU0_QMTC2_NI(28, v0);
                /* DEBT(FAKE): the original asm block has an explicit (dead) nop after its `b`; an always-taken
                 * branch on $zero (same encoding as `b`) keeps the nop reachable for the compiler */
                if (zero == 0) {
                    goto join;
                }
                MIPS_NOP();
            }
            {
                VU0_OP("vmul.xyz $vf28, $vf29, $vf29");
                VU0_OP("vaddy.x $vf28, $vf28, $vf28y");
                VU0_OP("vaddz.x $vf28, $vf28, $vf28z");
                VU0_OP("vsqrt Q, $vf28x");
                VU0_QMTC2_NI(27, v0);
                VU0_OP("vwaitq");
                VU0_OP("vaddq.x $vf28, $vf0, Q");
                VU0_OP("vdiv Q, $vf27x, $vf28x");
                VU0_OP("vwaitq");
                VU0_OP("vaddq.x $vf28, $vf0, Q");
            }
        join:
            __asm__ volatile("");
            v0 = 0x3B800000;
            VU0_QMTC2_NI(26, v0);
            v0 = *(u32 *)(t + 0x3C);
            VU0_QMTC2_NI(25, v0);
            VU0_OP("vmulx.x $vf28, $vf28, $vf26x");
            VU0_OP("vmulx.x $vf28, $vf28, $vf25x");
            VU0_QMFC2_NI(v0, 28);
            *(u32 *)(s1 + 0xC) = v0;
            v0 = *(u32 *)(t + 0xC8);
            MMI_OP2Z("pextlb", q, v0);
            MMI_OP2Z("pextlh", q, q);
            VU0_QMTC2_NI(31, q);
            VU0_OP("vitof0.xyzw $vf31, $vf31");
            v0 = 0x3C800000;
            VU0_QMTC2_NI(30, v0);
            VU0_OP("vmulx.xyzw $vf31, $vf31, $vf30x");
            VU0_SQC2(31, 0x0, s0);
        }
        s0 += 0x10;
        s1 += 0x10;
        p++;
    } while (--i >= 0);
    __asm__ volatile("" : : "r"(s2), "r"(fp));
    {
        register s32 c80 __asm__("$6") = 0x80;
        register s32 cm1 __asm__("$5") = -1;
        {
            register s32 t __asm__("$7") = (s32)(*(float *)((u8 *)s5 + 0x30));
            register s32 v __asm__("$2") = (u32)t >> 31;
            register s32 r __asm__("$7");
            v = (t + v) >> 1;
            if (v >= 0x80) {
                r = c80;
            } else {
                r = v;
            }
            if (r <= cm1) {
                r = 0;
            }
            __asm__("" : "+r"(r) : "r"(v));
            ((u8 *)s6)[0x4C] = r;
        }
        {
            register s32 t __asm__("$7") = (s32)(*(float *)((u8 *)s5 + 0x4C));
            register s32 v __asm__("$2") = (u32)t >> 31;
            register s32 r __asm__("$7");
            v = (t + v) >> 1;
            if (v >= 0x80) {
                r = c80;
            } else {
                r = v;
            }
            if (r <= cm1) {
                r = 0;
            }
            ((u8 *)s6)[0x4D] = r;
        }
    }
}


void func_002B0DC8(void *arg0, void *arg1, void *arg2, void *arg3, void *arg4)
{
    register void *s7 __asm__("$23") = arg2;
    register void *s6 __asm__("$22") = arg0;
    register void *s5 __asm__("$21") = arg3;
    register u8 *s0 __asm__("$16") = *(u8 **)((u8 *)s6 + 0x24);
    register u8 *s1 __asm__("$17") = *(u8 **)((u8 *)s6 + 0x28);
    register u32 s2 __asm__("$18");
    register u32 fp __asm__("$30");
    register s16 *p __asm__("$20") = (s16 *)arg4 + 1;
    register s32 i __asm__("$19");

    MMI_SQ_ZERO(0x0, s0);
    MMI_SQ_ZERO(0x10, s0);
    MMI_SQ_ZERO(0x20, s0);
    MMI_SQ_ZERO(0x30, s0);
    MMI_SQ_ZERO(0x0, s1);
    MMI_SQ_ZERO(0x10, s1);
    MMI_SQ_ZERO(0x20, s1);
    MMI_SQ_ZERO(0x30, s1);
    s2 = 0x70003F00;
    fp = 0;
    __asm__ volatile("" : "+r"(s2), "+r"(fp));
    i = 3;
    do {
        if (*p != 0) {
            u8 *t = (u8 *)opus_no_get((int)s7, (AnimTgt *)s5, *p);
            register u32 v0 __asm__("$2");
            register u32 v1 __asm__("$3");
            register u_long128 q __asm__("$2");

            VU0_LQC2(30, 0x90, t);
            VU0_SQC2(30, 0x0, s1);
            v0 = *(u32 *)(t + 0x4C);
            VU0_QMTC2_NI(28, v0);
            v0 = 0x3D800000;
            VU0_QMTC2_NI(26, v0);
            VU0_OP("vmulx.x $vf28, $vf28, $vf26x");
            VU0_QMFC2_NI(v0, 28);
            *(u32 *)(s1 + 0xC) = v0;
            v0 = *(u32 *)(t + 0xC8);
            MMI_OP2Z("pextlb", q, v0);
            MMI_OP2Z("pextlh", q, q);
            VU0_QMTC2_NI(31, q);
            v1 = *(u32 *)(t + 0x3C);
            VU0_QMTC2_NI(29, v1);
            VU0_OP("vitof0.xyzw $vf31, $vf31");
            v0 = 0x3B800000;
            VU0_QMTC2_NI(30, v0);
            v1 = 0x38000000;
            VU0_QMTC2_NI(28, v1);
            VU0_OP("vmulx.w $vf31, $vf31, $vf30x");
            VU0_OP("vmulx.xyz $vf31, $vf31, $vf29x");
            VU0_OP("vmulx.xyz $vf31, $vf31, $vf28x");
            VU0_SQC2(31, 0x0, s0);
        }
        s0 += 0x10;
        s1 += 0x10;
        p++;
    } while (--i >= 0);
    __asm__ volatile("" : : "r"(s2), "r"(fp));
    {
        register s32 c80 __asm__("$6") = 0x80;
        register s32 cm1 __asm__("$5") = -1;
        {
            register s32 t __asm__("$7") = (s32)(*(float *)((u8 *)s5 + 0x30));
            register s32 v __asm__("$2") = (u32)t >> 31;
            register s32 r __asm__("$7");
            v = (t + v) >> 1;
            if (v >= 0x80) {
                r = c80;
            } else {
                r = v;
            }
            if (r <= cm1) {
                r = 0;
            }
            __asm__("" : "+r"(r) : "r"(v));
            ((u8 *)s6)[0x4C] = r;
        }
        {
            register s32 t __asm__("$7") = (s32)(*(float *)((u8 *)s5 + 0x4C));
            register s32 v __asm__("$2") = (u32)t >> 31;
            register s32 r __asm__("$7");
            v = (t + v) >> 1;
            if (v >= 0x80) {
                r = c80;
            } else {
                r = v;
            }
            if (r <= cm1) {
                r = 0;
            }
            ((u8 *)s6)[0x4D] = r;
        }
    }
}

#include "vu0.h"

int func_002A88F8(int, int, int, int, int, s16);

void opp_weapon_shadow(AnimCtx *o, void *b)
{
    u8 *t = (u8 *)o->p220;
    int b54 = *(int *)((u8 *)b + 0x54);
    int v = *(int *)(t + 0x44);

    VU0_QMTC2_NI(31, v);
    VU0_OP("vftoi0.xyzw $vf31, $vf31");
    VU0_QMFC2_NI(v, 31);
    *(int *)((u8 *)b + 0x54) = func_002A88F8(*(int *)(t + 0xBC), v, b54, *(int *)(t + 0xC8), *(int *)(t + 0xA8), *(s16 *)(t + 0xC2));
}

void opp_et_ovl(void) {
}
