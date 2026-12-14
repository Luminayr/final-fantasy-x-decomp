/* tu_324 0x2af1d0-0x2b0fc0: low; ~opp (config/tu_map.tsv) */
/* DEBT(NAME): module and names guessed: animation data readers (see w10.h). */
#include "common.h"
#include "ffx/model_draw.h"
#include "ffx/q7.h"
#include "ffx/w10.h"
#include "ffx/r6.h"
#include "ffx/v6.h"
#include "ffx/g4.h"

void func_002AF1D0(ScriptThread *o, OpusPool *b)
{
    ScriptSub *t = o->sub;
    s16 k = *t->a8.drawArgs;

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
        opp_dbg_draw_line_circle(o, (int)b);
        break;
    }
}

extern HwRegs2008250 D_2008250;
extern char D_00575AA8[];
void func_002B41B0(const char *fmt, ...);
struct ScriptSub;
void op_spline_draw_path3(u8 *spl, int a, int n, void *mtx, u8 *pkt);

void opp_dbg_draw_spl(ScriptThread *o, OpusPool *b)
{
    ScriptSub *t = o->sub;
    s16 idx = t->a8.drawArgs[1];
    ScriptSub *tgt;
    s8 *spl;
    void *loc;

    if (idx == 0) {
        tgt = t;
    } else {
        tgt = opus_no_get(b, t, idx);
    }
    spl = tgt->pBC;
    if (spl == 0) {
        if (D_2008250.b2 != 0) {
            func_002B41B0(D_00575AA8);
        }
        return;
    }
    loc = opus_local_get(o, t);
    if (spl[7] != 0) {
        op_unit_m_scale(o, 0.0625f);
        func_002DCE38(o, loc, o);
        func_002DCE38(o, (u8 *)o + 0x2C0, o);
    } else {
        func_002DCE38(o, (u8 *)o + 0x2C0, loc);
    }
    op_spline_draw_path3((u8 *)(*(int *)(spl + 8)), *(int *)(spl + 0xC), *(s16 *)spl, o, (u8 *)b->slots.w28);
}

extern u_long128 D_006F2CE0[];
extern void func_002B2A80(void *, s32, s32, s32);

void func_002AF368(ScriptThread *o, OpusPool *b)
{
    u8 *pkt = b->packetCursor;
    u8 *t = (u8 *)o->sub;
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
        u_long128 *gs = D_006F2CE0;
        *(u_long128 *)(pkt + 0x90) = gs[7];
    }
    func_002B2A80(pkt, 0xA, 0, 0);
    b->packetCursor = pkt + 0xA0;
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

typedef union OppPacketWord {
    u64 q;
    u8 b[8];
} OppPacketWord;

void func_002B5978(void *, void *, float);
void opus_chara_root_m_get(void *, void *);
void opus_get_bone_matrix(void *, void *, int);
void func_002B5880(void *, void *, void *);
void func_002B58B0(void *, void *, void *);
void func_002B2AD8(void *, s32, s32, s32);
void func_002B56D8(void *a, void *b, void *c);

void func_002AF648(ScriptThread *o, OpusPool *b)
{
    OpusPool *volatile b_slot;
    u8 *arg0 = (u8 *)o;
    u8 *t = (u8 *)o->sub;
    u8 *s0;
    void *chr;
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
    b_slot = b;
    {
        u32 idx = *(u8 *)(t + 0x18);
        float f40;
        f40 = *(float *)(t + 0x40);
        idx <<= 2;
        s0 = b->packetCursor;
        {
            u8 *ptr = (u8 *)owu_chr_hd + idx;
            chr = *(void **)ptr;
        }
        __asm__("" : "+f"(f40) : "r"(chr));
        bone = (int)f40;
    }
    sc = 10.0f / func_00110AF0((Chr *)chr);
    func_002B5978(pC0, t + 0x30, sc);
    opus_chara_root_m_get(arg0, chr);
    opus_get_bone_matrix(p40, chr, bone);
    func_002B56D8(arg0, arg0, p40);
    p30 = (u_long128 *)(arg0 + 0x30);
    __asm__("" : "+r"(p30));
    *p80 = *p30;
    __asm__ volatile("" : : : "memory");
    func_002B5880(p90, arg0, pC0);
    loc = opus_local_get(arg0, t);
    func_002B56D8(arg0, arg0 + 0x2C0, loc);
    *(u64 *)(s0 + 0x10) = 0x5024C00000008001ULL;
    *(u64 *)(s0 + 0x18) = 0x4141EULL;
    *(s8 *)(s0 + 0x20) = -0x78;
    ((OppPacketWord *)(s0 + 0x28))->q = 0x42ULL;
    s0[0x34] = 0;
    {
        u32 w = 0xF0F0F0F0;
        MMI_OP2Z("pextlb", c, w);
        MMI_OP2Z("pextlh", c, c);
    }
    *(u_long128 *)(s0 + 0x30) = c;
    {
        void *a2 = p80;
        void *a0;
        __asm__ volatile("" : "+r"(a2) : : "memory");
        a0 = s0 + 0x40;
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
        register OpusPool *bp __asm__("$2") = b_slot; /* DEBT(REG): reload the packet source into v0 */
        register OpusPool *bp3 __asm__("$3"); /* DEBT(REG): reload the destination into v1 after submission */
        func_002B2AD8(bp->packetCursor, (s32)(s0 - bp->packetCursor) / 16, 0, 0);
        bp3 = b_slot;
        bp3->packetCursor = s0;
    }
}

