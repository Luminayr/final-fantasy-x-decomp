/* tu_303 0x27bc40-0x27ed88: low; unk_27BC40 (config/tu_map.tsv) */
/* Module guess: event-script VM / field-event runtime (no __FILE__ string found for this range). */
#include "common.h"
#include "ffx/r6.h"
#include "ffx/w9.h"
#include "ffx/q6.h"
#include "ffx/t6.h"
#include "ffx/u4.h"
#include "ffx/v6.h"
#include "ffx/g4.h"

void func_0027BC40(R6Src *s, R6Dst *d) {
    d->f4 = s->f8;
    d->src = s;
    d->f10 = s->f14;
    d->f8 = d->fC = d->f14 = d->f18 = 0.0f;
}

void func_0027BC70(char *base, ScriptCtx *ctx) {
    Wkw0w4w8 *w = SLOT_WORK(Wkw0w4w8, base, ctx, 2);

    w->w0 = 0;
}

void func_0027BC88(char *base, ScriptCtx *ctx) {
    Wkf8fCf14f18 *w = SLOT_WORK(Wkf8fCf14f18, base, ctx, 2);

    w->f8 = w->fC = w->f14 = w->f18 = 0.0f;
}

void func_0027BCB0(void) {
}

extern double func_002E8D40(double, double);
struct OpMdDrawReq;
extern int op1_md_draw(int a, struct OpMdDrawReq *req);
extern u8 *D_006A3BCC;
extern s32 D_00303550;
extern Vec4 D_006A3B30[4];
extern Vec4 D_006A3B70[4];

typedef struct {
    /* 0x00 */ s32 flags;
    /* 0x04 */ s32 x04;
    /* 0x08 */ u16 x08;
    /* 0x0A */ u8 x0A;
    /* 0x0B */ u8 pad0B;
    /* 0x0C */ u32 x0C;
    /* 0x10 */ s32 x10;
    /* 0x14 */ s32 x14;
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
    /* 0x48 */ u32 pad48[10];
} Draw27BCB8;

#define MUL_COL_27BCB8(dst_p, src_p, mng_p) { \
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

void func_0027BCB8(char *base, R6Src *k, ScriptCtx *ctx)
{
    Draw27BCB8 draw;
    float mat[16] __attribute__((aligned(16)));
    R6Dst *w;
    u8 *mdl;

    w = SLOT_WORK(R6Dst, base, ctx, 2);
    if (*(u32 *)((u8 *)k + 4) == 0xFFFF) {
        return;
    }
    mdl = ((u8 ***)((u8 *)D_006A3924 + 0x20))[0][(*(u32 *)((u8 *)k + 4) << 3) + 7];
    if (w->src == 0) {
        func_0027BC40(k, w);
    }
    if (D_006A3BC4 == 0) {
        if (*(u32 *)k == *(u32 *)(base + 0xC)) {
            w->f8 += *(float *)((u8 *)k + 0xC);
            w->fC += *(float *)((u8 *)k + 0x10);
            w->f14 += *(float *)((u8 *)k + 0x18);
            w->f18 += *(float *)((u8 *)k + 0x1C);
        }
        w->f8 += w->fC;
        w->f4 += w->f8;
        w->f14 += w->f18;
        w->f10 += w->f14;
        w->f4 = (float)func_002E8D40((double)w->f4, 32768.0);
        w->f10 = (float)func_002E8D40((double)w->f10, 32768.0);
    }
    MUL_COL_27BCB8(draw.col, base + (ctx->info->slot[0] + 0xA0), (u8 *)ppvMng + 0x70);
    if (draw.col[3] == 0) {
        return;
    }
    draw.flags = 0;
    if (*(u8 *)((u8 *)k + 0x22) & 2) {
        draw.flags = 4;
    } else if (*(u8 *)((u8 *)k + 0x22) & 1) {
        draw.flags = 0x80;
    }
    if (!(*(u32 *)mdl & 1)) {
        draw.flags |= 8;
    }
    if (!(*(u32 *)mdl & 2)) {
        draw.flags |= 0x10;
    }
    if (*(u8 *)((u8 *)k + 0x23) != 0) {
        draw.flags |= 0x200;
    }
    if (*(u8 *)((u8 *)k + 0x24) != 0) {
        draw.flags |= 0x100;
    }
    if (*(u8 *)((u8 *)k + 0x25) != 0) {
        draw.flags = (draw.flags & ~0x10) | 0x2000;
        draw.x30 = mat;
        func_002DCE38(mat, D_006A39B0, base + 0x10);
    } else {
        draw.x30 = 0;
    }
    draw.x04 = D_00303550;
    if (*(u8 *)((u8 *)k + 0x20) == 0xFF) {
        draw.x08 = *(u16 *)(mdl + 0x16);
    } else {
        draw.x08 = *(u16 *)((u8 *)k + 0x20);
    }
    draw.x0A = 0;
    draw.x0C = 0;
    draw.x10 = (s32)(w->f4 * 65536.0f);
    draw.x14 = (s32)(w->f10 * 65536.0f);
    if (*(u8 *)((u8 *)k + 0x26) != 0) {
        draw.x44 = base + (ctx->info->slot[3] + 0xA0);
    } else {
        draw.x44 = 0;
    }
    draw.x20 = base + 0x50;
    draw.x24 = D_006A3B70;
    draw.x28 = D_006A3B30;
    draw.x2C = base + 0x10;
    draw.x34 = D_006A3BCC;
    draw.x38 = *(u32 *)(base + 0x90);
    draw.x3C = *(u32 *)(base + 0x94);
    draw.x1C = 0;
    draw.x40 = 0;
    D_006A3BCC = (void *)op1_md_draw((int)mdl, (struct OpMdDrawReq *)&draw);
}

