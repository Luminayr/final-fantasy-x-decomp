/* tu_311 0x28d740-0x28fdd8: low; unk_28D740 (config/tu_map.tsv) */
/* Module guess: event-script VM / field-event runtime (no __FILE__ string found for this range). */
#include "common.h"
#include "vu0.h"
#include "ffx/w9.h"
#include "ffx/q6.h"
#include "ffx/t6.h"
#include "ffx/r6.h" /* needed by t6.h (R6Fvec) */
#include "ffx/u4.h"
#include "ffx/v6.h"

void func_0028D740(char *base, ScriptCtx *ctx) {
    Wkw0w4w8 *w = SLOT_WORK(Wkw0w4w8, base, ctx, 0);

    w->w0 = 0;
    w->w4 = 0;
    w->w8 = 0;
}

void func_0028D760(T6_SWorkMtx *base, void *msg, ScriptCtx *ctx)
{
    void *dst = SLOT_WORK(void, base, ctx, 1);

    func_002DCE38(base->b, D_006A39B0, base->a);
    func_002DD0C0(dst, base->b);
    func_002DCE38(base->b, D_006A3A70, base->b);
}

void func_0028D7D0(T6_SWorkMtx *base, void *msg, ScriptCtx *ctx)
{
    T6_ColMgr *mgr = ppvMng;
    void *dst = SLOT_WORK(void, base, ctx, 1);

    func_002DD068(base->b[0], base->a[0], mgr->m60[0]);
    func_002DD068(base->b[1], base->a[1], mgr->m60[1]);
    func_002DD068(base->b[2], base->a[2], mgr->m60[2]);
    func_002DCE08(base->b[3], D_006A39B0, base->a[3]);
    func_002DD0C0(dst, base->b);
    func_002DCE38(base->b, D_006A3A70, base->b);
}

void func_0028D888(T6_SWorkMtx *base, void *msg, ScriptCtx *ctx)
{
    s32 *slot = ctx->info->slot;
    float *pos = (float *)((char *)base + (slot[0] + 0xA0));
    float *rot = (float *)((char *)base + (slot[1] + 0xA0));
    float *scl = (float *)((char *)base + (slot[2] + 0xA0));
    float *m = (float *)((char *)base + (slot[3] + 0xA0));
    float *r1;
    float *r2;

    func_0026C5A8(m, rot);
    VU0_QMTC2_NI(9, scl[0]);
    VU0_LQC2(10, 0, m);
    VU0_OP("vmulx.xyz $vf10, $vf10, $vf9x");
    VU0_SQC2(10, 0, m);
    r1 = m + 4;
    VU0_QMTC2_NI(9, scl[1]);
    VU0_LQC2(10, 0, r1);
    VU0_OP("vmulx.xyz $vf10, $vf10, $vf9x");
    VU0_SQC2(10, 0, r1);
    r2 = m + 8;
    VU0_QMTC2_NI(9, scl[2]);
    VU0_LQC2(10, 0, r2);
    VU0_OP("vmulx.xyz $vf10, $vf10, $vf9x");
    VU0_SQC2(10, 0, r2);
    m[12] = pos[0];
    m[13] = pos[1];
    m[14] = pos[2];
    func_002DD128(base->a);
    base->a[0][0] = scl[0];
    base->a[1][1] = scl[1];
    base->a[2][2] = scl[2];
    func_002DD0B0(base->a[3], m + 12);
}

void func_0028D990(T6_SWorkMtx *base, void *msg, ScriptCtx *ctx)
{
    T6_ColMgr *mgr = ppvMng;

    func_002DCE38(SLOT_WORK(void, base, ctx, 1), D_006A39B0, SLOT_WORK(void, base, ctx, 0));
    func_002DD068(base->b[0], base->a[0], mgr->m60[0]);
    func_002DD068(base->b[1], base->a[1], mgr->m60[1]);
    func_002DD068(base->b[2], base->a[2], mgr->m60[2]);
    func_002DCE08(base->b[3], D_006A39B0, base->a[3]);
    func_002DCE38(base->b, D_006A3A70, base->b);
}

void func_0028DA50(T6_SWorkMtx *base, void *msg, ScriptCtx *ctx)
{
    T6_ColMgr *mgr = ppvMng;
    T6_Row *dst = SLOT_WORK(T6_Row, base, ctx, 1);
    T6_Row *src = SLOT_WORK(T6_Row, base, ctx, 0);

    func_002DD068(dst[0], src[0], mgr->m60[0]);
    func_002DD068(dst[1], src[1], mgr->m60[1]);
    func_002DD068(dst[2], src[2], mgr->m60[2]);
    func_002DCE08(dst[3], D_006A39B0, src[3]);
    func_002DD068(base->b[0], base->a[0], mgr->m60[0]);
    func_002DD068(base->b[1], base->a[1], mgr->m60[1]);
    func_002DD068(base->b[2], base->a[2], mgr->m60[2]);
    func_002DCE08(base->b[3], D_006A39B0, base->a[3]);
    func_002DCE38(base->b, D_006A3A70, base->b);
}

extern Vec4 D_006A3B30[4];
extern Vec4 D_006A3B70[4];
extern u8 *op1_md_draw(void *, void *);
extern void func_002CBCC0(void *, void *, s32, u32);

typedef struct {
    /* 0x00 */ u32 flags;
    /* 0x04 */ s32 x04;
    /* 0x08 */ u16 x08;
    /* 0x0A */ u8 x0A;
    /* 0x0B */ u8 pad0B;
    /* 0x0C */ u32 x0C;
    /* 0x10 */ union {
        u64 d;
        struct { s32 a, b; } w;
    } x10;
    /* 0x18 */ u8 col[4];
    /* 0x1C */ u32 x1C;
    /* 0x20 */ void *x20;
    /* 0x24 */ void *x24;
    /* 0x28 */ void *x28;
    /* 0x2C */ void *x2C;
    /* 0x30 */ void *x30;
    /* 0x34 */ u8 *x34;
    /* 0x38 */ u32 x38;
    /* 0x3C */ u32 x3C;
    /* 0x40 */ u32 x40;
    /* 0x44 */ void *x44;
    /* 0x48 */ u32 x48;
    /* 0x4C */ u8 x4C;
    /* 0x4D */ u8 x4D;
    /* 0x4E */ u8 pad4E[0x1A];
} MdDrawParam28D;