void func_002AF828(ScriptThread *o, OpusPool *b)
{
    u8 *arg0 = (u8 *)o;
    u8 *t = (u8 *)o->sub;
    u8 *s0 = b->packetCursor;
    s16 *pA8 = *(s16 **)(t + 0xA8);
    s16 idx1 = pA8[1];
    s16 idx2 = pA8[2];
    u8 *t1 = (u8 *)opus_no_get(b, (struct ScriptSub *)t, idx1);
    u8 *t2 = (u8 *)opus_no_get(b, (struct ScriptSub *)t, idx2);
    void *loc = opus_local_get(arg0, t);
    u_long128 c;

    func_002B56D8(arg0, arg0 + 0x2C0, loc);
    *(u64 *)(s0 + 0x10) = 0x5024C00000008001ULL;
    *(u64 *)(s0 + 0x18) = 0x4141EULL;
    *(s8 *)(s0 + 0x20) = -0x78;
    ((OppPacketWord *)(s0 + 0x28))->q = 0x42ULL;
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
    func_002B2AD8(b->packetCursor, (s32)(s0 - b->packetCursor) / 16, 0, 0);
    b->packetCursor = s0;
}

extern u32 D_00551BD0;
void func_002B64B0(void *, void *, void *, float);
s32 op_point_get_line_circle(void *, void *, float, float, float, float, float, float, float);

