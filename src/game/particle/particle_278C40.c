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

typedef struct TextureMotionKey {
    u32 frame, id;
    float u, du, ddu;
    float v, dv, ddv;
    u8 billboard, animate, animId, frameDelay;
    u16 drawId;
    u8 mode, flag200, flag100, flag2000;
} TextureMotionKey;

typedef struct TextureMotionWork {
    TextureMotionKey *src;
    float u, du, ddu;
    float v, dv, ddv;
    u8 scrolling, timer, animFrame, frameCount;
} TextureMotionWork;

void func_00279600(TextureMotionKey *s, TextureMotionWork *d)
{
    T6_LtShape *shape;
    W3ImgPair *h;

    shape = D_006A3924->res[s->id].shape;
    d->u = s->u;
    d->v = s->v;
    d->du = d->ddu = d->dv = d->ddv = 0.0f;
    d->scrolling = 0;
    d->src = s;
    if (s->du != 0.0f || s->ddu != 0.0f || s->dv != 0.0f || s->ddv != 0.0f) {
        d->scrolling = 1;
    }
    d->timer = s->frameDelay;
    d->animFrame = d->frameCount = 0;
    if (s->animate != 0) {
        h = func_0019CFE0(s->animId);
        if (h != 0) {
            func_0019D030(h, T6_GetShapeTexture(shape)->tex0);
            d->frameCount = d->animFrame = func_0019D010(h);
        }
    }
}

void func_00279728(ScriptWork *base, ScriptCtx *ctx) {
    TextureMotionWork *w = SLOT_WORK(TextureMotionWork, base, ctx, 2);

    w->src = 0;
}

void func_00279740(ScriptWork *base, ScriptCtx *ctx) {
    TextureMotionWork *w = SLOT_WORK(TextureMotionWork, base, ctx, 2);

    w->du = w->ddu = w->dv = w->ddv = 0.0f;
}

void func_00279768(void) {
}

extern void func_002DCF48(void *, void *);
extern void func_002DD0C0(void *, void *);
extern u8 D_006A3970[];
extern u8 D_006A3A70[];

void func_00279770(ScriptWork *base, TextureMotionKey *k, ScriptCtx *ctx)
{
    Draw278CB8 draw;
    float mat0[16] __attribute__((aligned(16)));
    float mat1[16] __attribute__((aligned(16)));
    float mat2[16] __attribute__((aligned(16)));
    float mat3[16] __attribute__((aligned(16)));
    float mat4[16] __attribute__((aligned(16)));
    TextureMotionWork *w;
    T6_LtShape *mdl;

    w = SLOT_WORK(TextureMotionWork, base, ctx, 2);
    if (k->id == 0xFFFF) {
        return;
    }
    mdl = D_006A3924->res[k->id].shape;
    if (mdl == 0) {
        return;
    }
    if (w->src == 0) {
        func_00279600(k, w);
    }
    if (D_006A3BC4 == 0) {
        if (w->scrolling != 0) {
            if (k->frame == (u32)base->owner) {
                w->du += k->du;
                w->ddu += k->ddu;
                w->dv += k->dv;
                w->ddv += k->ddv;
            }
            w->du += w->ddu;
            w->u += w->du;
            w->dv += w->ddv;
            w->v += w->dv;
            w->u = (float)func_002E8D40((double)w->u, 32768.0);
            w->v = (float)func_002E8D40((double)w->v, 32768.0);
        }
        if (k->animate != 0) {
            w->timer++;
            if (w->timer >= k->frameDelay) {
                W3ImgPair *anim = func_0019CFE0(k->animId);
                if (anim != 0) {
                    w->timer = 0;
                    w->animFrame++;
                    if (w->animFrame >= w->frameCount) {
                        w->animFrame = 0;
                    }
                    func_0019D008(anim, w->animFrame);
                }
            }
        }
    }
    MUL_COL_278CB8(draw.col, SLOT_WORK(s16, base, ctx, 0), (u8 *)ppvMng + 0x70);
    if (draw.col[3] == 0) {
        return;
    }
    if (k->billboard != 0) {
        func_002DCF48(mat0, D_006A3970);
        func_002DD0C0(mat1, D_006A3930);
        func_002DD948(&mat1[12], &mat0[12]);
        func_002DCE38(mat3, mat1, base->m10);
        func_002DCE38(mat2, D_006A3970, mat3);
        func_002DCE38(mat2, D_006A3A70, mat2);
    } else {
        func_002DD0C0(mat2, base->m50);
        func_002DD0C0(mat3, base->m10);
    }
    draw.flags = 0;
    if (k->mode & 2) {
        draw.flags = 4;
    } else if (k->mode & 1) {
        draw.flags = 0x80;
    }
    if (!(mdl->flags & 1)) {
        draw.flags |= 8;
    }
    if (!(mdl->flags & 2)) {
        draw.flags |= 0x10;
    }
    if (k->flag200 != 0) {
        draw.flags |= 0x200;
    }
    if (k->flag100 != 0) {
        draw.flags |= 0x100;
    }
    if (k->flag2000 != 0) {
        draw.flags = (draw.flags & ~0x10) | 0x2000;
        draw.x30 = mat4;
        func_002DCE38(mat4, D_006A39B0, base->m10);
    } else {
        draw.x30 = 0;
    }
    draw.x04 = D_00303550;
    if ((u8)k->drawId == 0xFF) {
        draw.x08 = mdl->drawId;
    } else {
        draw.x08 = k->drawId;
    }
    draw.x24 = D_006A3B70;
    draw.x20 = mat2;
    draw.x28 = D_006A3B30;
    draw.x2C = mat3;
    draw.x10 = (s32)(w->u * 65536.0f);
    draw.x34 = D_006A3BCC;
    draw.x14 = (s32)(w->v * 65536.0f);
    draw.x38 = (u32)base->pts;
    draw.x3C = base->w94;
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

void func_00279C10(ScriptWork *base, EvPointSpawn *ev, T6_LtPt *pt)
{
    T6_PrCls *e;
    ScriptWork *m;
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
        dst = (R6Vec3 *)(m->data + ev->ofs);
        dst->x = v.x - D_006A3930->x;
        dst->y = v.y - D_006A3930->y;
        dst->z = v.z - D_006A3930->z;
    }
}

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

void func_00279D28(ScriptWork *base, EvPointSpawn *ev, ScriptCtx *ctx)
{
    PointSpawnState *w = SLOT_WORK(PointSpawnState, base, ctx, 0);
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
    if (w->delay == 0) {
        grp = &D_006A3924->grp[ev->grp];
        pts = base->pts;
        if (pts == 0) {
            pts = D_006A3924->res[grp->res].pts;
        }
        i = ev->count;
        switch (ev->mode) {
        case 0:
            while (i-- != 0) {
                if (w->index >= grp->n) {
                    w->index = 0;
                }
                pt = pts[grp->idx[w->index++]];
                func_00279C10(base, ev, &pt);
            }
            break;
        case 1:
            while (i-- != 0) {
                register float r __asm__("$f1") = rand_01();
                pt = pts[grp->idx[(int)(r * (float)grp->n)]];
                func_00279C10(base, ev, &pt);
            }
            break;
        }
        w->delay = ev->wait;
    }
    w->delay--;
}