#define PPP_MUL_COL(dst_p, src_p, mng_p) { \
        void *_s = (src_p); \
        void *_m = (mng_p); \
        void *_d = (dst_p); \
        __asm__ volatile("ld $8, 0(%0)" : : "r"(_s), "r"(_m), "r"(_d) : "$8", "memory"); \
        __asm__ volatile("ld $9, 0(%0)" : : "r"(_m), "r"(_s) : "$9", "memory"); \
        __asm__ volatile("pextlh $8, $0, $8" : : : "$8"); \
        __asm__ volatile("pextlh $9, $0, $9" : : : "$9"); \
        __asm__ volatile("pmulth $8, $8, $9" : : : "$8"); \
        __asm__ volatile("psrlw $8, $8, 19" : : : "$8"); \
        __asm__ volatile("ppach $8, $0, $8" : : : "$8"); \
        __asm__ volatile("ppacb $8, $0, $8" : : : "$8"); \
        __asm__ volatile("sw $8, 0(%0)" : : "r"(_d), "r"(_s), "r"(_m) : "memory"); \
    }

void func_0028DB58(u8 *base, u8 *param, ScriptCtx *ctx)
{
    MdDrawParam28D draw;
    u8 *mdl;

    if (*(u32 *)(param + 4) == 0xFFFF) {
        return;
    }
    PPP_MUL_COL(draw.col, base + (ctx->info->slot[0] + 0xA0), (u8 *)ppvMng + 0x70);
    if (draw.col[3] == 0) {
        return;
    }
    mdl = *(u8 **)(*(u8 **)((u8 *)D_006A3924 + 0x20) + (*(u32 *)(param + 4) << 5) + 0x1C);
    draw.flags = 0;
    if (param[8] & 2) {
        draw.flags = 4;
        if (!(*(u32 *)mdl & 1)) {
            draw.flags = 0xC;
        }
    } else {
        if (param[8] & 1) {
            draw.flags = 0x80;
        }
        if (!(*(u32 *)mdl & 1)) {
            draw.flags |= 8;
        }
    }
    if (param[8] == 4) {
        draw.flags = 8;
    }
    if (!(*(u32 *)mdl & 2)) {
        draw.flags |= 0x10;
    }
    draw.x08 = *(u16 *)(mdl + 0x16);
    draw.x0A = 0;
    draw.x1C = *(u32 *)((u8 *)ppvMng + 0x78);
    draw.x38 = *(u32 *)(base + 0x90);
    draw.x3C = *(u32 *)(base + 0x94);
    draw.x04 = D_00303550;
    draw.x0C = 0;
    draw.x10.d = 0;
    draw.x40 = 0;
    draw.x20 = draw.x44 = base + 0x50;
    draw.x24 = D_006A3B70;
    draw.x28 = D_006A3B30;
    draw.x2C = base + 0x10;
    draw.x34 = D_006A3BCC;
    D_006A3BCC = op1_md_draw(mdl, &draw);
}

void func_0028DD08(u8 *base, u8 *param, ScriptCtx *ctx)
{
    MdDrawParam28D draw;
    s16 *colSrc;
    u8 *mdl;

    if (*(u32 *)(param + 4) == 0xFFFF) {
        return;
    }
    colSrc = (s16 *)(base + (ctx->info->slot[0] + 0xA0));
    draw.col[3] = (colSrc[3] * *(u16 *)((u8 *)ppvMng + 0x76)) >> 19;
    PPP_MUL_COL(draw.col, colSrc, (u8 *)ppvMng + 0x70);
    if (draw.col[3] == 0) {
        return;
    }
    mdl = *(u8 **)(*(u8 **)((u8 *)D_006A3924 + 0x20) + (*(u32 *)(param + 4) << 5) + 0x1C);
    draw.flags = 0;
    if (param[0xA] & 2) {
        draw.flags = 4;
        if (!(*(u32 *)mdl & 1)) {
            draw.flags = 0xC;
        }
    } else {
        if (param[0xA] & 1) {
            draw.flags = 0x80;
        }
        if (!(*(u32 *)mdl & 1)) {
            draw.flags |= 8;
        }
    }
    if (!(*(u32 *)mdl & 2)) {
        draw.flags |= 0x10;
    }
    draw.x0A = 0;
    draw.x08 = *(u16 *)(param + 8);
    draw.x1C = *(u32 *)((u8 *)ppvMng + 0x78);
    draw.x38 = *(u32 *)(base + 0x90);
    draw.x3C = *(u32 *)(base + 0x94);
    draw.x04 = D_00303550;
    draw.x0C = 0;
    draw.x10.d = 0;
    draw.x40 = 0;
    draw.x20 = draw.x44 = base + 0x50;
    draw.x24 = D_006A3B70;
    draw.x28 = D_006A3B30;
    draw.x2C = base + 0x10;
    draw.x34 = D_006A3BCC;
    D_006A3BCC = op1_md_draw(mdl, &draw);
}

void func_0028DEB8(char *base, ScriptCtx *ctx)
{
    Wkf0f4f8fCf10f14 *w = SLOT_WORK(Wkf0f4f8fCf10f14, base, ctx, 2);

    w->f0 = w->f4 = w->f8 = w->fC = w->f10 = w->f14 = 0.0f;
}