void func_0027C028(R6Src *s, R6Dst *d) {
    d->f4 = s->f8;
    d->src = s;
    d->f10 = s->f14;
    d->f8 = d->fC = d->f14 = d->f18 = 0.0f;
}

void func_0027C058(char *base, ScriptCtx *ctx) {
    Wkw0w4w8 *w = SLOT_WORK(Wkw0w4w8, base, ctx, 2);

    w->w0 = 0;
}

void func_0027C070(char *base, ScriptCtx *ctx) {
    Wkf8fCf14f18 *w = SLOT_WORK(Wkf8fCf14f18, base, ctx, 2);

    w->f8 = w->fC = w->f14 = w->f18 = 0.0f;
}

void func_0027C098(void) {
}

extern u8 D_006A3960[];

void func_0027C0A0(char *base, R6Src *k, ScriptCtx *ctx)
{
    Draw27BCB8 draw;
    float mat0[16] __attribute__((aligned(16)));
    float mat1[16] __attribute__((aligned(16)));
    float mat2[16] __attribute__((aligned(16)));
    float mat3[16] __attribute__((aligned(16)));
    R6Dst *w;
    u8 *mdl;

    w = SLOT_WORK(R6Dst, base, ctx, 2);
    if (*(u32 *)((u8 *)k + 4) == 0xFFFF) {
        return;
    }
    mdl = ((u8 ***)((u8 *)D_006A3924 + 0x20))[0][(*(u32 *)((u8 *)k + 4) << 3) + 7];
    if (w->src == 0) {
        func_0027C028(k, w);
    }
    if (D_006A3BC4 == 0) {
        if (*(u32 *)k == *(u32 *)(base + 0xC)) {
            w->f8 += *(float *)((u8 *)k + 0xC);
            w->fC += *(float *)((u8 *)k + 0x10);
            w->f14 += *(float *)((u8 *)k + 0x18);
            w->f18 += *(float *)((u8 *)k + 0x1C);
        }
        w->f8 += w->fC;
        w->f4 += w->f8;
        w->f14 += w->f18;
        w->f10 += w->f14;
        w->f4 = (float)func_002E8D40((double)w->f4, 32768.0);
        w->f10 = (float)func_002E8D40((double)w->f10, 32768.0);
    }
    MUL_COL_27BCB8(draw.col, base + (ctx->info->slot[0] + 0xA0), (u8 *)ppvMng + 0x70);
    if (draw.col[3] == 0) {
        return;
    }
    func_002DD128(mat2);
    func_002DD0B0(&mat2[12], D_006A3960);
    mat2[12] = -mat2[12];
    mat2[13] = -mat2[13];
    mat2[14] = -mat2[14];
    func_002DCE38(mat0, mat2, base + 0x10);
    func_002DCE38(mat1, D_006A3AB0, mat0);
    draw.flags = 0;
    if (*(u8 *)((u8 *)k + 0x22) & 2) {
        draw.flags = 4;
    } else if (*(u8 *)((u8 *)k + 0x22) & 1) {
        draw.flags = 0x80;
    }
    if (!(*(u32 *)mdl & 1)) {
        draw.flags |= 8;
    }
    if (!(*(u32 *)mdl & 2)) {
        draw.flags |= 0x10;
    }
    if (*(u8 *)((u8 *)k + 0x23) != 0) {
        draw.flags |= 0x200;
    }
    if (*(u8 *)((u8 *)k + 0x24) != 0) {
        draw.flags |= 0x100;
    }
    if (*(u8 *)((u8 *)k + 0x25) != 0) {
        draw.flags = (draw.flags & ~0x10) | 0x2000;
        draw.x30 = mat3;
        func_002DCE38(mat3, D_006A39B0, mat0);
    } else {
        draw.x30 = 0;
    }
    draw.x04 = D_00303550;
    if (*(u8 *)((u8 *)k + 0x20) == 0xFF) {
        draw.x08 = *(u16 *)(mdl + 0x16);
    } else {
        draw.x08 = *(u16 *)((u8 *)k + 0x20);
    }
    draw.x0A = 0;
    draw.x0C = 0;
    draw.x10 = (s32)(w->f4 * 65536.0f);
    draw.x14 = (s32)(w->f10 * 65536.0f);
    if (*(u8 *)((u8 *)k + 0x26) != 0) {
        draw.x44 = base + (ctx->info->slot[3] + 0xA0);
    } else {
        draw.x44 = 0;
    }
    draw.x20 = mat1;
    draw.x24 = D_006A3B70;
    draw.x28 = D_006A3B30;
    draw.x2C = mat0;
    draw.x34 = D_006A3BCC;
    draw.x38 = *(u32 *)(base + 0x90);
    draw.x3C = *(u32 *)(base + 0x94);
    draw.x1C = 0;
    draw.x40 = 0;
    D_006A3BCC = (void *)op1_md_draw((int)mdl, (struct OpMdDrawReq *)&draw);
}

