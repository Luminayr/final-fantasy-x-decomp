/* tu_301 0x278c40-0x279f40: medium; unk_278C40 (config/tu_map.tsv) */
/* Module guess: event-script VM / field-event runtime (no __FILE__ string found for this range). */
#include "common.h"
#include "vu0.h"
#include "ffx/r6.h"
#include "ffx/w9.h"
#include "ffx/q6.h"
#include "ffx/t6.h"
#include "ffx/u4.h"
#include "ffx/v6.h"

void func_00278C40(R6Src *s, R6Dst *d) {
    d->f4 = s->f8;
    d->src = s;
    d->f10 = s->f14;
    d->f8 = d->fC = d->f14 = d->f18 = 0.0f;
}

void func_00278C70(char *base, ScriptCtx *ctx) {
    Wkw0w4w8 *w = SLOT_WORK(Wkw0w4w8, base, ctx, 2);

    w->w0 = 0;
}

void func_00278C88(char *base, ScriptCtx *ctx) {
    Wkf8fCf14f18 *w = SLOT_WORK(Wkf8fCf14f18, base, ctx, 2);

    w->f8 = w->fC = w->f14 = w->f18 = 0.0f;
}

void func_00278CB0(void) {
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
} Draw278CB8;

#define MUL_COL_278CB8(dst_p, src_p, mng_p) { \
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