void func_0028DEE8(u8 *base, u8 *param, ScriptCtx *ctx)
{
    MdDrawParam28D draw;
    float *work = (float *)(base + (ctx->info->slot[2] + 0xA0));
    u8 *mdl;

    if (D_006A3BC4 == 0) {
        work[1] += work[2];
        work[4] += work[5];
        work[0] += work[1];
        work[3] += work[4];
        if (*(s32 *)param == *(s32 *)(base + 0xC)) {
            work[0] += *(float *)(param + 0x8);
            work[1] += *(float *)(param + 0xC);
            work[2] += *(float *)(param + 0x10);
            work[3] += *(float *)(param + 0x14);
            work[4] += *(float *)(param + 0x18);
            work[5] += *(float *)(param + 0x1C);
        }
    }
    if (*(u32 *)(param + 4) == 0xFFFF) {
        return;
    }
    PPP_MUL_COL(draw.col, base + (ctx->info->slot[0] + 0xA0), (u8 *)ppvMng + 0x70);
    if (draw.col[3] == 0) {
        return;
    }
    mdl = *(u8 **)(*(u8 **)((u8 *)D_006A3924 + 0x20) + (*(u32 *)(param + 4) << 5) + 0x1C);
    draw.flags = 0;
    if (param[0x20] & 2) {
        draw.flags = 4;
        if (!(*(u32 *)mdl & 1)) {
            draw.flags = 0xC;
        }
    } else {
        if (param[0x20] & 1) {
            draw.flags = 0x80;
        }
        if (!(*(u32 *)mdl & 1)) {
            draw.flags |= 8;
        }
    }
    if (!(*(u32 *)mdl & 2)) {
        draw.flags |= 0x10;
    }
    draw.x08 = *(u16 *)(mdl + 0x16);
    draw.x0A = 0;
    draw.x1C = *(u32 *)((u8 *)ppvMng + 0x78);
    draw.x38 = *(u32 *)(base + 0x90);
    draw.x3C = *(u32 *)(base + 0x94);
    draw.x10.w.a = (s32)(work[0] * 65536.0f);
    draw.x10.w.b = (s32)(work[3] * 65536.0f);
    draw.x04 = D_00303550;
    draw.x0C = 0;
    draw.x40 = 0;
    draw.x20 = draw.x44 = base + 0x50;
    draw.x24 = D_006A3B70;
    draw.x28 = D_006A3B30;
    draw.x2C = base + 0x10;
    draw.x34 = D_006A3BCC;
    D_006A3BCC = op1_md_draw(mdl, &draw);
}

#define VU0_MUL_MAT4(m_ptr, src_m, dst_m) do { \
        VU0_LQC2(28, 0, (m_ptr)); \
        VU0_LQC2(29, 0x10, (m_ptr)); \
        VU0_LQC2(30, 0x20, (m_ptr)); \
        VU0_LQC2(31, 0x30, (m_ptr)); \
        VU0_LQC2(24, 0, (src_m)); \
        VU0_LQC2(25, 0x10, (src_m)); \
        VU0_LQC2(26, 0x20, (src_m)); \
        VU0_LQC2(27, 0x30, (src_m)); \
        VU0_OP("vmulax.xyzw ACC, $vf28, $vf24x"); \
        VU0_OP("vmadday.xyzw ACC, $vf29, $vf24y"); \
        VU0_OP("vmaddaz.xyzw ACC, $vf30, $vf24z"); \
        VU0_OP("vmaddw.xyzw $vf24, $vf31, $vf24w"); \
        VU0_OP("vmulax.xyzw ACC, $vf28, $vf25x"); \
        VU0_OP("vmadday.xyzw ACC, $vf29, $vf25y"); \
        VU0_OP("vmaddaz.xyzw ACC, $vf30, $vf25z"); \
        VU0_OP("vmaddw.xyzw $vf25, $vf31, $vf25w"); \
        VU0_OP("vmulax.xyzw ACC, $vf28, $vf26x"); \
        VU0_OP("vmadday.xyzw ACC, $vf29, $vf26y"); \
        VU0_OP("vmaddaz.xyzw ACC, $vf30, $vf26z"); \
        VU0_OP("vmaddw.xyzw $vf26, $vf31, $vf26w"); \
        VU0_OP("vmulax.xyzw ACC, $vf28, $vf27x"); \
        VU0_OP("vmadday.xyzw ACC, $vf29, $vf27y"); \
        VU0_OP("vmaddaz.xyzw ACC, $vf30, $vf27z"); \
        VU0_OP("vmaddw.xyzw $vf27, $vf31, $vf27w"); \
        VU0_SQC2(24, 0, (dst_m)); \
        VU0_SQC2(25, 0x10, (dst_m)); \
        VU0_SQC2(26, 0x20, (dst_m)); \
        VU0_SQC2(27, 0x30, (dst_m)); \
    } while (0)

void func_0028E148(u8 *base, u8 *param, ScriptCtx *ctx)
{
    Vec4 mat[4];
    register s32 slot0 __asm__("$2") = ctx->info->slot[0];
    register u8 *p20 __asm__("$6") = param + 0x20;
    register u8 *mng __asm__("$7") = (u8 *)ppvMng;
    register u8 *b10 __asm__("$5") = base + 0x10;
    register u8 *dst __asm__("$9") = base + (slot0 + 0xA0);

    __asm__ volatile("" : "+r"(p20), "+r"(b10), "+r"(dst));
    VU0_LQC2(9, 0, p20);
    VU0_LQC2(10, 0, b10);
    VU0_LQC2(11, 0x10, b10);
    VU0_LQC2(12, 0x20, b10);
    VU0_OP("vmulx.xyz $vf10, $vf10, $vf9x");
    VU0_OP("vmuly.xyz $vf11, $vf11, $vf9y");
    VU0_OP("vmulz.xyz $vf12, $vf12, $vf9z");
    VU0_SQC2(10, 0, mat);
    VU0_SQC2(11, 0x10, mat);
    VU0_SQC2(12, 0x20, mat);
    *(u_long128 *)&mat[3] = *(u_long128 *)(base + 0x40);

    switch (*(u8 *)(param + 0x30)) {
    case 0:
        {
            register u8 *p10 __asm__("$4") = param + 0x10;
            register Vec4 *m3 __asm__("$3") = &mat[3];
            __asm__ volatile("" : "+r"(p10), "+r"(m3));
            VU0_LQC2(10, 0, m3);
            VU0_LQC2(11, 0, p10);
            VU0_OP("vadd.xyzw $vf10, $vf10, $vf11");
            VU0_SQC2(10, 0, m3);
            VU0_MUL_MAT4(D_006A39B0, mat, mat);
        }
        break;
    case 1:
        {
            register u8 *p10 __asm__("$3");
            register Vec4 *m3 __asm__("$2");
            VU0_MUL_MAT4(D_006A39B0, mat, mat);
            p10 = param + 0x10;
            m3 = &mat[3];
            __asm__ volatile("" : "+r"(p10), "+r"(m3));
            VU0_LQC2(10, 0, m3);
            VU0_LQC2(11, 0, p10);
            VU0_OP("vadd.xyzw $vf10, $vf10, $vf11");
            VU0_SQC2(10, 0, m3);
        }
        break;
    case 2:
        {
            register u8 *p10 __asm__("$5");
            register u8 *mng60 __asm__("$4");
            register Vec4 *m3 __asm__("$3");
            VU0_MUL_MAT4(D_006A3930, mat, mat);
            p10 = param + 0x10;
            mng60 = mng + 0x60;
            m3 = &mat[3];
            __asm__ volatile("" : "+r"(p10), "+r"(mng60), "+r"(m3));
            VU0_LQC2(10, 0, p10);
            VU0_LQC2(11, 0, mng60);
            VU0_LQC2(12, 0, mng60);
            VU0_OP("vmul.xyz $vf10, $vf10, $vf11");
            VU0_OP("vadd.xyz $vf12, $vf12, $vf10");
            VU0_SQC2(12, 0, m3);
            VU0_MUL_MAT4(D_006A3970, mat, mat);
        }
        break;
    }

    VU0_MUL_MAT4(D_006A3A70, mat, dst);
}