int func_0027C478(T6_PObj *o, T6_PKey *k, ScriptCtx *ctx)
{
    T6_PSysC *s = SLOT_WORK(T6_PSysC, o, ctx, 0);

    s->parts = pppMemAlloc(D_006A3924, D_006A3924->sub, k->count * 0xA0);
    if (s->parts == 0) {
        return 0;
    }
    func_002EF0D0(s->parts, 0, k->count * 0xA0);
    s->aux = pppMemAlloc(D_006A3924, D_006A3924->sub, 0xC);
    if (s->aux == 0) {
        return 0;
    }
    s->rec = pppMemAlloc(D_006A3924, D_006A3924->sub, s->nrec * 8);
    if (s->rec == 0) {
        return 0;
    }
    func_002EF0D0(s->rec, 0, s->nrec * 8);
    s->vec = pppMemAlloc(D_006A3924, D_006A3924->sub, s->nrec * 16);
    if (s->vec == 0) {
        return 0;
    }
    func_002EF0D0(s->vec, 0, s->nrec * 16);
    return 1;
}

void func_0027C588(T6_PObj *o, ScriptCtx *ctx)
{
    T6_PLife *life = *o->life;
    T6_PSysC *s = SLOT_WORK(T6_PSysC, o, ctx, 0);

    func_002DD128(s);
    s->w48 = 0;
    s->parts = 0;
    s->w4C = 0;
    s->nrec = (life->len - life->start) / 4096 + 1;
    s->aux = 0;
    s->rec = 0;
    s->vec = 0;
    s->done = 0;
}

void func_0027C618(T6_PObj *o, ScriptCtx *ctx)
{
    T6_PSysC *s = SLOT_WORK(T6_PSysC, o, ctx, 0);

    if (s->parts != 0) {
        func_00267028(D_006A3924, D_006A3924->sub, s->parts);
        s->parts = 0;
    }
    func_00267028(D_006A3924, D_006A3924->sub, s->aux);
    if (s->rec != 0) {
        func_00267028(D_006A3924, D_006A3924->sub, s->rec);
        s->rec = 0;
    }
    if (s->vec != 0) {
        func_00267028(D_006A3924, D_006A3924->sub, s->vec);
        s->vec = 0;
    }
}

extern s32 D_006A3BC4;
void func_0027C9C8(T6_PObj *, T6_PKey *, ScriptCtx *);
void func_0027CAB0(T6_PObj *, T6_PKey *, ScriptCtx *, T6_PSysC *);
void func_0027D6E0(PtEmitter *, T6_PSysC *);

/* DEBT(CAST): raw byte offsets for emitter/slot color and velocity records */
void func_0027C6A8(T6_PObj *o, T6_PKey *k, ScriptCtx *ctx)
{
    T6_PSysC *s = SLOT_WORK(T6_PSysC, o, ctx, 0);
    T6_PLife *life = *o->life;
    T6_PRec *src;
    Particle *p;
    int t;
    int i;
    int n;

    if (k->id == 0xFFFF) {
        return;
    }
    if (D_006A3924->tbl[k->id] == 0) {
        return;
    }
    if (s->parts == 0 && !func_0027C478(o, k, ctx)) {
        return;
    }
    t = o->t;
    n = t / 4096;
    if (s->done == 0 && (u32)n < s->nrec) {
        src = SLOT_WORK(T6_PRec, o, ctx, 1);
        s->vec[n][0] = *(float *)((u8 *)k + 0x40);
        s->rec[n].h[0] = src->h[0];
        s->vec[n][1] = *(float *)((u8 *)k + 0x44);
        s->rec[n].h[1] = src->h[1];
        s->vec[n][2] = *(float *)((u8 *)k + 0x48);
        s->rec[n].h[2] = src->h[2];
        s->vec[n][3] = 0.0f;
        s->rec[n].h[3] = src->h[3];
    }
    if (t >= life->len - 0x1000) {
        p = (Particle *)s->parts;
        n = k->count;
        for (i = 0; i < n; i++, p++) {
            if (p->flags & 1) {
                break;
            }
        }
        if (i < n) {
            o->t = t - 0x1000;
        }
        s->done = 1;
    }
    if (D_006A3BC4 == 0 && ppvMng->b1D == 0) {
        func_0027C9C8(o, k, ctx);
    }
    func_0027CAB0(o, k, ctx, s);
    if (D_006A3BC4 == 0) {
        func_0027D6E0(k, s);
    }
}

/* DEBT(TYPE): arguments of the forwarded call unknown */
void func_0027C8B0(int *a) {
    func_00270C78(a);
}

#include "vu0.h"
extern void op_rot_m_z(void *, void *, float);