void opp_dbg_draw_line_circle(ScriptThread *o, int poolAddress)
{

#define arg0 ((u8 *)o)
#define pool ((OpusPool *)poolAddress) /* DEBT(CAST): an integer argument keeps the cursor store before the endpoint loads */
    /* DEBT(REG): register layout of the original pinned */
    u8 *t = (u8 *)o->sub;
    s16 *pA8 = *(s16 **)(t + 0xA8);
    s16 idx2 = pA8[2];
    s16 idx3 = pA8[3];
    u8 *tg[3];
    u8 *t390;
    u8 *t3;
    void *loc;
    u8 *s0;
    u_long128 c;
    float ang;
    u8 *p100;
    u8 *pt;
    register int i __asm__("$17");
    int n;
    register int col __asm__("$23");

    tg[0] = (u8 *)opus_no_get(pool, (struct ScriptSub *)t, pA8[1]);
    {
        /* DEBT(REG): second argument register loaded first */
        u8 *a1 = t;
        int a2;
        __asm__ volatile("" : "+r"(a1));
        a2 = idx2;
        tg[1] = (u8 *)opus_no_get(pool, (struct ScriptSub *)a1, a2);
    }
    {
        u8 *a1 = t;
        int a2;
        u8 *r;
        __asm__ volatile("" : "+r"(a1));
        a2 = idx3;
        r = (u8 *)opus_no_get(pool, (struct ScriptSub *)a1, a2);
        a1 = t;
        t3 = r;
        loc = opus_local_get(arg0, a1);
    }
    func_002B56D8(arg0, arg0 + 0x2C0, loc);
    s0 = pool->packetCursor;
    *(u64 *)(s0 + 0x10) = 0x5024C00000008001ULL;
    *(u64 *)(s0 + 0x18) = 0x4141EULL;
    *(s8 *)(s0 + 0x20) = -0x78;
    ((OppPacketWord *)(s0 + 0x28))->q = 0x42ULL;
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
    func_002B2AD8(pool->packetCursor, (s32)(s0 - pool->packetCursor) / 16, 0, 0);
    {
        /* DEBT(FAKE)/DEBT(ORDER): the high half of &D_00551BD0 is loaded before the store and reused by both reads */
        u32 *hi;
        u32 dv;
        float four;
        float tf;
        MIPS_LUI_HI(hi, D_00551BD0);
        pool->packetCursor = s0;
        MIPS_ASM_LW(dv, %%lo(D_00551BD0), hi);
        tf = (float)dv;
        MIPS_ASM_LW(dv, %%lo(D_00551BD0), hi);
        four = 4.0f;
        dv &= 0x1F;
        ang = tf * four;
        __asm__ volatile("" : "+f"(ang));
        {
            /* DEBT(FAKE): the original computes this blink condition and then uses the same colour either way */
            int blink = (s32)dv < 0x10;
            __asm__("" : : "r"(blink));
        }
    }
    s0 = pool->packetCursor;
    {
        /* DEBT(REG)/DEBT(ORDER): loop set-up in the original's registers and order */
        register u8 *a __asm__("$4") = arg0 + 0x110;
        u64 k;
        u64 k2;
        float sc;
        float step;
        tg[2] = a;
        k = 0x4003400000008040ULL;
        *(u64 *)(s0 + 0x10) = k;
        k2 = 0x441EULL;
        sc = 0.0625f;
        t390 = t3 + 0x90;
        pt = *(u8 *volatile *)&tg[2];
        p100 = arg0 + 0x100;
        __asm__ volatile("" : "+r"(p100));
        *(u64 *)(s0 + 0x18) = k2;
        col = 0x40;
        step = 64.0f;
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
                u8 *x0 = pt;
                u8 *x1 = t390;
                u8 *x2 = p100;
                func_002B64B0(x0, x1, x2, ang);
            }
            __asm__ volatile("");
            i--;
            func_002B37A8();
            {
                s32 kk;
                u64 kq;
                u8 *x0;
                u8 *x1;
                u8 *x2;
                kk = -0x78;
                s0[0x34] = 0;
                *(s8 *)(s0 + 0x0) = kk;
                x0 = s0 + 0x20;
                __asm__ volatile("" : "+r"(x0));
                kq = 0x42;
                __asm__ volatile("" : "+r"(kq));
                s0[0x14] = col;
                __asm__ volatile("");
                *(u64 *)(s0 + 0x8) = kq;
                x1 = arg0;
                __asm__ volatile("" : "+r"(x1));
                kk = -0x80;
                s0[0x18] = col;
                *(s8 *)(s0 + 0x10) = kk;
                x2 = pt;
                __asm__ volatile("" : "+r"(x2));
                s0[0x1C] = col;
                func_002B58B0(x0, x1, x2);
            }
            *(u_long128 *)(s0 + 0x30) = *(u_long128 *)(s0 + 0x20);
            __asm__ volatile("");
            {
                s32 x;
                s32 y;
                s32 xm;
                s32 ym;
                x = *(s32 *)(s0 + 0x20);
                ang += step;
                y = *(s32 *)(s0 + 0x24);
                __asm__ volatile("" : "+r"(y));
                xm = x - 0x10;
                ym = y - 0x10;
                x += 0x10;
                y += 0x10;
                *(s32 *)(s0 + 0x30) = x;
                *(s32 *)(s0 + 0x20) = xm;
                *(s32 *)(s0 + 0x34) = y;
                *(s32 *)(s0 + 0x24) = ym;
            }
            s0 += 0x40;
        } while (i >= 0);
    }
    func_002B2AD8(pool->packetCursor, (s32)(s0 - pool->packetCursor) / 16, 0, 0);
    pt = p100;
    __asm__ volatile("" : "+r"(pt) : "r"(t390)); /* DEBT(REG): also keeps t390 allocated behind `b` ($22) */
    {
        /* DEBT(REG)/DEBT(ORDER): argument preparation order of the original */
        u8 *a1 = *(u8 *volatile *)&tg[2];
        register u8 *a0 __asm__("$4");
        u8 *g;
        float f0v;
        float f12v;
        float f13v;
        float f14v;
        float f15v;
        float f16v;
        float f17v;
        float f18v;
        a0 = p100;
        pool->packetCursor = s0;
        f0v = *(float *)(t3 + 0x3C);
        g = tg[0];
        f14v = 0.0625f;
        f16v = *(float *)(g + 0x98);
        g = tg[1];
        f14v = f0v * f14v;
        f13v = *(float *)(t3 + 0x98);
        f18v = *(float *)(g + 0x98);
        g = tg[0];
        f12v = *(float *)(t3 + 0x90);
        f15v = *(float *)(g + 0x90);
        g = tg[1];
        f17v = *(float *)(g + 0x90);
        n = op_point_get_line_circle(a0, a1, f12v, f13v, f14v, f15v, f16v, f17v, f18v);
    }
    s0 = pool->packetCursor;
    *(u64 *)(s0 + 0x10) = (u64)(n | 0x8000) | 0x4003400000000000ULL;
    *(u64 *)(s0 + 0x18) = 0x441EULL;
    s0 += 0x20;
    if (n > 0) {
        /* DEBT(REG)/DEBT(ORDER): second loop in the original's registers and order */
        u64 k42;
        register s32 m80 __asm__("$23");
        s32 m10;
        k42 = 0x42ULL;
        m80 = -0x80;
        m10 = -0x10;
        i = n;
        do {
            {
                register s32 m78 __asm__("$4") = -0x78;
                s0[0x34] = 0;
                *(s8 *)(s0 + 0x0) = m78;
            }
            {
                u8 *x1 = arg0;
                u8 *x0;
                u8 *x2;
                *(u64 *)(s0 + 0x8) = k42;
                x0 = s0 + 0x20;
                *(s8 *)(s0 + 0x10) = m80;
                x2 = pt;
                *(s8 *)(s0 + 0x14) = m80;
                *(s8 *)(s0 + 0x18) = m10;
                *(s8 *)(s0 + 0x1C) = m10;
                func_002B58B0(x0, x1, x2);
            }
            *(u_long128 *)(s0 + 0x30) = *(u_long128 *)(s0 + 0x20);
            __asm__ volatile("");
            {
                s32 x;
                s32 y;
                s32 xm;
                s32 ym;
                x = *(s32 *)(s0 + 0x20);
                pt += 0x10;
                y = *(s32 *)(s0 + 0x24);
                i--;
                xm = x - 0x40;
                ym = y - 0x40;
                x += 0x40;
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
        func_002B2AD8(pool->packetCursor, (s32)(s0 - pool->packetCursor) / 16, 0, 0);
        pool->packetCursor = s0;
    }
#undef pool
#undef arg0
}


#include "vu0.h"

extern u8 owu_chr_drawoff_back[];
void func_002B5348(void *, void *, void *, void *);

void func_002AFDC0(ScriptThread *o, OpusPool *b)
{
    u8 *arg0 = (u8 *)o;
    u8 *t = (u8 *)o->sub;
    u8 *p80;
    u8 *pC0;
    float sc;
    s8 *mode;
    u8 *d;
    u32 v0;
    u32 v1;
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
        VU0_FTOI0_CLAMP255_SB(d, 0x1B, t, 0x3C);
        break;
    case 3:
        VU0_FTOI0_SHL16_SW(d, 0x10, t, 0x3C);
        break;
    case 4:
        VU0_FTOI0_SHL16_SW(d, 0x14, t, 0x3C);
        break;
    }
    switch (mode[1]) {
    case 1:
        sc = *(float *)(t + 0x4C);
        break;
    case 2:
        VU0_FTOI0_CLAMP255_SB(d, 0x1B, t, 0x4C);
        break;
    case 3:
        VU0_FTOI0_SHL16_SW(d, 0x10, t, 0x4C);
        break;
    case 4:
        VU0_FTOI0_SHL16_SW(d, 0x14, t, 0x4C);
        break;
    }
    p80 = arg0 + 0x80;
    *(u16 *)(arg0 + 0x8) = *(u16 *)(t + 0xC2);
    pC0 = arg0 + 0xC0;
    *(u32 *)(arg0 + 0x0) = *(u16 *)(t + 0xC0);
    *(u32 *)(arg0 + 0xC) = *(u32 *)(t + 0xD0);
    op_unit_m_scale(p80, sc * (1.0f / 2097152.0f));
    func_002B5348(p80, p80, t + 0x30, t + 0x90);
    a1 = opus_local_get(arg0, t);
    __asm__ volatile("" : "+r"(a1));
    func_002B56D8(p80, a1, p80);
    func_002B56D8(pC0, arg0 + 0x2C0, p80);
    /* DEBT(ORDER): empty asm statements keep the store order */
    v1 = b->slots.w28;
    a1 = arg0;
    __asm__ volatile("" : "+r"(a1), "+r"(v1) : : "memory");
    *(u32 *)(arg0 + 0x1C) = 0;
    __asm__ volatile("" : : : "memory");
    *(u32 *)(arg0 + 0x4) = v1;
    v0 = *(u32 *)(t + 0xC4);
    __asm__ volatile("" : "+r"(v0) : : "memory");
    v1 = (u32)b->packetCursor;
    *(u32 *)(arg0 + 0x40) = v0;
    *(u8 **)(arg0 + 0x20) = pC0;
    *(u8 **)(arg0 + 0x30) = p80;
    __asm__ volatile("" : : : "memory");
    *(u32 *)(arg0 + 0x34) = v1;
    *(u64 *)(arg0 + 0x38) = 0;
    __asm__ volatile("" : : : "memory");
    *(u32 *)(arg0 + 0x44) = 0;
    b->packetCursor = (u8 *)op1_md_draw(*(s32 *)(t + 0xE0), (OpMdDrawReq *)a1);
}