void func_0028E4A0(u8 *base, u8 *param, ScriptCtx *ctx)
{
    Vec4 mat[4];
    Vec4 v;
    register s32 slot0 __asm__("$2") = ctx->info->slot[0];
    register u8 *mng60 __asm__("$6") = (u8 *)ppvMng + 0x60;
    register u8 *b10 __asm__("$3") = base + 0x10;
    register u8 *dst __asm__("$8") = base + (slot0 + 0xA0);
    register Vec4 *vp __asm__("$7");
    u8 *b40;
    u8 *p20;
    u8 *p10;
    void *m;
    Vec4 *m3;

    __asm__ volatile("" : "+r"(mng60), "+r"(b10), "+r"(dst));
    VU0_LQC2(9, 0, mng60);
    VU0_LQC2(10, 0, b10);
    VU0_LQC2(11, 0x10, b10);
    VU0_LQC2(12, 0x20, b10);
    VU0_OP("vmulx.xyz $vf10, $vf10, $vf9x");
    VU0_OP("vmuly.xyz $vf11, $vf11, $vf9y");
    VU0_OP("vmulz.xyz $vf12, $vf12, $vf9z");
    VU0_SQC2(10, 0, mat);
    VU0_SQC2(11, 0x10, mat);
    VU0_SQC2(12, 0x20, mat);

    vp = &v;
    __asm__ volatile("" : "+r"(vp));
    b40 = base + 0x40;
    p20 = param + 0x20;
    __asm__ volatile("" : "+r"(b40), "+r"(p20));
    VU0_LQC2(10, 0, b40);
    VU0_LQC2(11, 0, p20);
    VU0_OP("vmul.xyz $vf10, $vf10, $vf11");
    VU0_SQC2(10, 0, vp);

    switch (*(u8 *)(param + 0x30)) {
    case 0:
        {
            register void *m0 __asm__("$3");
            register Vec4 *m30 __asm__("$2");
            p10 = param + 0x10;
            __asm__ volatile("" : "+r"(p10));
            VU0_LQC2(10, 0, vp);
            VU0_LQC2(11, 0, p10);
            VU0_OP("vadd.xyzw $vf10, $vf10, $vf11");
            VU0_SQC2(10, 0, vp);

            m30 = &mat[3];
            m0 = D_006A39B0;
            __asm__ volatile("" : "+r"(m0), "+r"(m30));
            VU0_LQC2(27, 0, vp);
            VU0_LQC2(28, 0, m0);
            VU0_LQC2(29, 0x10, m0);
            VU0_LQC2(30, 0x20, m0);
            VU0_LQC2(31, 0x30, m0);
            VU0_OP("vmulax.xyzw ACC, $vf28, $vf27x");
            VU0_OP("vmadday.xyzw ACC, $vf29, $vf27y");
            VU0_OP("vmaddaz.xyzw ACC, $vf30, $vf27z");
            VU0_OP("vmaddw.xyzw $vf26, $vf31, $vf0w");
            VU0_SQC2(26, 0, m30);
        }
        break;
    case 1:
        {
            register u8 *p10_1 __asm__("$4");
            m = D_006A39B0;
            m3 = &mat[3];
            __asm__ volatile("" : "+r"(m), "+r"(m3));
            VU0_LQC2(27, 0, vp);
            VU0_LQC2(28, 0, m);
            VU0_LQC2(29, 0x10, m);
            VU0_LQC2(30, 0x20, m);
            VU0_LQC2(31, 0x30, m);
            VU0_OP("vmulax.xyzw ACC, $vf28, $vf27x");
            VU0_OP("vmadday.xyzw ACC, $vf29, $vf27y");
            VU0_OP("vmaddaz.xyzw ACC, $vf30, $vf27z");
            VU0_OP("vmaddw.xyzw $vf26, $vf31, $vf0w");
            VU0_SQC2(26, 0, m3);

            p10_1 = param + 0x10;
            __asm__ volatile("" : "+r"(p10_1));
            VU0_LQC2(10, 0, m3);
            VU0_LQC2(11, 0, p10_1);
            VU0_OP("vadd.xyzw $vf10, $vf10, $vf11");
            VU0_SQC2(10, 0, m3);
        }
        break;
    case 2:
        {
            register Vec4 *m3_2 __asm__("$4");
            register u8 *p10_2 __asm__("$3");
            m = D_006A3930;
            m3_2 = &mat[3];
            __asm__ volatile("" : "+r"(m), "+r"(m3_2));
            VU0_LQC2(27, 0, vp);
            VU0_LQC2(28, 0, m);
            VU0_LQC2(29, 0x10, m);
            VU0_LQC2(30, 0x20, m);
            VU0_LQC2(31, 0x30, m);
            VU0_OP("vmulax.xyzw ACC, $vf28, $vf27x");
            VU0_OP("vmadday.xyzw ACC, $vf29, $vf27y");
            VU0_OP("vmaddaz.xyzw ACC, $vf30, $vf27z");
            VU0_OP("vmaddw.xyzw $vf26, $vf31, $vf0w");
            VU0_SQC2(26, 0, m3_2);

            p10_2 = param + 0x10;
            __asm__ volatile("" : "+r"(p10_2));
            VU0_LQC2(10, 0, p10_2);
            VU0_LQC2(11, 0, mng60);
            VU0_LQC2(12, 0, mng60);
            VU0_OP("vmul.xyz $vf10, $vf10, $vf11");
            VU0_OP("vadd.xyz $vf12, $vf12, $vf10");
            VU0_SQC2(12, 0, m3_2);
        }
        break;
    }

    VU0_LQC2(28, 0, D_006A3A70);
    VU0_LQC2(29, 0x10, D_006A3A70);
    VU0_LQC2(30, 0x20, D_006A3A70);
    VU0_LQC2(31, 0x30, D_006A3A70);
    VU0_LQC2(24, 0, mat);
    VU0_LQC2(25, 0x10, mat);
    VU0_LQC2(26, 0x20, mat);
    VU0_LQC2(27, 0x30, mat);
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
    VU0_SQC2(24, 0, dst);
    VU0_SQC2(25, 0x10, dst);
    VU0_SQC2(26, 0x20, dst);
    VU0_SQC2(27, 0x30, dst);
}