void func_0027C8B8(u8 *a0, u8 *a1, void *a2)
{
    *(s16 *)(a0 + 0x4) = 0;
    *(s16 *)(a0 + 0x6) = 0;
    *(s32 *)(a0 + 0x8) = 0;
    *(u32 *)(a0 + 0x0) |= 1;
    VU0_SQC2(0, 0, a0 + 0x10);
    *(float *)(a0 + 0x20) = *(float *)(a1 + 0x40);
    *(float *)(a0 + 0x24) = *(float *)(a1 + 0x44);
    *(float *)(a0 + 0x28) = *(float *)(a1 + 0x48);
    *(float *)(a0 + 0x2C) = 0.0f;
    func_00270E40(a0 + 0x20, a1 + 0x50, 0);
    *(float *)(a0 + 0x30) = *(float *)(a1 + 0x60);
    *(float *)(a0 + 0x34) = *(float *)(a1 + 0x64);
    *(float *)(a0 + 0x38) = *(float *)(a1 + 0x68);
    *(float *)(a0 + 0x3C) = 0.0f;
    func_00270EE8(a0 + 0x30, a1 + 0x70, 0);
    *(float *)(a0 + 0x40) = *(float *)(a1 + 0x80);
    *(float *)(a0 + 0x44) = *(float *)(a1 + 0x84);
    *(float *)(a0 + 0x48) = *(float *)(a1 + 0x88);
    *(float *)(a0 + 0x4C) = 0.0f;
    VU0_SQC2(0, 0, a0 + 0x50);
    func_00270E40(a0 + 0x50, a1 + 0xA0, 0);
    func_002DD128(a0 + 0x60);
    op_rot_m_z(a0 + 0x60, a0 + 0x60, *(float *)(a0 + 0x58) * 4096.0f / 360.0f);
}

void func_0027C9C8(T6_PObj *o, T6_PKey *k, ScriptCtx *ctx)
{
    u8 *a0 = (u8 *)o;
    u8 *a1 = (u8 *)k;
    u8 *a2 = (u8 *)ctx;
    u8 *s1 = a0 + (**(u32 **)(a2 + 0xC) + 0xA0);
    register int i __asm__("$19");

    if (*(s32 *)(s1 + 0x48) == 0) {
        i = 0;
        if (a1[0xB0] != 0) {
            do {
                u8 *p = *(u8 **)(s1 + 0x40) + *(u32 *)(s1 + 0x4C) * 0xA0;
                register u32 idx __asm__("$2");
                func_0027C8B8(p, a1, s1);
                VU0_SQC2(0, 0, p + 0x10);
                func_00270E40(p + 0x10, a1 + 0x10, a1[0x20]);
                idx = *(u32 *)(s1 + 0x4C) + 1;
                *(u32 *)(s1 + 0x4C) = idx;
                if (idx >= *(u32 *)(a1 + 0x8)) {
                    *(u32 *)(s1 + 0x4C) = 0;
                }
                {
                    register int lim __asm__("$2") = a1[0xB0];
                    if (++i >= lim) {
                        break;
                    }
                }
            } while (1);
        }
        *(s32 *)(s1 + 0x48) = a1[0xB1] - 1;
    } else {
        (*(s32 *)(s1 + 0x48))--;
    }
}

typedef struct {
    /* 0x00 */ u16 unk00;
    /* 0x02 */ u16 flags;
    /* 0x04 */ u8 col[4];
    /* 0x08 */ u64 unk08;
    /* 0x10 */ void *mtx;
    /* 0x14 */ u8 *pkt;
    /* 0x18 */ u8 unk18;
    /* 0x1C */ void *mtx2;
    /* 0x20 */ u32 pad20[4];
} Pkt27CAB0;