#include "vu0.h"

void func_002B5348(void *, void *, void *, void *);
void func_002B58B0(void *, void *, void *);
void func_002B2AD8(void *, s32, s32, s32);
void func_002B56D8(void *a, void *b, void *c);

void opp_md_point4(void *arg0, OpusPool *arg1)
{
    ScriptThread *o = arg0;
    void *p80 = o->m80;
    void *pC0 = o->mC0;
    ScriptSub *t = o->sub;
    s16 *pA8 = t->a8.drawArgs;
    s16 *pA8_1 = pA8 + 1;
    register float sc __asm__("$f0") = t->f3C; /* DEBT(REG): keep the scale in f0 until multiplication. */
    OpMdDrawReq *p100;
    s32 ret;

    __asm__ volatile("" : "+f"(sc)); /* DEBT(ORDER): load the scale before the vector copy. */
    *(u_long128 *)o->result.v00 = *(u_long128 *)(t->v30);
    __asm__ volatile("" ::: "memory"); /* DEBT(ORDER): finish the quadword copy before zeroing the first component. */
    o->result.words[0] = 0;
    p100 = &o->scratch.draw;
    op_unit_m_scale(p80, sc * (1.0f / 2097152.0f));
    func_002B5348(p80, p80, t->v30, t->pos);
    func_002B56D8(pC0, opus_local_get(arg0, t), p80);
    func_002B56D8(pC0, o->m2C0, pC0);
    ret = (s32)func_002B0178(p100, arg0, arg1, t, pA8[1]);
    o->scratch.draw.flags |= 0x40;
    func_002B0400(p100, arg0, arg1, t, pA8_1);
    arg1->packetCursor = (u8 *)op1_md_draw(ret, p100);
}