typedef struct {
    float u;
    float vu;
    float au;
    float v;
    float vv;
    float av;
} WkUv6_28D;

void func_0028E6B0(u8 *base, u8 *param, ScriptCtx *ctx)
{
    MdDrawParam28D draw;
    float mat[16];
    register u8 *mdl __asm__("$17");

    if (*(u32 *)(param + 4) == 0xFFFF) {
        return;
    }
    PPP_MUL_COL(draw.col, base + (ctx->info->slot[0] + 0xA0), (u8 *)ppvMng + 0x70);
    if (draw.col[3] == 0) {
        return;
    }
    mdl = *(u8 **)(*(u8 **)((u8 *)D_006A3924 + 0x20) + (*(u32 *)(param + 4) << 5) + 0x1C);
    draw.flags = 0;
    if (*(u8 *)(param + 8) & 4) {
        draw.flags = 0xC;
        *(u8 *)&draw.x08 = 0x44;
    } else if (*(u8 *)(param + 8) & 2) {
        draw.flags = 4;
        if (!(*(u32 *)mdl & 1)) {
            draw.flags = 0xC;
            *(u8 *)&draw.x08 = 0x44;
        } else {
            draw.x08 = *(u16 *)(mdl + 0x16);
        }
    } else {
        if (*(u8 *)(param + 8) & 1) {
            draw.flags = 0x80;
        }
        if (!(*(u32 *)mdl & 1)) {
            draw.flags |= 8;
        }
        draw.x08 = *(u16 *)(mdl + 0x16);
    }
    if (!(*(u32 *)mdl & 2)) {
        draw.flags |= 0x10;
    }
    if (*(u8 *)(param + 9)) {
        draw.flags |= 0x200;
    }
    if (*(u8 *)(param + 0xB)) {
        draw.flags |= 0x100;
    }
    if (*(u8 *)(param + 0xA)) {
        draw.flags |= 0x2000;
        draw.x30 = mat;
        func_002DCE38(mat, D_006A39B0, base + 0x10);
    }
    if (*(u8 *)(param + 0xC)) {
        draw.x44 = base + (ctx->info->slot[2] + 0xA0);
    } else {
        draw.x44 = 0;
    }
    draw.x0A = 0;
    draw.x1C = *(u32 *)((u8 *)ppvMng + 0x78);
    draw.x38 = *(u32 *)(base + 0x90);
    draw.x3C = *(u32 *)(base + 0x94);
    draw.x04 = D_00303550;
    draw.x20 = base + 0x50;
    draw.x24 = D_006A3B70;
    draw.x28 = D_006A3B30;
    draw.x2C = base + 0x10;
    draw.x34 = D_006A3BCC;
    draw.x0C = 0;
    draw.x10.d = 0;
    draw.x40 = 0;
    if (*(u8 *)(param + 8) & 4) {
        func_002CBCC0(mdl, &draw, 0, 0xFFFFFFFFU);
    } else {
        D_006A3BCC = op1_md_draw(mdl, &draw);
    }
}

void func_0028E938(u8 *base, u8 *param, ScriptCtx *ctx)
{
    MdDrawParam28D draw;
    float mat[16];
    u8 *mdl;
    u8 flg;

    if (*(u32 *)(param + 4) == 0xFFFF) {
        return;
    }
    PPP_MUL_COL(draw.col, base + (ctx->info->slot[0] + 0xA0), (u8 *)ppvMng + 0x70);
    if (draw.col[3] == 0) {
        return;
    }
    mdl = *(u8 **)(*(u8 **)((u8 *)D_006A3924 + 0x20) + (*(u32 *)(param + 4) << 5) + 0x1C);
    flg = *(u8 *)(param + 0xA);
    draw.flags = 0;
    if (flg & 2) {
        draw.flags = 4;
        if (!(*(u32 *)mdl & 1)) {
            draw.flags = 0xC;
        }
    } else {
        if (flg & 1) {
            draw.flags = 0x80;
        }
        if (!(*(u32 *)mdl & 1)) {
            draw.flags |= 8;
        }
    }
    if (!(*(u32 *)mdl & 2)) {
        draw.flags |= 0x10;
    }
    if (*(u8 *)(param + 0xB)) {
        draw.flags |= 0x200;
    }
    if (*(u8 *)(param + 0xD)) {
        draw.flags |= 0x100;
    }
    if (*(u8 *)(param + 0xC)) {
        draw.flags |= 0x2000;
        draw.x30 = mat;
        func_002DCE38(mat, D_006A39B0, base + 0x10);
    }
    if (*(u8 *)(param + 0xE)) {
        draw.x44 = base + (ctx->info->slot[2] + 0xA0);
    } else {
        draw.x44 = 0;
    }
    draw.x0A = 0;
    draw.x08 = *(u16 *)(param + 8);
    draw.x1C = *(u32 *)((u8 *)ppvMng + 0x78);
    draw.x38 = *(u32 *)(base + 0x90);
    draw.x3C = *(u32 *)(base + 0x94);
    draw.x04 = D_00303550;
    draw.x20 = base + 0x50;
    draw.x24 = D_006A3B70;
    draw.x28 = D_006A3B30;
    draw.x2C = base + 0x10;
    draw.x34 = D_006A3BCC;
    draw.x0C = 0;
    draw.x10.d = 0;
    draw.x40 = 0;
    D_006A3BCC = op1_md_draw(mdl, &draw);
}