#define k ((u8 *)k_)
void func_0027CAB0(T6_PObj *o, T6_PKey *k_, ScriptCtx *ctx, T6_PSysC *s_)
{
    Pkt27CAB0 pkt;
    float m30[4][4] __attribute__((aligned(16)));
    float m70[4][4] __attribute__((aligned(16)));
    float mB0[4][4] __attribute__((aligned(16)));
    float mF0[4][4] __attribute__((aligned(16)));
    float m130[4][4] __attribute__((aligned(16)));
    float m170[4][4] __attribute__((aligned(16)));
    float m1B0[4][4] __attribute__((aligned(16)));
    float m1F0[4][4] __attribute__((aligned(16)));
    u8 *s = (u8 *)s_;
    u8 **entry;
    u8 *shape;
    u8 *data;
    u8 *part;
    float *w;
    s32 n;
    s32 i;
    float zero;

    if (*(u32 *)(k + 4) == 0xFFFF) {
        return;
    }
    entry = *(u8 ***)((u8 *)D_006A3924 + 0x24) + *(u32 *)(k + 4);
    pkt.flags = 0;
    if (k[0xB2] != 0) {
        pkt.flags = 0x800;
    }
    if (k[0xB3] != 0) {
        pkt.flags |= 0x400;
    }
    if (k[0xB4] != 0) {
        pkt.mtx2 = m70;
    } else {
        pkt.mtx2 = 0;
    }
    pkt.unk18 = 0;
    data = *entry;
    zero = 0.0f;
    pkt.unk08 = 0;
    pkt.mtx = m30;
    func_002DD0C0(mF0, D_006A3970);
    mF0[3][2] = zero;
    mF0[3][1] = zero;
    mF0[3][0] = zero;
    func_002DCF48(mF0, mF0);
    func_002DD0C0(m170, D_006A3930);
    func_002DCEC8(m170[0], m170[0]);
    func_002DCEC8(m170[1], m170[1]);
    func_002DCEC8(m170[2], m170[2]);
    m170[3][2] = zero;
    m170[3][1] = zero;
    m170[3][0] = zero;
    func_002DCF48(m170, m170);
    func_002DCE38(mF0, m170, mF0);
    func_002DD128(m170);
    if (*(float *)(k + 0xD0) != zero || *(float *)(k + 0xD4) != zero || *(float *)(k + 0xD8) != zero) {
        m170[0][0] = *(float *)(k + 0xD0);
        m170[1][1] = *(float *)(k + 0xD4);
        m170[2][2] = *(float *)(k + 0xD8);
    } else {
        m170[2][2] = 1.0f;
        m170[1][1] = 1.0f;
        m170[0][0] = 1.0f;
    }
    m170[3][0] = *(float *)(k + 0xC0);
    m170[3][1] = *(float *)(k + 0xC4);
    m170[3][2] = *(float *)(k + 0xC8);
    func_002DD128(m130);
    VU0_MUL_MATRIX(m1B0, D_006A3A70, D_006A3970);
    VU0_MUL_MATRIX(m1F0, m1B0, D_006A3930);
    part = *(u8 **)(s + 0x40);
    w = (float *)((u8 *)o + (ctx->info->slot[2] + 0xA0));
    n = *(s32 *)(k + 8);
    for (i = 0; i < n; i++, part += 0xA0) {
        if (*(u32 *)part & 1) {
            /* DEBT(CAST): keys[h6].ofs of the shape header at +0x10; the integer sum keeps the index first */
            shape = data + *(s16 *)(((*(u16 *)(part + 6) << 3) + (s32)data) + 0x10);
            MMI_MUL_COLOR(pkt.col, *(u8 **)(s + 0x50) + (*(s32 *)(part + 8) << 3), (u8 *)ppvMng + 0x70);
            func_002DD128(mB0);
            mB0[0][0] = *(float *)(part + 0x30);
            mB0[1][1] = *(float *)(part + 0x34);
            mB0[2][2] = *(float *)(part + 0x38);
            VU0_MUL_MATRIX(mB0, part + 0x60, mB0);
            m130[3][0] = *(float *)(part + 0x10) + w[0];
            m130[3][1] = *(float *)(part + 0x14) + w[1];
            m130[3][2] = *(float *)(part + 0x18) + w[2];
            VU0_MUL_MATRIX(m30, mF0, mB0);
            VU0_MUL_MATRIX(m30, m130, m30);
            VU0_MUL_MATRIX(m30, m1F0, m30);
            if (k[0xB4] != 0) {
                VU0_MUL_MATRIX(m70, mF0, mB0);
                switch (k[0xE0]) {
                case 0:
                    VU0_MUL_MATRIX(m70, m170, m70);
                    VU0_MUL_MATRIX(m70, m130, m70);
                    VU0_MUL_MATRIX(m70, m1F0, m70);
                    break;
                case 1:
                    VU0_MUL_MATRIX(m70, m130, m70);
                    VU0_MUL_MATRIX(m70, D_006A3930, m70);
                    VU0_MUL_MATRIX(m70, D_006A3970, m70);
                    VU0_MUL_MATRIX(m70, m170, m70);
                    VU0_MUL_MATRIX(m70, D_006A3A70, m70);
                    break;
                case 2:
                    VU0_MUL_MATRIX(m70, m130, m70);
                    VU0_MUL_MATRIX(m70, D_006A3930, m70);
                    VU0_MUL_MATRIX(m70, m170, m70);
                    VU0_MUL_MATRIX(m70, m1B0, m70);
                    break;
                }
            }
            pkt.pkt = D_006A3BCC;
            D_006A3BCC = (u8 *)func_002CD590(shape, &pkt);
        }
    }
}
#undef k


void func_0027D6E0(PtEmitter *e, T6_PSysC *o)
{
    PtAnim *anim = D_006A3924->tbl[e->id];
    Particle *p = (Particle *)o->parts;
    PtKey *k;
    int i;
    u16 f;
    int n = e->count;

    for (i = 0; i < n; i++, p++) {
        if (p->flags & 1) {
            k = &anim->keys[p->frame];
            func_002DD020(&p->v10, &p->v10, (Vec4 *)o->vec[p->age]);
            p->acc.x += e->accB.x;
            p->acc.y += e->accB.y;
            p->acc.z += e->accB.z;
            p->pos.x += p->acc.x;
            p->pos.y += p->acc.y;
            p->pos.z += p->acc.z;
            p->time += e->speed.h;
            if (p->time >= k->dur) {
                p->time -= k->dur;
                f = p->frame;
                if (++p->frame >= anim->frames) {
                    if (k->flags & 0x80) {
                        p->frame = 0;
                    } else {
                        p->frame = f;
                    }
                    p->time = 0;
                }
            }
            p->age++;
            if (p->age >= o->nrec) {
                p->flags &= ~1;
            }
        }
    }
}