void *func_002B0178(OpMdDrawReq *d, ScriptThread *arg1, OpusPool *p2, ScriptSub *p3, s32 arg4)
{
    ScriptThread *p1 = arg1;
    u32 c80 = 0x80;
    void *pC0 = p1->mC0;
    register void *p40 __asm__("$9") = p1->m40; /* DEBT(REG): keep light positions in t1 */
    register void *p80 __asm__("$7") = p1->m80; /* DEBT(REG): retain the local matrix in a3 */
    register u32 v0 __asm__("$2"); /* DEBT(REG): alternate colour and packet loads through v0 */
    register u32 v1 __asm__("$3"); /* DEBT(REG): pair draw flags and ID loads in v1 */

    __asm__("" : "+r"(pC0) : "r"(c80)); /* DEBT(ORDER): prepare the matrix after the level constant */
    v0 = p3->data.draw.color.word;
    /* DEBT(ORDER): clear the extra colour before copying the script colour. */
    *(volatile u32 *)&d->x1C = 0;
    *(volatile u32 *)&d->color.packed = v0;
    *(volatile u64 *)&d->uv.packed = 0;
    v0 = p2->slots.w28;
    v1 = p3->data.draw.flags;
    *(volatile u8 *)&d->lightLevel = c80;
    *(volatile u8 *)&d->baseLevel = c80;
    *(volatile u32 *)&d->x04 = v0;
    *(volatile u32 *)&d->flags = v1;
    v0 = (u32)p2->packetCursor;
    v1 = *(volatile u16 *)&p3->data.draw.hC2;
    *(volatile u32 *)&d->packet = v0;
    *(volatile u16 *)&d->drawId = v1;
    __asm__ volatile("" : : : "memory"); /* DEBT(ORDER): finish the ID before writing matrices */
    *(volatile void **)&d->lightPositions = (Vec4 *)p40;
    *(volatile void **)&d->localMatrix = p80;
    *(volatile void **)&d->matrix = pC0;
    d->x44 = 0;
    d->x0C.word = 0;
    d->x40 = 0;
    OP_MD_CLEAR_POINTS(d);
    __asm__ volatile("" : : : "memory"); /* DEBT(ORDER): write light colours after the point reset */
    d->lightColors = (Vec4 *)p1;
    if (arg4 >= 0) {
        return op_oef2_a_get((struct Oef2Hdr *)p2->res[p3->b1E], 4, arg4);
    }
    return 0;
}