void func_0028EB80(char *base, ScriptCtx *ctx)
{
    Wkf0f4f8fCf10f14 *w = SLOT_WORK(Wkf0f4f8fCf10f14, base, ctx, 2);

    w->f0 = w->f4 = w->f8 = w->fC = w->f10 = w->f14 = 0.0f;
}

void func_0028EBB0(u8 *base, u8 *param, ScriptCtx *ctx)
{
    MdDrawParam28D draw;
    float mat[16];
    s32 *slot = ctx->info->slot;
    WkUv6_28D *w = (WkUv6_28D *)(base + (slot[2] + 0xA0));
    u8 *mdl;
    u8 flg;

    if (D_006A3BC4 == 0) {
        w->vu += w->au;
        w->u += w->vu;
        w->vv += w->av;
        w->v += w->vv;
        if (*(s32 *)param == *(s32 *)(base + 0xC)) {
            w->u += *(float *)(param + 0x8);
            w->vu += *(float *)(param + 0xC);
            w->au += *(float *)(param + 0x10);
            w->v += *(float *)(param + 0x14);
            w->vv += *(float *)(param + 0x18);
            w->av += *(float *)(param + 0x1C);
        }
    }
    if (*(u32 *)(param + 4) == 0xFFFF) {
        return;
    }
    PPP_MUL_COL(draw.col, base + (slot[0] + 0xA0), (u8 *)ppvMng + 0x70);
    if (draw.col[3] == 0) {
        return;
    }
    mdl = *(u8 **)(*(u8 **)((u8 *)D_006A3924 + 0x20) + (*(u32 *)(param + 4) << 5) + 0x1C);
    flg = *(u8 *)(param + 0x20);
    draw.flags = 0;
    if (flg & 2) {
        draw.flags = 4;
        if (!(*(u32 *)mdl & 1)) {
            draw.flags = 0xC;
        }
    } else {
        if (flg & 1) {
            draw.flags = 0x80;
        }
        if (!(*(u32 *)mdl & 1)) {
            draw.flags |= 8;
        }
    }
    if (!(*(u32 *)mdl & 2)) {
        draw.flags |= 0x10;
    }
    if (*(u8 *)(param + 0x21)) {
        draw.flags |= 0x200;
    }
    if (*(u8 *)(param + 0x23)) {
        draw.flags |= 0x100;
    }
    if (*(u8 *)(param + 0x22)) {
        draw.flags |= 0x2000;
        draw.x30 = mat;
        func_002DCE38(mat, D_006A39B0, base + 0x10);
    }
    if (*(u8 *)(param + 0x24)) {
        draw.x44 = base + (ctx->info->slot[3] + 0xA0);
    } else {
        draw.x44 = 0;
    }
    draw.x08 = *(u16 *)(mdl + 0x16);
    draw.x0A = 0;
    draw.x1C = *(u32 *)((u8 *)ppvMng + 0x78);
    draw.x38 = *(u32 *)(base + 0x90);
    draw.x3C = *(u32 *)(base + 0x94);
    draw.x04 = D_00303550;
    draw.x20 = base + 0x50;
    draw.x24 = D_006A3B70;
    draw.x28 = D_006A3B30;
    draw.x2C = base + 0x10;
    draw.x34 = D_006A3BCC;
    draw.x0C = 0;
    draw.x10.w.a = (s32)(w->u * 65536.0f);
    draw.x10.w.b = (s32)(w->v * 65536.0f);
    draw.x40 = 0;
    D_006A3BCC = op1_md_draw(mdl, &draw);
}

void _m2c_func_0028EEC8_func_00282B88(s32, s32, u8 *, float) __asm__("func_00282B88");
void _m2c_func_0028EEC8_func_00282E68(void *, s32, void *, s32, s32, s32, s32, void *, u16 *, s32) __asm__("func_00282E68");
void _m2c_func_0028EEC8_func_002B2A28(u8 *, s32, s32, s32) __asm__("func_002B2A28");
void _m2c_func_0028EEC8_func_002DAC50(u8 *, u8 *) __asm__("func_002DAC50");
void _m2c_func_0028EEC8_func_002F8660(s32, s32) __asm__("func_002F8660");
/* DEBT(CAST) */ /* DEBT(FAKE) */
void func_0028EEC8(void *arg0, void *arg1, void *arg2) {
    float temp_f1;
    float temp_f2;
    float temp_f3;
    s32 temp_22;
    s32 temp_5;
    u32 temp_7;
    u8 *temp_17_2;
    u8 *temp_18;
    u8 *temp_19;
    void *temp_17;
    void *temp_3;

    temp_17 = arg0 + ((*(s32 *)((u8 *)((*(void **)((u8 *)(arg2) + (0xC)))) + (8))) + 0xA0);
    if (D_006A3BC4 == 0) {
        temp_f3 = (*(float *)((u8 *)(temp_17) + (8)));
        temp_f2 = (*(float *)((u8 *)(temp_17) + (4))) + temp_f3;
        temp_f1 = (*(float *)((u8 *)(temp_17) + (0))) + temp_f2;
        (*(float *)((u8 *)(temp_17) + (4))) = temp_f2;
        (*(float *)((u8 *)(temp_17) + (0))) = temp_f1;
        if ((*(s32 *)((u8 *)(arg0) + (0xC))) == (*(s32 *)((u8 *)(arg1) + (0)))) {
            (*(float *)((u8 *)(temp_17) + (0))) = (float) (temp_f1 + (*(float *)((u8 *)(arg1) + (8))));
            (*(float *)((u8 *)(temp_17) + (4))) = (float) (temp_f2 + (*(float *)((u8 *)(arg1) + (0xC))));
            (*(float *)((u8 *)(temp_17) + (8))) = (float) (temp_f3 + (*(float *)((u8 *)(arg1) + (0x10))));
        }
    }
    temp_5 = (*(s32 *)((u8 *)(arg1) + (4)));
    if (temp_5 != 0xFFFF) {
        temp_22 = (*(u8 *)((u8 *)(arg1) + (0x1C))) * 4;
        temp_7 = (*(u32 *)((u8 *)(((*(s32 *)((u8 *)(D_006A3924) + (0x20))) + (temp_5 << 5))) + (0x10)));
        temp_18 = D_006A3BCC + 0x10;
        func_002DA928(temp_18, ((temp_7 >> 5) & 0x3FFF) + temp_22, 4, (temp_7 >> 0x13) & 0xF, 0, 0, 0x10, 0x10);
        temp_19 = D_006A3BCC;
        temp_17_2 = temp_19 + 0x70;
        _m2c_func_0028EEC8_func_00282B88((*(s32 *)((u8 *)(arg1) + (0x14))), (*(s32 *)((u8 *)(arg1) + (0x18))), temp_17_2, (*(float *)((u8 *)(temp_17) + (0))));
        if ((*(u8 *)((u8 *)(arg1) + (0x1D))) & 2) {
            s32 c107 = 0x107;
            __asm__ volatile("" : "+r"(c107));
            _m2c_func_0028EEC8_func_002F8660(0, c107);
            _m2c_func_0028EEC8_func_002DAC50(temp_18, temp_17_2);
        } else {
            (*(u64 *)((u8 *)(temp_18) + (0x50))) = (0x08000000ULL << 32) | 0x8100;
            _m2c_func_0028EEC8_func_002B2A28(D_006A3BCC, 0x107, 0, 0);
            D_006A3BCC = temp_19 + 0x1070;
        }
        temp_3 = (*(void **)((u8 *)(arg2) + (0xC)));
        _m2c_func_0028EEC8_func_00282E68(arg0, (*(s32 *)((u8 *)(arg1) + (4))), arg0 + ((*(s32 *)((u8 *)(temp_3) + (0))) + 0xA0), temp_22, 0, 0, (((*(u8 *)((u8 *)(arg1) + (0x1D))) | (*(u8 *)((u8 *)(arg1) + (0x20)))) | ((*(u8 *)((u8 *)(arg1) + (0x1F))) | (*(u8 *)((u8 *)(arg1) + (0x1E))))) | (*(u8 *)((u8 *)(arg1) + (0x21))), arg0 + ((*(s32 *)((u8 *)(temp_3) + (0xC))) + 0xA0), ppvMng->scale, ppvMng->w78);
    }
}