void func_0027D888(u8 *o, u8 *k, ScriptCtx *ctx)
{
    float m[4][4];
    u8 *mng = (u8 *)ppvMng;
    void *dst = SLOT_WORK(void, o, ctx, 0);
    float *cam;

    func_002DD068(m[0], o + 0x10, *(float *)(k + 0x20));
    func_002DD068(m[1], o + 0x20, *(float *)(k + 0x24));
    func_002DD068(m[2], o + 0x30, *(float *)(k + 0x28));
    cam = (float *)D_006A3930;
    m[3][0] = *(float *)(o + 0x40) - cam[12];
    m[3][1] = *(float *)(o + 0x44) - cam[13];
    m[3][2] = *(float *)(o + 0x48) - cam[14];
    m[3][3] = 1.0f;
    switch (*(u8 *)(k + 0x30)) {
    case 0:
        m[3][0] += *(float *)(k + 0x10);
        m[3][1] += *(float *)(k + 0x14);
        m[3][2] += *(float *)(k + 0x18);
        func_002DCE38(m, D_006A39B0, m);
        break;
    case 1:
        func_002DCE38(m, D_006A39B0, m);
        m[3][0] += *(float *)(k + 0x10);
        m[3][1] += *(float *)(k + 0x14);
        m[3][2] += *(float *)(k + 0x18);
        break;
    case 2:
        func_002DCE38(m, cam, m);
        m[3][0] += *(float *)(k + 0x10) * *(float *)(mng + 0x60);
        m[3][1] += *(float *)(k + 0x14) * *(float *)(mng + 0x64);
        m[3][2] += *(float *)(k + 0x18) * *(float *)(mng + 0x68);
        func_002DCE38(m, D_006A3970, m);
        break;
    }
    func_002DCE38(dst, D_006A3A70, m);
}

int func_0027DA88(T6_PObj *o, T6_PKey *k, ScriptCtx *ctx)
{
    T6_PSysB *s = SLOT_WORK(T6_PSysB, o, ctx, 0);

    s->parts = pppMemAlloc(D_006A3924, D_006A3924->sub, k->count * 0xB0);
    if (s->parts == 0) {
        return 0;
    }
    func_002EF0D0(s->parts, 0, k->count * 0xB0);
    s->rec = pppMemAlloc(D_006A3924, D_006A3924->sub, s->nrec * 8);
    if (s->rec == 0) {
        return 0;
    }
    func_002EF0D0(s->rec, 0, s->nrec * 8);
    return 1;
}

void func_0027DB50(T6_PObj *o, ScriptCtx *ctx)
{
    T6_PLife *life = *o->life;
    T6_PSysB *s = SLOT_WORK(T6_PSysB, o, ctx, 0);

    func_002DD128(s);
    s->w44 = 0;
    s->w48 = 0;
    s->parts = 0;
    s->rec = 0;
    s->nrec = (life->len2 - life->start2) / 4096 + 1;
    s->done = 0;
}

void func_0027DBD8(char *base, ScriptCtx *ctx)
{
    Wkp40p4C *w = SLOT_WORK(Wkp40p4C, base, ctx, 0);

    if (w->p40 != 0) {
        func_00267028(D_006A3924, D_006A3924->sub, w->p40);
        w->p40 = 0;
    }
    if (w->p4C != 0) {
        func_00267028(D_006A3924, D_006A3924->sub, w->p4C);
        w->p4C = 0;
    }
}

typedef struct ParticleB { /* 0xB0 bytes */
    u32 flags;
    u16 time;
    u16 frame;
    u32 age;
    u8 padC[4];
    Vec4 v10;
    Vec4 vel;
    Vec4 v30;
    Vec4 pos;
    Vec4 acc;
    u8 pad60[0x50];
} ParticleB;

void func_0027DF48(T6_PObj *, T6_PKey *, ScriptCtx *);
void func_0027E080(T6_PObj *, T6_PKey *, ScriptCtx *, T6_PSysB *);
void func_0027EBD8(PtEmitter *, PtOwnerB *);

void func_0027DC40(T6_PObj *o, T6_PKey *k, ScriptCtx *ctx)
{
    T6_PSysB *s = SLOT_WORK(T6_PSysB, o, ctx, 0);
    T6_PLife *life = *o->life;
    T6_PRec *src;
    ParticleB *p;
    int t;
    int i;
    int n;

    if (k->id == 0xFFFF) {
        return;
    }
    if (D_006A3924->tbl[k->id] == 0) {
        return;
    }
    if (s->parts == 0 && !func_0027DA88(o, k, ctx)) {
        return;
    }
    t = o->t;
    n = t / 4096;
    if (s->done == 0 && (u32)n < s->nrec) {
        src = SLOT_WORK(T6_PRec, o, ctx, 1);
        s->rec[n].h[0] = src->h[0];
        s->rec[n].h[1] = src->h[1];
        s->rec[n].h[2] = src->h[2];
        s->rec[n].h[3] = src->h[3];
    }
    if (t >= life->len - 0x1000) {
        p = (ParticleB *)s->parts;
        n = k->count;
        for (i = 0; i < n; i++, p++) {
            if (p->flags & 1) {
                break;
            }
        }
        if (i < n) {
            o->t = t - 0x1000;
        }
        s->done = 1;
    }
    if (D_006A3BC4 == 0 && ppvMng->b1D == 0) {
        func_0027DF48(o, k, ctx);
    }
    func_0027E080(o, k, ctx, s);
    if (D_006A3BC4 == 0) {
        func_0027EBD8((PtEmitter *)k, (PtOwnerB *)s);
    }
}