void func_002B0228(void *arg0, void *arg1, void *arg2, void *arg3, void *arg4)
{
    /* DEBT(REG): same register layout idiom as func_002B0400 (the original is one asm block with these operands) */
    void *fp = arg1;
    register void *s7 __asm__("$23") = arg2;
    register void *s6 __asm__("$22") = arg0;
    register void *s5 __asm__("$21") = arg3;
    s16 *p = (s16 *)arg4 + 1;
    u8 *s0 = *(u8 **)((u8 *)s6 + 0x24);
    register u8 *s1 __asm__("$17") = *(u8 **)((u8 *)s6 + 0x28);
    u32 s2;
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
            /* DEBT(REG): keep the selected target in a0 for the following vector operations. */
            register u8 *t __asm__("$4") = (u8 *)opus_no_get(s7, (struct ScriptSub *)s5, *p);
            u32 v0;
            u_long128 q;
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
        s32 c80 = 0x80;
        s32 cm1 = -1;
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
    void *s5 = arg3;
    u8 *s0 = *(u8 **)((u8 *)s6 + 0x24);
    register u8 *s1 __asm__("$17") = *(u8 **)((u8 *)s6 + 0x28);
    u32 s2;
    u32 fp;
    s16 *p = (s16 *)arg4 + 1;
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
            /* DEBT(REG): keep the selected target in a0 for the following vector operations. */
            register u8 *t __asm__("$4") = (u8 *)opus_no_get(s7, (struct ScriptSub *)s5, *p);
            u32 v0;
            u_long128 q;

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
        s32 c80 = 0x80;
        s32 cm1 = -1;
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

void opp_gline(void *arg0, OpusPool *arg1)
{
    u8 *s1 = *(u8 **)((u8 *)arg0 + 0x220);
    u8 *s4 = (u8 *)opus_no_get(arg1, (struct ScriptSub *)s1, *(s16 *)(s1 + 0xA8));
    u8 *s0 = arg1->packetCursor;
    void *loc = opus_local_get(arg0, s1);
    u_long128 c;

    func_002B56D8(arg0, (u8 *)arg0 + 0x2C0, loc);
    *(u64 *)(s0 + 0x10) = 0x5024C00000008001ULL;
    *(u64 *)(s0 + 0x18) = 0x4141EULL;
    s0[0x20] = s1[0xC2];
    {
        u8 c3 = s1[0xC3];
        ((OppPacketWord *)(s0 + 0x28))->q = 0x42ULL;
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
    func_002B2AD8(arg1->packetCursor, (s32)(s0 - arg1->packetCursor) / 16, 0, 0);
    arg1->packetCursor = s0;
}

void opus_rt_m_chara(void *dst, int id, float scale, void *a2, void *a3, int live);

void func_002B06B0(ScriptThread *thread) {
    MdcHdr *model;
    ScriptSub *sub;
    OpMdDrawReq *draw;
    OpusPool *pool;
    void *transform;
    void *actorMatrix;
    void *cameraMatrix;

    actorMatrix = thread->m80;
    sub = thread->sub;
    transform = thread->mC0;
    cameraMatrix = thread->m2C0;
    draw = &thread->scratch.draw;
    opus_rt_m_chara(actorMatrix, sub->b18, sub->f3C, sub->v30, sub->pos, thread->b21E);
    pool = &thread->pool;
    func_002B56D8(transform, opus_local_get(thread, sub), actorMatrix);
    func_002B56D8(transform, cameraMatrix, transform);
    rcefChrDraw(draw, thread, pool, sub, -1);
    model = rcefChrDraw(draw, thread, pool, sub, sub->a8.h);
    draw->baseLevel = 0x80;
    draw->lightLevel = 0;
    pool->packetCursor = op1_mdc_draw(model, draw, actorMatrix, thread->localMatrix, cameraMatrix);
}

void _opp_func_002B0BF0(void *, void *, void *, void *, void *) __asm__("func_002B0BF0");
void _opp_func_002B0DC8(void *, void *, void *, void *, void *) __asm__("func_002B0DC8");

/* DEBT(ORDER): barriers keep lw/lq/sq/sw before opus_rt_m_chara */
void opp_mdc_parallel4(void *arg0, OpusPool *arg1)
{
    ScriptThread *o = arg0;
    void *p80 = o->m80;
    void *pC0 = o->mC0;
    OpMdDrawReq *p100 = &o->scratch.draw;
    ScriptSub *t = o->sub;
    register s16 *pA8 __asm__("$22") = t->a8.drawArgs; /* DEBT(REG): retain draw arguments in s6 across matrix calls. */
    MdcHdr *ret;

    __asm__ volatile("" : "+r"(pA8), "+r"(pC0), "+r"(p100)); /* DEBT(ORDER): retain command, matrix and request pointers across the vector copy */
    *(u_long128 *)o->result.v00 = *(u_long128 *)(t->v30);
    __asm__ volatile("" ::: "memory"); /* DEBT(ORDER): finish the vector copy before clearing its first word */
    o->result.words[0] = 0;
    opus_rt_m_chara(p80, t->b18, t->f3C, arg0, t->pos, o->b21E);
    func_002B56D8(pC0, opus_local_get(arg0, t), p80);
    func_002B56D8(pC0, o->m2C0, pC0);
    ret = rcefChrDraw(p100, o, arg1, t, *pA8);
    _opp_func_002B0BF0(p100, arg0, arg1, t, pA8);
    arg1->packetCursor = op1_mdc_draw(ret, p100, p80, o->localMatrix, o->m2C0);
}

/* DEBT(ORDER): barriers keep lw/lq/sq/sw before opus_rt_m_chara */
void opp_mdc_point4(void *arg0, OpusPool *arg1)
{
    ScriptThread *o = arg0;
    void *p80 = o->m80;
    void *pC0 = o->mC0;
    OpMdDrawReq *p100 = &o->scratch.draw;
    ScriptSub *t = o->sub;
    register s16 *pA8 __asm__("$22") = t->a8.drawArgs; /* DEBT(REG): retain draw arguments in s6 across matrix calls. */
    MdcHdr *ret;

    __asm__ volatile("" : "+r"(pA8), "+r"(pC0), "+r"(p100)); /* DEBT(ORDER): retain command, matrix and request pointers across the vector copy */
    *(u_long128 *)o->result.v00 = *(u_long128 *)(t->v30);
    __asm__ volatile("" ::: "memory"); /* DEBT(ORDER): finish the vector copy before clearing its first word */
    o->result.words[0] = 0;
    opus_rt_m_chara(p80, t->b18, t->f3C, arg0, t->pos, o->b21E);
    func_002B56D8(pC0, opus_local_get(arg0, t), p80);
    func_002B56D8(pC0, o->m2C0, pC0);
    ret = rcefChrDraw(p100, o, arg1, t, *pA8);
    o->scratch.draw.flags |= 0x40;
    _opp_func_002B0DC8(p100, arg0, arg1, t, pA8);
    arg1->packetCursor = op1_mdc_draw(ret, p100, p80, o->localMatrix, o->m2C0);
}

void *rcefChrDraw(OpMdDrawReq *a0, ScriptThread *a1, OpusPool *a2, ScriptSub *a3, s32 a4)
{
    u32 v0;
    register u32 c80 __asm__("$10"); /* DEBT(REG): share t2 across both level stores */
    ScriptThread *r_a1;
    register void *pC0 __asm__("$13"); /* DEBT(REG): retain the matrix in t5 */
    register void *p40 __asm__("$11"); /* DEBT(REG): keep light positions in t3 */
    register u32 v1 __asm__("$3"); /* DEBT(REG): reuse v1 for colour and draw ID */
    register void *p80 __asm__("$12"); /* DEBT(REG): retain the local matrix in t4 */
    register u32 v6 __asm__("$6"); /* DEBT(REG): reuse a2 for draw parameters */
    register s32 neg1 __asm__("$5"); /* DEBT(REG): prepare the texture index in a1 */
    void *hd;

    v0 = 0x808080;
    c80 = 0x80;
    r_a1 = a1;
    pC0 = r_a1->mC0;
    p40 = r_a1->m40;
    v1 = a3->data.draw.color.word;
    p80 = r_a1->m80;
    a0->color.packed = v0;
    a0->x1C = v1;
    ((u8 *)&a0->x1C)[3] = 0;
    neg1 = -1;
    v0 = a3->data.draw.color.channel[3];
    a0->uv.packed = 0;
    *(volatile u8 *)&a0->color.channel[3] = v0;
    v0 = a3->data.draw.flags;
    *(volatile u32 *)&a0->x0C.word = 0;
    a0->flags = v0;
    v1 = a2->slots.w28;
    v6 = *(u32 *)&a3->data.draw.params;
    *(volatile u8 *)&a0->lightLevel = c80;
    a0->baseLevel = c80;
    a0->x04 = v1;
    v1 = a3->data.draw.hC2;
    v0 = (u32)a2->packetCursor;
    a0->x40 = v6;
    *(volatile u32 *)&a0->packet = v0;
    a0->drawId = v1;
    __asm__("" : "+r"(a0)); /* DEBT(ORDER): finish scalar fields before matrix pointers */
    *(volatile void **)&a0->lightPositions = (Vec4 *)p40;
    *(volatile void **)&a0->localMatrix = p80;
    *(volatile void **)&a0->matrix = pC0;
    a0->x44 = 0;
    OP_MD_CLEAR_POINTS(a0);
    __asm__("" : "+r"(a0)); /* DEBT(ORDER): clear point data before light colours */
    *(volatile void **)&a0->lightColors = r_a1;
    hd = (void *)owu_chr_hd[a3->b18];
    Ch_TextureLoadImage(hd, neg1);
    func_0010D4D8(hd, -1);
    if (a4 != -1) {
        return (void *)op_oef2_a_get((struct Oef2Hdr *)a2->res[a3->b1E], 4, a4);
    }
    return 0;
}

void *opps_mdc_init_notc(OpMdDrawReq *a0, ScriptThread *a1, OpusPool *a2, ScriptSub *a3, int a4)
{
    ScriptSub *r_a3 = a3;
    u32 c808080;
    OpusPool *r_a2;
    u32 v3;
    register u32 c80 __asm__("$7"); /* DEBT(REG): reuse a3 for both levels */
    register void *pC0 __asm__("$11"); /* DEBT(REG): retain the matrix in t3 */
    register void *p40 __asm__("$9"); /* DEBT(REG): keep light positions in t1 */
    register void *p80 __asm__("$10"); /* DEBT(REG): retain the local matrix in t2 */
    int r_a4;
    register int neg1 __asm__("$8"); /* DEBT(REG): compare the resource index against t0 */
    register u32 v6 __asm__("$6"); /* DEBT(REG): reuse a2 for draw parameters */

    c808080 = 0x808080;
    r_a2 = a2;
    v3 = r_a3->data.draw.color.word;
    c80 = 0x80;
    a0->color.packed = c808080;
    pC0 = a1->mC0;
    a0->x1C = v3;
    p40 = a1->m40;
    ((u8 *)&a0->x1C)[3] = 0;
    p80 = a1->m80;
    r_a4 = a4;
    v3 = r_a3->data.draw.color.channel[3];
    __asm__ volatile("" : "+r"(r_a4), "+r"(v3)); /* DEBT(ORDER): load alpha before preparing the sentinel */
    neg1 = -1;
    a0->uv.packed = 0;
    __asm__ volatile("" : : : "memory"); /* DEBT(ORDER): clear UV before storing alpha */
    a0->color.channel[3] = v3;
    c808080 = r_a3->data.draw.flags;
    a0->x0C.word = 0;
    __asm__ volatile("" : : : "memory"); /* DEBT(ORDER): clear parameters before flags */
    a0->flags = c808080;
    v3 = r_a2->slots.w28;
    v6 = r_a3->data.draw.params.word;
    a0->lightLevel = c80;
    __asm__ volatile("" : : : "memory"); /* DEBT(ORDER): write light level before the pool word */
    a0->x04 = v3;
    a0->baseLevel = c80;
    a0->x40 = v6;
    c808080 = *(u32 *)&r_a2->packetCursor;
    __asm__ volatile("" : "+r"(c808080) : : "memory"); /* DEBT(ORDER): load the packet before the draw ID */
    v3 = r_a3->data.draw.hC2;
    a0->packet = (u8 *)c808080;
    a0->drawId = v3;
    a0->lightPositions = (Vec4 *)p40;
    a0->localMatrix = p80;
    a0->matrix = pC0;
    a0->x44 = 0;
    OP_MD_CLEAR_POINTS(a0);
    __asm__ volatile("" : : : "memory"); /* DEBT(ORDER): clear point data before light colours */
    a0->lightColors = (Vec4 *)a1;
    if (r_a4 != neg1) {
        register u8 *p2 __asm__("$2") = (u8 *)r_a2 + (r_a3->b1E << 2); /* DEBT(REG): form the resource table address in v0 */
        __asm__("" : "+r"(p2)); /* DEBT(ORDER): index the pool before adding the resource offset */
        return (void *)op_oef2_a_get((struct Oef2Hdr *)(*(s32 *)(p2 + 0x60)), 4, r_a4);
    }
    return 0;
}

void func_002B0BF0(void *arg0, void *arg1, void *arg2, void *arg3, void *arg4)
{
    /* DEBT(REG): same as func_002B0228 (the original is one asm block with these operands) */
    void *fp = arg1;
    register void *s7 __asm__("$23") = arg2;
    register void *s6 __asm__("$22") = arg0;
    register void *s5 __asm__("$21") = arg3;
    s16 *p = (s16 *)arg4 + 1;
    u8 *s0 = *(u8 **)((u8 *)s6 + 0x24);
    register u8 *s1 __asm__("$17") = *(u8 **)((u8 *)s6 + 0x28);
    u32 s2;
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
            /* DEBT(REG): keep the selected target in a0 for the following vector operations. */
            register u8 *t __asm__("$4") = (u8 *)opus_no_get(s7, (struct ScriptSub *)s5, *p);
            u32 v0;
            u_long128 q;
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
        s32 c80 = 0x80;
        s32 cm1 = -1;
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
    void *s6 = arg0;
    void *s5 = arg3;
    u8 *s0 = *(u8 **)((u8 *)s6 + 0x24);
    register u8 *s1 __asm__("$17") = *(u8 **)((u8 *)s6 + 0x28);
    u32 s2;
    u32 fp;
    s16 *p = (s16 *)arg4 + 1;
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
            u8 *t = (u8 *)opus_no_get(s7, (struct ScriptSub *)s5, *p);
            u32 v0;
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
        s32 c80 = 0x80;
        s32 cm1 = -1;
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

struct ShadowEntList;
u8 *func_002A88F8(struct ShadowEntList *l, s32 prog, u8 *pkt_arg, u32 col0, u32 col1, s16 alpha_mode);

void opp_weapon_shadow(ScriptThread *o, OpusPool *b)
{
    u8 *t = (u8 *)o->sub;
    u8 *packet = b->packetCursor;
    int v = *(int *)(t + 0x44);

    VU0_QMTC2_NI(31, v);
    VU0_OP("vftoi0.xyzw $vf31, $vf31");
    VU0_QMFC2_NI(v, 31);
    b->packetCursor = func_002A88F8((struct ShadowEntList *)(*(int *)(t + 0xBC)), v, packet, *(int *)(t + 0xC8), *(int *)(t + 0xA8), *(s16 *)(t + 0xC2));
}

void opp_et_ovl(void) {
}