void func_0028F0D8(char *base, ScriptCtx *ctx) {
    Wkw0w4w8 *w = SLOT_WORK(Wkw0w4w8, base, ctx, 2);

    w->w0 = 0;
    w->w4 = 0;
    w->w8 = 0;
}

void func_0028F0F8(u8 *base, u8 *ev, ScriptCtx *ctx)
{
    Wkf0f4f8f10f14f18f1Cf20f24 *w = SLOT_WORK(Wkf0f4f8f10f14f18f1Cf20f24, base, ctx, 2);
    s32 id;

    if (D_006A3BC4 == 0) {
        float f8 = w->f8;
        float f18 = w->f18;
        float f24 = w->f24;
        float f4 = w->f4 + f8;
        float f14 = w->f14 + f18;
        float f20 = w->f20 + f24;
        float f0 = w->f0 + f4;
        float f10 = w->f10 + f14;
        float f1C = w->f1C + f20;
        w->f4 = f4;
        w->f0 = f0;
        w->f14 = f14;
        w->f10 = f10;
        w->f20 = f20;
        w->f1C = f1C;
        if (*(s32 *)(base + 0xC) == *(s32 *)ev) {
            w->f0 = f0 + *(float *)(ev + 8);
            w->f4 = f4 + *(float *)(ev + 0xC);
            w->f8 = f8 + *(float *)(ev + 0x10);
            w->f10 = f10 + *(float *)(ev + 0x20);
            w->f14 = f14 + *(float *)(ev + 0x24);
            w->f18 = f18 + *(float *)(ev + 0x28);
            w->f1C = f1C + *(float *)(ev + 0x2C);
            w->f20 = f20 + *(float *)(ev + 0x30);
            w->f24 = f24 + *(float *)(ev + 0x34);
        }
    }
    id = *(s32 *)(ev + 4);
    if (id != 0xFFFF) {
        s32 off = ev[0x1C] * 4;
        u32 tex = *(u32 *)((*(s32 *)((u8 *)D_006A3924 + 0x20) + (id << 5)) + 0x10);
        u8 *p = D_006A3BCC + 0x10;
        u8 *cur;
        u8 *dst;
        func_002DA928(p, ((tex >> 5) & 0x3FFF) + off, 4, (tex >> 19) & 0xF, 0, 0, 0x10, 0x10);
        *(u64 *)(p + 0x50) = (0x08000000ULL << 32) | 0x8100;
        cur = D_006A3BCC;
        dst = cur + 0x70;
        _m2c_func_0028EEC8_func_00282B88(*(s32 *)(ev + 0x14), *(s32 *)(ev + 0x18), dst, w->f0);
        if (ev[0x38] & 2) {
            func_002F8660(0);
            _m2c_func_0028EEC8_func_002DAC50(p, dst);
        } else {
            *(u64 *)(p + 0x50) = (0x08000000ULL << 32) | 0x8100;
            _m2c_func_0028EEC8_func_002B2A28(D_006A3BCC, 0x107, 0, 0);
            D_006A3BCC = cur + 0x1070;
        }
        _m2c_func_0028EEC8_func_00282E68(
            base,
            *(s32 *)(ev + 4),
            SLOT_WORK(void, base, ctx, 0),
            off,
            (s32)w->f10,
            (s32)w->f1C,
            ((ev[0x38] | ev[0x3B]) | (ev[0x3A] | ev[0x39])) | ev[0x3C],
            SLOT_WORK(void, base, ctx, 3),
            ppvMng->scale,
            ppvMng->w78);
    }
}

void func_0028F3A8(char *base, ScriptCtx *ctx)
{
    Wkf0f4f8f10f14f18f1Cf20f24 *w = SLOT_WORK(Wkf0f4f8f10f14f18f1Cf20f24, base, ctx, 2);

    w->f0 = w->f4 = w->f8 = w->f10 = w->f14 = w->f18 = w->f1C = w->f20 = w->f24 = 0.0f;
}