void func_0027DE20(u8 *a0, u8 *a1, void *a2)
{
    *(s16 *)(a0 + 0x4) = 0;
    *(s16 *)(a0 + 0x6) = 0;
    *(s32 *)(a0 + 0x8) = 0;
    *(u32 *)(a0 + 0x0) |= 1;
    VU0_SQC2(0, 0, a0 + 0x10);
    *(float *)(a0 + 0x20) = *(float *)(a1 + 0x40);
    *(float *)(a0 + 0x24) = *(float *)(a1 + 0x44);
    *(float *)(a0 + 0x28) = *(float *)(a1 + 0x48);
    *(float *)(a0 + 0x2C) = 0.0f;
    func_00270E40(a0 + 0x20, a1 + 0x50, 0);
    *(float *)(a0 + 0x30) = *(float *)(a1 + 0x60);
    *(float *)(a0 + 0x34) = *(float *)(a1 + 0x64);
    *(float *)(a0 + 0x38) = *(float *)(a1 + 0x68);
    *(float *)(a0 + 0x3C) = 0.0f;
    *(float *)(a0 + 0x40) = *(float *)(a1 + 0x70);
    *(float *)(a0 + 0x44) = *(float *)(a1 + 0x74);
    *(float *)(a0 + 0x48) = *(float *)(a1 + 0x78);
    *(float *)(a0 + 0x4C) = 0.0f;
    func_00270EE8(a0 + 0x40, a1 + 0x80, 0);
    *(float *)(a0 + 0x50) = *(float *)(a1 + 0x90);
    *(float *)(a0 + 0x54) = *(float *)(a1 + 0x94);
    *(float *)(a0 + 0x58) = *(float *)(a1 + 0x98);
    *(float *)(a0 + 0x5C) = 0.0f;
    VU0_SQC2(0, 0, a0 + 0x60);
    func_00270E40(a0 + 0x60, a1 + 0xB0, 0);
    func_002DD128(a0 + 0x70);
    op_rot_m_z(a0 + 0x70, a0 + 0x70, *(float *)(a0 + 0x68) * 4096.0f / 360.0f);
}

extern u8 D_006A3960[];

void func_0027DF48(T6_PObj *o, T6_PKey *k, ScriptCtx *ctx)
{
    u8 *a0 = (u8 *)o;
    u8 *a1 = (u8 *)k;
    u8 *a2 = (u8 *)ctx;
    u8 *s1 = a0 + (**(u32 **)(a2 + 0xC) + 0xA0);
    float mat[4][4];
    register int i __asm__("$19");

    if (*(s32 *)(s1 + 0x44) == 0) {
        func_002DD0C0(mat, &D_006A3930);
        mat[3][0] = mat[3][1] = mat[3][2] = 0.0f;
        i = 0;
        if (a1[0xC0] != 0) {
            do {
                u8 *p = *(u8 **)(s1 + 0x40) + *(u32 *)(s1 + 0x48) * 0xB0;
                register u8 *q;
                func_0027DE20(p, a1, s1);
                q = p + 0x10;
                VU0_LQC2(31, 0, D_006A3960);
                VU0_SQC2(31, 0, q);
                func_00270E40(q, a1 + 0x10, a1[0x20]);
                func_002DCE08(p + 0x20, mat, p + 0x20);
                func_002DCE08(p + 0x30, mat, p + 0x30);
                if (++(*(u32 *)(s1 + 0x48)) >= *(u32 *)(a1 + 0x8)) {
                    *(u32 *)(s1 + 0x48) = 0;
                }
                {
                    register int lim __asm__("$2") = a1[0xC0];
                    if (++i >= lim) {
                        break;
                    }
                }
            } while (1);
        }
        *(s32 *)(s1 + 0x44) = a1[0xC1] - 1;
    } else {
        (*(s32 *)(s1 + 0x44))--;
    }
}

typedef struct {
    /* 0x00 */ u16 unk00;
    /* 0x02 */ u16 flags;
    /* 0x04 */ u8 col[4];
    /* 0x08 */ u64 unk08;
    /* 0x10 */ void *mtx;
    /* 0x14 */ u8 *pkt;
    /* 0x18 */ u8 unk18;
    /* 0x1C */ void *mtx2;
    /* 0x20 */ u32 pad20[4];
} Pkt27E080;