void func_00278CB8(char *base, R6Src *k, ScriptCtx *ctx)
{
    Draw278CB8 draw;
    float mat[16] __attribute__((aligned(16)));
    R6Dst *w;
    u8 *mdl;

    w = SLOT_WORK(R6Dst, base, ctx, 2);
    if (*(u32 *)((u8 *)k + 4) == 0xFFFF) {
        return;
    }
    mdl = ((u8 ***)((u8 *)D_006A3924 + 0x20))[0][(*(u32 *)((u8 *)k + 4) << 3) + 7];
    if (w->src == 0) {
        func_00278C40(k, w);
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
    MUL_COL_278CB8(draw.col, base + (ctx->info->slot[0] + 0xA0), (u8 *)ppvMng + 0x70);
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
    draw.x20 = base + 0x50;
    draw.x24 = D_006A3B70;
    draw.x28 = D_006A3B30;
    draw.x10 = (s32)(w->f4 * 65536.0f);
    draw.x2C = base + 0x10;
    draw.x14 = (s32)(w->f10 * 65536.0f);
    draw.x34 = D_006A3BCC;
    draw.x38 = *(u32 *)(base + 0x90);
    draw.x3C = *(u32 *)(base + 0x94);
    draw.x0A = 0;
    draw.x0C = 0;
    draw.x1C = 0;
    draw.x44 = 0;
    draw.x40 = 0;
    D_006A3BCC = (void *)op1_md_draw((int)mdl, (struct OpMdDrawReq *)&draw);
}

void func_00279008(int a, R6Fvec *v) {
    v->w10 = a;
    v->x = v->y = v->z = 0.0f;
}

void func_00279020(char *base, ScriptCtx *ctx) {
    Wkw10 *w = SLOT_WORK(Wkw10, base, ctx, 0);

    w->w10 = 0;
}

void func_00279038(char *base, ScriptCtx *ctx) {
    R6VecSub *w = SLOT_WORK(R6VecSub, base, ctx, 0);

    w->f0 -= w->p10->f10;
    w->f4 -= w->p10->f14;
    w->f8 -= w->p10->f18;
}

void func_00279080(ScriptWork *base, T6_VKeyF *k, ScriptCtx *ctx)
{
    R6Fvec *v = SLOT_WORK(R6Fvec, base, ctx, 0);

    if (D_006A3BC4 == 0) {
        if (v->w10 == 0) {
            func_00279008((int)k, v); /* DEBT(CAST): the key record is remembered as a word */
        }
        if (k->key == base->owner) {
            v->x += k->d[0];
            v->y += k->d[1];
            v->z += k->d[2];
        }
    }
}

void func_00279128(int a, R6Wvec *w) {
    w->w10 = a;
    w->w4 = 0;
    w->w0 = 0;
    w->w8 = 0;
}

void func_00279140(char *base, ScriptCtx *ctx) {
    Wkw10 *w = SLOT_WORK(Wkw10, base, ctx, 0);

    w->w10 = 0;
}

void func_00279158(char *base, ScriptCtx *ctx) {
    R6VecSubI *w = SLOT_WORK(R6VecSubI, base, ctx, 0);

    w->w0 -= w->p10->w10;
    w->w4 -= w->p10->w14;
    w->w8 -= w->p10->w18;
}

void func_002791A0(ScriptWork *base, T6_VKeyI *k, ScriptCtx *ctx)
{
    R6Wvec *v = SLOT_WORK(R6Wvec, base, ctx, 0);

    if (D_006A3BC4 == 0) {
        if (v->w10 == 0) {
            func_00279128((int)k, v); /* DEBT(CAST): the key record is remembered as a word */
        }
        if (k->key == base->owner) {
            v->w0 += k->d[0];
            v->w4 += k->d[1];
            v->w8 += k->d[2];
        }
    }
}

void func_00279248(int a, R6Fvec *v) {
    v->w10 = a;
    v->x = v->y = v->z = 0.0f;
}

void func_00279260(char *base, ScriptCtx *ctx) {
    Wkw10 *w = SLOT_WORK(Wkw10, base, ctx, 0);

    w->w10 = 0;
}

void func_00279278(char *base, ScriptCtx *ctx) {
    R6VecSub *w = SLOT_WORK(R6VecSub, base, ctx, 0);

    w->f0 -= w->p10->f10;
    w->f4 -= w->p10->f14;
    w->f8 -= w->p10->f18;
}

void func_002792C0(ScriptWork *base, T6_VKeyF *k, ScriptCtx *ctx)
{
    R6Fvec *v = SLOT_WORK(R6Fvec, base, ctx, 0);

    if (D_006A3BC4 == 0) {
        if (v->w10 == 0) {
            func_00279248((int)k, v); /* DEBT(CAST): the key record is remembered as a word */
        }
        if (k->key == base->owner) {
            v->x += k->d[0];
            v->y += k->d[1];
            v->z += k->d[2];
        }
    }
}

void func_00279368(u8 *p) {
    func_002DCE38(p + 0x50, &D_006A3AB0, p + 0x10);
}

void func_00279380(char *base, ScriptCtx *ctx) {
    Wkf0f4f8 *w = SLOT_WORK(Wkf0f4f8, base, ctx, 1);

    w->f0 = w->f4 = w->f8 = 0.0f;
}

void func_002793A8(char *base, ScriptCtx *ctx) {
    func_00279380(base, ctx);
}

void func_002793B0(ScriptWork *base, T6_VKeyF *k, ScriptCtx *ctx)
{
    float *v = SLOT_WORK(float, base, ctx, 0);
    float *d = SLOT_WORK(float, base, ctx, 1);

    if (D_006A3BC4 == 0) {
        if (k->key == base->owner) {
            d[0] += k->d[0];
            d[1] += k->d[1];
            d[2] += k->d[2];
        }
        v[0] += d[0];
        v[1] += d[1];
        v[2] += d[2];
    }
}

void func_00279458(char *base, ScriptCtx *ctx) {
    Wkw0w4w8 *w = SLOT_WORK(Wkw0w4w8, base, ctx, 1);

    w->w8 = 0;
    w->w4 = 0;
    w->w0 = 0;
}

void func_00279478(char *base, ScriptCtx *ctx) {
    func_00279458(base, ctx);
}

void func_00279480(ScriptWork *base, T6_VKeyI *k, ScriptCtx *ctx)
{
    int *v = SLOT_WORK(int, base, ctx, 0);
    int *d = SLOT_WORK(int, base, ctx, 1);

    if (D_006A3BC4 == 0) {
        if (k->key == base->owner) {
            d[0] += k->d[0];
            d[1] += k->d[1];
            d[2] += k->d[2];
        }
        v[0] += d[0];
        v[1] += d[1];
        v[2] += d[2];
    }
}

void func_00279528(char *base, ScriptCtx *ctx) {
    Wkf0f4f8 *w = SLOT_WORK(Wkf0f4f8, base, ctx, 1);

    w->f0 = w->f4 = w->f8 = 0.0f;
}

void func_00279550(char *base, ScriptCtx *ctx) {
    func_00279528(base, ctx);
}

void func_00279558(ScriptWork *base, T6_VKeyF *k, ScriptCtx *ctx)
{
    float *v = SLOT_WORK(float, base, ctx, 0);
    float *d = SLOT_WORK(float, base, ctx, 1);

    if (D_006A3BC4 == 0) {
        if (k->key == base->owner) {
            d[0] += k->d[0];
            d[1] += k->d[1];
            d[2] += k->d[2];
        }
        v[0] += d[0];
        v[1] += d[1];
        v[2] += d[2];
    }
}

typedef struct P279600Src {
    int w0;
    int id;
    float f8;
    float fC;
    float f10;
    float f14;
    float f18;
    float f1C;
    u8 b20;
    u8 b21;
    u8 b22;
    u8 b23;
} P279600Src;

typedef struct P279600Dst {
    P279600Src *src;
    float f4;
    float f8;
    float fC;
    float f10;
    float f14;
    float f18;
    s8 b1C;
    u8 b1D;
    s8 b1E;
    s8 b1F;
} P279600Dst;

typedef struct P279600Shape {
    int w0;
    int ofs4;
} P279600Shape;

void func_00279600(P279600Src *s, P279600Dst *d)
{
    P279600Shape *shape;
    int h;

    shape = (P279600Shape *)D_006A3924->res[s->id].shape;
    d->f4 = s->f8;
    d->f10 = s->f14;
    d->f8 = d->fC = d->f14 = d->f18 = 0.0f;
    d->b1C = 0;
    d->src = s;
    if (s->fC != 0.0f || s->f10 != 0.0f || s->f18 != 0.0f || s->f1C != 0.0f) {
        d->b1C = 1;
    }
    d->b1D = s->b23;
    d->b1E = d->b1F = 0;
    if (s->b21 != 0) {
        h = func_0019CFE0(s->b22);
        if (h != 0) {
            func_0019D030(h, *(u64 *)((char *)shape + shape->ofs4 + 8));
            d->b1F = d->b1E = func_0019D010(h);
        }
    }
}

void func_00279728(char *base, ScriptCtx *ctx) {
    Wkw0w4w8 *w = SLOT_WORK(Wkw0w4w8, base, ctx, 2);

    w->w0 = 0;
}

void func_00279740(char *base, ScriptCtx *ctx) {
    Wkf8fCf14f18 *w = SLOT_WORK(Wkf8fCf14f18, base, ctx, 2);

    w->f8 = w->fC = w->f14 = w->f18 = 0.0f;
}

void func_00279768(void) {
}

extern void func_002DCF48(void *, void *);
extern void func_002DD0C0(void *, void *);
extern u8 D_006A3970[];
extern u8 D_006A3A70[];

void func_00279770(char *base, R6Src *k, ScriptCtx *ctx)
{
    Draw278CB8 draw;
    float mat0[16] __attribute__((aligned(16)));
    float mat1[16] __attribute__((aligned(16)));
    float mat2[16] __attribute__((aligned(16)));
    float mat3[16] __attribute__((aligned(16)));
    float mat4[16] __attribute__((aligned(16)));
    R6Dst *w;
    u8 *mdl;

    w = SLOT_WORK(R6Dst, base, ctx, 2);
    if (*(u32 *)((u8 *)k + 4) == 0xFFFF) {
        return;
    }
    mdl = ((u8 ***)((u8 *)D_006A3924 + 0x20))[0][(*(u32 *)((u8 *)k + 4) << 3) + 7];
    if (mdl == 0) {
        return;
    }
    if (w->src == 0) {
        func_00279600(k, w);
    }
    if (D_006A3BC4 == 0) {
        if (((u8 *)w)[0x1C] != 0) {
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
        if (((u8 *)k)[0x21] != 0) {
            ((u8 *)w)[0x1D]++;
            if (((u8 *)w)[0x1D] >= ((u8 *)k)[0x23]) {
                int anim = func_0019CFE0(((u8 *)k)[0x22]);
                if (anim != 0) {
                    ((u8 *)w)[0x1D] = 0;
                    ((u8 *)w)[0x1E]++;
                    if (((u8 *)w)[0x1E] >= ((u8 *)w)[0x1F]) {
                        ((u8 *)w)[0x1E] = 0;
                    }
                    func_0019D008(anim, ((u8 *)w)[0x1E]);
                }
            }
        }
    }
    MUL_COL_278CB8(draw.col, base + (ctx->info->slot[0] + 0xA0), (u8 *)ppvMng + 0x70);
    if (draw.col[3] == 0) {
        return;
    }
    if (((u8 *)k)[0x20] != 0) {
        func_002DCF48(mat0, D_006A3970);
        func_002DD0C0(mat1, D_006A3930);
        func_002DD948(&mat1[12], &mat0[12]);
        func_002DCE38(mat3, mat1, base + 0x10);
        func_002DCE38(mat2, D_006A3970, mat3);
        func_002DCE38(mat2, D_006A3A70, mat2);
    } else {
        func_002DD0C0(mat2, base + 0x50);
        func_002DD0C0(mat3, base + 0x10);
    }
    draw.flags = 0;
    if (((u8 *)k)[0x26] & 2) {
        draw.flags = 4;
    } else if (((u8 *)k)[0x26] & 1) {
        draw.flags = 0x80;
    }
    if (!(*(u32 *)mdl & 1)) {
        draw.flags |= 8;
    }
    if (!(*(u32 *)mdl & 2)) {
        draw.flags |= 0x10;
    }
    if (((u8 *)k)[0x27] != 0) {
        draw.flags |= 0x200;
    }
    if (((u8 *)k)[0x28] != 0) {
        draw.flags |= 0x100;
    }
    if (((u8 *)k)[0x29] != 0) {
        draw.flags = (draw.flags & ~0x10) | 0x2000;
        draw.x30 = mat4;
        func_002DCE38(mat4, D_006A39B0, base + 0x10);
    } else {
        draw.x30 = 0;
    }
    draw.x04 = D_00303550;
    if (((u8 *)k)[0x24] == 0xFF) {
        draw.x08 = *(u16 *)(mdl + 0x16);
    } else {
        draw.x08 = *(u16 *)((u8 *)k + 0x24);
    }
    draw.x24 = D_006A3B70;
    draw.x20 = mat2;
    draw.x28 = D_006A3B30;
    draw.x2C = mat3;
    draw.x10 = (s32)(w->f4 * 65536.0f);
    draw.x34 = D_006A3BCC;
    draw.x14 = (s32)(w->f10 * 65536.0f);
    draw.x38 = *(u32 *)(base + 0x90);
    draw.x3C = *(u32 *)(base + 0x94);
    draw.x0A = 0;
    draw.x0C = 0;
    draw.x1C = 0;
    draw.x44 = 0;
    draw.x40 = 0;
    D_006A3BCC = (void *)op1_md_draw((int)mdl, (struct OpMdDrawReq *)&draw);
}

void func_00279BF0(char *base, ScriptCtx *ctx) {
    Wkh0h2 *w = SLOT_WORK(Wkh0h2, base, ctx, 0);

    w->h0 = 0;
    w->h2 = 0;
}

void func_00279C10(ScriptWork *base, V6EvRefC *ev, T6_LtPt *pt)
{
    T6_MemEnt *e;
    T6_Mem *m;
    R6Vec3 *dst;
    Vec4 v;

    if (ev->idx != 0xFFFFFFFF) {
        e = &ppvMng->p3C[ev->idx];
        if (e == 0) {
            m = 0;
        } else {
            m = func_00267320(ppvMng, e);
            if (m == 0) {
                return;
            }
            m->user = base;
        }
        v.x = pt->x;
        v.y = pt->y;
        v.z = pt->z;
        v.w = 1.0f;
        func_002DCE08(&v, base->m10, &v);
        dst = (R6Vec3 *)((char *)m + (ev->ofs + 0xA0));
        dst->x = v.x - D_006A3930->x;
        dst->y = v.y - D_006A3930->y;
        dst->z = v.z - D_006A3930->z;
    }
}

typedef struct {
    u16 h0;
    u16 h2;
} Wku16_278;

typedef struct {
    s32 w0;
    s16 grp;
    u8 count;
    u8 wait;
    u8 mode;
    u8 pad9[3];
    s32 idx;
    s32 ofs;
} EvSpawn278;

static inline float rand_01(void) {
    float a;
    register int t __asm__("$8");

    MIPS_ADDI0(t, -1);
    VU0_QMTC2_NI(2, t);
    VU0_OP("vrxor R, $vf2x");
    VU0_OP("vitof0.x $vf2, $vf2");
    VU0_OP("vrnext.x $vf1, R");
    VU0_OP("vadd.x $vf1, $vf1, $vf2");
    VU0_QMFC2_NI(a, 1);
    return a;
}

void func_00279D28(ScriptWork *base, EvSpawn278 *ev, ScriptCtx *ctx)
{
    Wku16_278 *w = SLOT_WORK(Wku16_278, base, ctx, 0);
    T6_LtGrp *grp;
    T6_LtPt *pts;
    T6_LtPt pt;
    int i;

    if (D_006A3BC4 != 0) {
        return;
    }
    if (ev->grp < 0) {
        return;
    }
    if (w->h2 == 0) {
        grp = &D_006A3924->grp[ev->grp];
        pts = *(T6_LtPt **)((char *)base + 0x90);
        if (pts == 0) {
            pts = D_006A3924->res[grp->res].pts;
        }
        i = ev->count;
        switch (ev->mode) {
        case 0:
            while (i-- != 0) {
                if (w->h0 >= grp->n) {
                    w->h0 = 0;
                }
                pt = pts[grp->idx[w->h0++]];
                func_00279C10(base, (V6EvRefC *)ev, &pt);
            }
            break;
        case 1:
            while (i-- != 0) {
                register float r __asm__("$f1") = rand_01();
                pt = pts[grp->idx[(int)(r * (float)grp->n)]];
                func_00279C10(base, (V6EvRefC *)ev, &pt);
            }
            break;
        }
        w->h2 = ev->wait;
    }
    w->h2--;
}