void func_0028F3E8(char *base, ScriptCtx *ctx) {
    Wkh0h2 *w = SLOT_WORK(Wkh0h2, base, ctx, 0);

    w->h2 = 0;
    w->h0 = 0;
}

typedef struct {
    u16 f00;
    u16 flags;
    u32 col;
    u64 f08;
    void *matA;
    void *pkt;
    u8 f18;
    u8 pad19[3];
    void *matB;
    u32 pad20[4];
} Draw28F408;

typedef struct {
    u16 time;
    u16 frame;
} Wk28F408;

typedef struct {
    s16 ofs;
    s16 dur;
    s8 flags;
    u8 pad5[3];
} ShpKey28F408;

typedef struct {
    u8 pad0[6];
    s16 frames;
    u8 pad8[8];
    ShpKey28F408 keys[1];
} ShpHdr28F408;

typedef struct P28Node {
    struct P28Node *next;
    u8 pad4[8];
    s32 wC;
} P28Node;

typedef struct P28List {
    u8 pad0[4];
    P28Node *head;
    u8 pad8[4];
    u16 count;
} P28List;

typedef struct P28Arg1 {
    u8 pad0[0xC];
    int b0 : 1;
    u8 pad10[0x10];
    s32 ofs20;
} P28Arg1;

typedef struct P28Arg2 {
    u8 pad0[4];
    u16 step4;
    u8 pad6[6];
    s32 *info;
} P28Arg2;

#define MUL_COL_28F408(dst_p, src_p, mng_p) { \
        register void *_m __asm__("$2") = (mng_p); \
        register void *_d __asm__("$3"); \
        __asm__ volatile("" : : "r"(_m), "r"(src_p) : "memory"); \
        _d = (dst_p); \
        __asm__ volatile("ld $8, 0(%0)" : : "r"(src_p), "r"(_m), "r"(_d) : "$8", "memory"); \
        __asm__ volatile("ld $9, 0(%0)" : : "r"(_m) : "$9", "memory"); \
        __asm__ volatile("pextlh $8, $0, $8" : : : "$8"); \
        __asm__ volatile("pextlh $9, $0, $9" : : : "$9"); \
        __asm__ volatile("pmulth $8, $8, $9" : : : "$8"); \
        __asm__ volatile("psrlw $8, $8, 19" : : : "$8"); \
        __asm__ volatile("ppach $8, $0, $8" : : : "$8"); \
        __asm__ volatile("ppacb $8, $0, $8" : : : "$8"); \
        __asm__ volatile("sw $8, 0(%0)" : : "r"(_d) : "memory"); \
    }

void func_0028F408(P28List *a0, P28Arg1 *a1, P28Arg2 *a2, s32 a3)
{
    Draw28F408 draw;
    P28Node *node;
    s32 count;

    node = a0->head;
    switch (a1->b0) {
    case 0:
        count = a0->count;
        {
            u32 *colPtr = &draw.col;
            do {
                u8 **slot = (u8 **)((u8 *)node + a1->ofs20 + a3 * 4);
                register u8 *p __asm__("$17") = *slot;
                u8 *next = p + a2->step4;
                s32 *info;
                Wk28F408 *w;
                u8 *colSrc;

                if (*(s32 *)next == node->wC) {
                    p = next;
                    *slot = p;
                }
                info = a2->info;
                w = (Wk28F408 *)((u8 *)node + (info[0] + 0xA0));
                colSrc = (u8 *)node + (info[1] + 0xA0);
                if (*(u32 *)(p + 4) != 0xFFFF) {
                    u8 **entry = *(u8 ***)((u8 *)D_006A3924 + 0x24) + *(u32 *)(p + 4);
                    ShpHdr28F408 *hdr;
                    ShpKey28F408 *key;
                    s32 ofs;

                    draw.flags = 0x80;
                    if (p[0xC] != 0) {
                        draw.flags = 0x880;
                    }
                    if (p[0xD] != 0) {
                        draw.flags |= 0x400;
                    }
                    if (p[0xE] != 0) {
                        draw.matB = (u8 *)node + (info[3] + 0xA0);
                    } else {
                        draw.matB = 0;
                    }
                    draw.matA = (u8 *)node + 0x50;
                    draw.f08 = 0;
                    draw.f18 = 0;
                    MUL_COL_28F408(colPtr, colSrc, (u8 *)ppvMng + 0x70);
                    hdr = (ShpHdr28F408 *)*entry;
                    key = &hdr->keys[w->frame];
                    ofs = key->ofs;
                    draw.pkt = D_006A3BCC;
                    D_006A3BCC = (void *)func_002CD590((u8 *)hdr + ofs, &draw);
                    if (D_006A3BC4 == 0) {
                        w->time += *(u16 *)(p + 8);
                        if (w->time >= key->dur) {
                            u16 prev;
                            w->time -= key->dur;
                            prev = w->frame;
                            w->frame++;
                            if (w->frame >= hdr->frames) {
                                if (key->flags & 0x80) {
                                    w->time = 0;
                                    __asm__("" : : : "memory");
                                    w->frame = 0;
                                } else {
                                    w->frame = prev;
                                    w->time = 0;
                                }
                            }
                        }
                    }
                }
                count--;
                node = node->next;
            } while (count != 0);
        }
        break;
    }
}

void func_0028F650(ScriptWork *base, void *ev, ScriptCtx *ctx)
{
    WkRing *w;
    Vec4 *p;
    int n;
    Vec4 v;

    if (D_006A3BC4 == 0) {
        w = SLOT_WORK(WkRing, base, ctx, 0);
        if (base->owner == 0) {
            p = w->v;
            func_002DD0B0(&v, &base->f40);
            v.w = 1.0f;
            for (n = w->count; n > 0; n--) {
                func_002DD0B0(p, &v);
                p++;
            }
        }
        if (w->cur == 0) {
            w->cur = w->count;
        }
        w->cur--;
        func_00282798(&w->v[w->cur], &base->f40);
    }
}

INCLUDE_ASM("build/ee_asm/game/particle/particle_28D740", func_0028F730);

void func_0028FDB0(char *base, ScriptCtx *ctx) {
    Wkb0b1h2h4 *w = SLOT_WORK(Wkb0b1h2h4, base, ctx, 0);

    w->b0 = 0x1F;
    w->h4 = 0;
    w->b1 = 0;
    w->h2 = 0;
}