#define k ((u8 *)k_)
void func_0027E080(T6_PObj *o, T6_PKey *k_, ScriptCtx *ctx, T6_PSysB *s_)
{
    Pkt27E080 pkt;
    float m30[4][4] __attribute__((aligned(16)));
    float m70[4][4] __attribute__((aligned(16)));
    float mB0[4][4] __attribute__((aligned(16)));
    float mF0[4][4] __attribute__((aligned(16)));
    float m130[4][4] __attribute__((aligned(16)));
    float m170[4][4] __attribute__((aligned(16)));
    float m1B0[4][4] __attribute__((aligned(16)));
    float m1F0[4][4] __attribute__((aligned(16)));
    u8 *s = (u8 *)s_;
    u8 **entry;
    u8 *shape;
    u8 *data;
    u8 *part;
    float *w;
    s32 n;
    s32 i;
    float zero;

    if (*(u32 *)(k + 4) == 0xFFFF) {
        return;
    }
    entry = *(u8 ***)((u8 *)D_006A3924 + 0x24) + *(u32 *)(k + 4);
    pkt.flags = 0;
    if (k[0xC2] != 0) {
        pkt.flags = 0x800;
    }
    if (k[0xC3] != 0) {
        pkt.flags |= 0x400;
    }
    if (k[0xC4] != 0) {
        pkt.mtx2 = m70;
    } else {
        pkt.mtx2 = 0;
    }
    pkt.unk18 = 0;
    data = *entry;
    zero = 0.0f;
    pkt.unk08 = 0;
    pkt.mtx = m30;
    func_002DD0C0(mF0, D_006A3970);
    mF0[3][2] = zero;
    mF0[3][1] = zero;
    mF0[3][0] = zero;
    func_002DCF48(mF0, mF0);
    func_002DD128(m170);
    if (*(float *)(k + 0xE0) != zero || *(float *)(k + 0xE4) != zero || *(float *)(k + 0xE8) != zero) {
        m170[0][0] = *(float *)(k + 0xE0);
        m170[1][1] = *(float *)(k + 0xE4);
        m170[2][2] = *(float *)(k + 0xE8);
    } else {
        m170[2][2] = 1.0f;
        m170[1][1] = 1.0f;
        m170[0][0] = 1.0f;
    }
    m170[3][0] = *(float *)(k + 0xD0);
    m170[3][1] = *(float *)(k + 0xD4);
    m170[3][2] = *(float *)(k + 0xD8);
    func_002DD128(m130);
    VU0_MUL_MATRIX(m1B0, D_006A3A70, D_006A3970);
    part = *(u8 **)(s + 0x40);
    w = (float *)((u8 *)o + (ctx->info->slot[2] + 0xA0));
    n = *(s32 *)(k + 8);
    for (i = 0; i < n; i++, part += 0xB0) {
        if (*(u32 *)part & 1) {
            /* DEBT(CAST): keys[h6].ofs of the shape header at +0x10; the integer sum keeps the index first */
            shape = data + *(s16 *)(((*(u16 *)(part + 6) << 3) + (s32)data) + 0x10);
            MMI_MUL_COLOR(pkt.col, *(u8 **)(s + 0x4C) + (*(s32 *)(part + 8) << 3), (u8 *)ppvMng + 0x70);
            func_002DD128(mB0);
            mB0[0][0] = *(float *)(part + 0x40);
            mB0[1][1] = *(float *)(part + 0x44);
            mB0[2][2] = *(float *)(part + 0x48);
            VU0_MUL_MATRIX(mB0, part + 0x70, mB0);
            m130[3][0] = *(float *)(part + 0x10) + w[0];
            m130[3][1] = *(float *)(part + 0x14) + w[1];
            m130[3][2] = *(float *)(part + 0x18) + w[2];
            VU0_MUL_MATRIX(m30, mF0, mB0);
            VU0_MUL_MATRIX(m30, m130, m30);
            VU0_MUL_MATRIX(m30, m1B0, m30);
            if (k[0xC4] != 0) {
                VU0_MUL_MATRIX(m70, mF0, mB0);
                switch (k[0xF0]) {
                case 0:
                    VU0_MUL_MATRIX(m70, m170, m70);
                    VU0_MUL_MATRIX(m70, m130, m70);
                    VU0_MUL_MATRIX(m70, m1B0, m70);
                    break;
                case 1:
                    VU0_MUL_MATRIX(m70, m130, m70);
                    VU0_MUL_MATRIX(m70, D_006A3930, m70);
                    VU0_MUL_MATRIX(m70, D_006A3970, m70);
                    VU0_MUL_MATRIX(m70, m170, m70);
                    VU0_MUL_MATRIX(m70, D_006A3A70, m70);
                    break;
                case 2:
                    VU0_MUL_MATRIX(m70, m130, m70);
                    VU0_MUL_MATRIX(m70, D_006A3930, m70);
                    VU0_MUL_MATRIX(m70, m170, m70);
                    VU0_MUL_MATRIX(m70, m1B0, m70);
                    break;
                }
            }
            pkt.pkt = D_006A3BCC;
            D_006A3BCC = (u8 *)func_002CD590(shape, &pkt);
        }
    }
}
#undef k


void func_0027EBD8(PtEmitter *e, PtOwnerB *o)
{
    PtAnim *anim = D_006A3924->tbl[e->id];
    ParticleB *p = (ParticleB *)o->parts;
    PtKey *k;
    int i;
    u16 f;
    int n = e->count;

    for (i = 0; i < n; i++, p++) {
        if (p->flags & 1) {
            p->age++;
            k = &anim->keys[p->frame];
            if (p->age >= o->nrec) {
                p->flags &= ~1;
            }
            func_002DD020(&p->vel, &p->vel, &p->v30);
            func_002DD020(&p->v10, &p->v10, &p->vel);
            p->acc.x += e->acc.x;
            p->acc.y += e->acc.y;
            p->acc.z += e->acc.z;
            p->pos.x += p->acc.x;
            p->pos.y += p->acc.y;
            p->pos.z += p->acc.z;
            p->time += e->speed.h;
            if (p->time >= k->dur) {
                p->time -= k->dur;
                f = p->frame;
                if (++p->frame >= anim->frames) {
                    if (k->flags & 0x80) {
                        p->frame = 0;
                    } else {
                        p->frame = f;
                    }
                    p->time = 0;
                }
            }
        }
    }
}
