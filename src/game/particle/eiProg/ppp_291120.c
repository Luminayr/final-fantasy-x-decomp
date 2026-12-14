/* tu_313 0x291120-0x2931b0: medium; ~ppp (config/tu_map.tsv) */
/* Module guess: event-script VM / field-event runtime (no __FILE__ string found for this range). */
#include "common.h"
#include "vu0.h"
#include "ffx/r6.h"
#include "ffx/w9.h"
#include "ffx/q6.h"
#include "ffx/u4.h"
#include "ffx/t6.h"
#include "ffx/v6.h"

void func_002DCFD8(Vec4 *dst, Vec4 *src, float k); /* DEBT(NAME): DivVectorXYZ (vdiv reciprocal, xyz only) */

/* DEBT(NAME): local views of include/ffx/t2.h's OmdH / OmdPrimH (t2.h conflicts with this unit's headers) */
typedef struct OfsPtOmdH { s32 flag; s32 pa, va, na; s16 pc; } OfsPtOmdH;
typedef struct OfsPtPrimH { s8 flag; s8 ptype; s16 pc; u8 pad4[0xC]; } OfsPtPrimH;

/* DEBT(NAME): OMD primitive records after an OmdPrimH; colour words, then u16 vertex indices */
typedef struct OmdG3 { u32 col[3]; u16 v[3]; u16 pad; } OmdG3;              /* 0x14 */
typedef struct OmdGT3 { u32 col[3]; u16 v[3]; u16 pad; u32 uv[3]; } OmdGT3; /* 0x20 */
typedef struct OmdG4 { u32 col[4]; u16 v[4]; } OmdG4;                       /* 0x18 */
typedef struct OmdGT4 { u32 col[4]; u16 v[4]; u32 uv[4]; } OmdGT4;          /* 0x28 */
typedef struct OmdVtx { s16 x, y, z; } OmdVtx;

/* DEBT(NAME): key and work views of pppKeOfsPt */
typedef struct KeOfsPtKey {
    int owner;                  /* 0x00 */
    u8 pad4[0xC];
    float ofs[3];               /* 0x10 */
    u8 pad1C[4];
    float f20[3];               /* 0x20 */
    u32 id;                     /* 0x2C */
} KeOfsPtKey;

typedef struct KeOfsPtWork {
    float ofs[3];               /* 0x00 */
    float padC;
    Vec4 center;                /* 0x10 */
    float f20[3];               /* 0x20 */
    float f2C;                  /* 0x2C: zeroed by the constructor; not read here */
} KeOfsPtWork;

/* DEBT(NAME): mean face centre of an OMD model; one caller */
static inline void KeOfsPtCenter(Vec4 *out, OfsPtOmdH *h)
{
    Vec4 sum;
    Vec4 c;
    OfsPtPrimH *g;
    OfsPtPrimH *next;
    OmdVtx *vb;
    int left;
    int i;

    c.w = 0.0f;
    sum.x = sum.y = sum.z = sum.w = 0.0f;
    g = (OfsPtPrimH *)((u8 *)h + h->pa);
    vb = (OmdVtx *)((u8 *)h + h->va);
    left = h->pc;
    if (left > 0) {
        do {
            next = g + 1;
            switch (g->ptype) {
            case 0: {
                OmdG3 *p = (OmdG3 *)(g + 1);

                for (i = 0; i < g->pc; i++, p++) {
                    c.x = (float)vb[p->v[0]].x;
                    c.y = (float)vb[p->v[0]].y;
                    c.z = (float)vb[p->v[0]].z;
                    c.x += (float)vb[p->v[1]].x;
                    c.y += (float)vb[p->v[1]].y;
                    c.z += (float)vb[p->v[1]].z;
                    c.x += (float)vb[p->v[2]].x;
                    c.y += (float)vb[p->v[2]].y;
                    c.z += (float)vb[p->v[2]].z;
                    func_002DCFD8(&c, &c, 3.0f);
                    func_002DD020(&sum, &sum, &c);
                }
                next = (OfsPtPrimH *)p;
                break;
            }
            case 2: {
                OmdGT3 *p = (OmdGT3 *)(g + 1);

                for (i = 0; i < g->pc; i++, p++) {
                    c.x = (float)vb[p->v[0]].x;
                    c.y = (float)vb[p->v[0]].y;
                    c.z = (float)vb[p->v[0]].z;
                    c.x += (float)vb[p->v[1]].x;
                    c.y += (float)vb[p->v[1]].y;
                    c.z += (float)vb[p->v[1]].z;
                    c.x += (float)vb[p->v[2]].x;
                    c.y += (float)vb[p->v[2]].y;
                    c.z += (float)vb[p->v[2]].z;
                    func_002DCFD8(&c, &c, 3.0f);
                    func_002DD020(&sum, &sum, &c);
                }
                next = (OfsPtPrimH *)p;
                break;
            }
            case 4: {
                OmdG4 *p = (OmdG4 *)(g + 1);

                for (i = 0; i < g->pc; i++, p++) {
                    c.x = (float)vb[p->v[0]].x;
                    c.y = (float)vb[p->v[0]].y;
                    c.z = (float)vb[p->v[0]].z;
                    c.x += (float)vb[p->v[1]].x;
                    c.y += (float)vb[p->v[1]].y;
                    c.z += (float)vb[p->v[1]].z;
                    c.x += (float)vb[p->v[2]].x;
                    c.y += (float)vb[p->v[2]].y;
                    c.z += (float)vb[p->v[2]].z;
                    c.x += (float)vb[p->v[3]].x;
                    c.y += (float)vb[p->v[3]].y;
                    c.z += (float)vb[p->v[3]].z;
                    func_002DCFD8(&c, &c, 4.0f);
                    func_002DD020(&sum, &sum, &c);
                }
                next = (OfsPtPrimH *)p;
                break;
            }
            case 6: {
                OmdGT4 *p = (OmdGT4 *)(g + 1);

                for (i = 0; i < g->pc; i++, p++) {
                    c.x = (float)vb[p->v[0]].x;
                    c.y = (float)vb[p->v[0]].y;
                    c.z = (float)vb[p->v[0]].z;
                    c.x += (float)vb[p->v[1]].x;
                    c.y += (float)vb[p->v[1]].y;
                    c.z += (float)vb[p->v[1]].z;
                    c.x += (float)vb[p->v[2]].x;
                    c.y += (float)vb[p->v[2]].y;
                    c.z += (float)vb[p->v[2]].z;
                    c.x += (float)vb[p->v[3]].x;
                    c.y += (float)vb[p->v[3]].y;
                    c.z += (float)vb[p->v[3]].z;
                    func_002DCFD8(&c, &c, 4.0f);
                    func_002DD020(&sum, &sum, &c);
                }
                next = (OfsPtPrimH *)p;
                break;
            }
            default:
                break;
            }
            left -= g->pc;
            g = next;
        } while (left > 0);
    }
    if (h->pc > 0) {
        func_002DCFD8(&sum, &sum, h->pc);
    }
    sum.w = 1.0f;
    func_002DD0B0(out, &sum);
}

void pppKeOfsPt(ScriptWork *base, KeOfsPtKey *key, T6_PrEnt *ctx)
{
    KeOfsPtWork *w = SLOT_WORK(KeOfsPtWork, base, ctx, 0);
    OfsPtOmdH *h;

    if (D_006A3BC4 != 0) {
        return;
    }
    if (base->frameTime != key->owner) {
        return;
    }
    if (base->frameTime == 0) {
        if (key->id == 0xFFFF) {
            return;
        }
        h = (OfsPtOmdH *)D_006A3924->res[key->id].shape; /* DEBT(CAST): the shape is an OMD model */
        KeOfsPtCenter(&w->center, h);
    }
    w->ofs[0] += key->ofs[0];
    w->ofs[1] += key->ofs[1];
    w->ofs[2] += key->ofs[2];
    w->f20[0] = key->f20[0];
    w->f20[1] = key->f20[1];
    w->f20[2] = key->f20[2];
}

void func_002918F0(char *base, T6_PrEnt *ctx) {
    Wkf0f4f8f2C *w = SLOT_WORK(Wkf0f4f8f2C, base, ctx, 0);

    w->f2C = w->f0 = w->f4 = w->f8 = 0.0f;
}

void func_00291918(void) {
}

/* DEBT(CAST) */ /* DEBT(FAKE) */
void pppKeOfsMatXYZ(u8 *s1, void *arg1, u8 *arg2) {
    float sp0[4];
    float sp10[4];
    register u8 *s0 __asm__("$16");
    register u8 *s2 __asm__("$18");
    u8 *s3;
    s32 *v0_p;
    u8 *v0;
    void *a0;
    register u8 *a1 __asm__("$5");
    u8 *a2;
    float f20;
    float f0;
    register float f1 __asm__("$f1");

    s3 = s1 + 0x10;
    v0_p = *(s32 **)(arg2 + 0xC);
    s0 = (u8 *)v0_p[2];
    s2 = (u8 *)v0_p[0];
    a1 = (u8 *)v0_p[1];
    s0 += 0xA0;
    s2 += 0xA0;
    __asm__("" : "+r"(s0), "+r"(s2), "+r"(a1));
    s0 = s1 + (s32)s0;
    a1 += 0xA0;
    __asm__("" : "+r"(s0), "+r"(a1) : "r"(s2));
    s2 = s1 + (s32)s2;
    __asm__("" : "+r"(s2), "+r"(a1));
    a1 = s1 + (s32)a1;
    pppGetRotMatrixXYZ((void *)s3, (void *)a1);

    VU0_QMTC2_NI(9, *(float *)(s0 + 0));
    VU0_LQC2(10, 0, s3);
    VU0_OP("vmulx.xyz $vf10, $vf10, $vf9x");
    VU0_SQC2(10, 0, s3);

    v0 = s1 + 0x20;
    VU0_QMTC2_NI(9, *(float *)(s0 + 4));
    VU0_LQC2(10, 0, v0);
    VU0_OP("vmulx.xyz $vf10, $vf10, $vf9x");
    VU0_SQC2(10, 0, v0);

    f1 = *(float *)(s0 + 8);
    v0 = s1 + 0x30;
    VU0_QMTC2_NI(9, f1);
    VU0_LQC2(10, 0, v0);
    VU0_OP("vmulx.xyz $vf10, $vf10, $vf9x");
    VU0_SQC2(10, 0, v0);

    f20 = 1.0f;
    a1 = s2 + 0x10;
    f0 = 0.0f;
    a2 = s2 + 0x20;
    *(float *)(s1 + 0x4C) = f20;
    __asm__ volatile("" : "+r"(a2) : : "memory");
    a0 = sp0;
    __asm__("" : "+r"(a0), "+f"(f0));
    *(float *)(s1 + 0x40) = f0;
    *(float *)(s1 + 0x48) = f0;
    __asm__ volatile("" : "+f"(f0) : "r"(a0), "r"(a1), "r"(a2) : "memory");
    *(float *)(s1 + 0x44) = f0;
    func_002DD020((void *)a0, (void *)a1, (void *)a2);
    func_002DCE08(sp10, s3, sp0);
    *(float *)(s1 + 0x40) = (sp0[0] + *(float *)(s2 + 0)) - sp10[0];
    *(float *)(s1 + 0x44) = (sp0[1] + *(float *)(s2 + 4)) - sp10[1];
    *(float *)(s1 + 0x48) = (sp0[2] + *(float *)(s2 + 8)) - sp10[2];
    *(float *)(s1 + 0x4C) = f20;
}

void func_00291A70(ScriptWork *base, ScriptAxisEvent *event, T6_PrEnt *ctx)
{
    s32 *slots = ctx->slot;
    ScriptAxisWork *work = SLOT_WORK(ScriptAxisWork, base, ctx, 0);
    float velocity;

    if (D_006A3BC4 == 0) {
        if (event->owner == base->frameTime) {
            work->axis.acceleration += event->delta[0][0];
            work->velocitySource = (char *)base + (slots[1] + 0xA0);
            work->positionSource = (char *)base + (slots[2] + 0xA0);
            work->axis.velocity += event->delta[0][1];
            work->axis.position += event->delta[0][2];
        }
        velocity = work->axis.velocity + work->axis.acceleration;
        work->axis.velocity = velocity;
        work->axis.position += velocity;
    }
}

void func_00291B18(char *base, T6_PrEnt *ctx) {
    Wkf0f4f8 *w = SLOT_WORK(Wkf0f4f8, base, ctx, 0);

    w->f0 = w->f4 = w->f8 = 0.0f;
}

void func_00291B40(ScriptWork *base, ScriptAxisEvent *event, T6_PrEnt *ctx)
{
    ScriptAxisPair *work = SLOT_WORK(ScriptAxisPair, base, ctx, 0);
    float first;
    float second;

    if (D_006A3BC4 == 0) {
        if (event->owner == base->frameTime) {
            work->axis[0].acceleration += event->delta[0][0];
            work->axis[0].velocity += event->delta[0][1];
            work->axis[0].position += event->delta[0][2];
            work->axis[1].acceleration += event->delta[1][0];
            work->axis[1].velocity += event->delta[1][1];
            work->axis[1].position += event->delta[1][2];
        }
        first = work->axis[0].velocity + work->axis[0].acceleration;
        second = work->axis[1].velocity + work->axis[1].acceleration;
        work->axis[0].velocity = first;
        work->axis[1].velocity = second;
        work->axis[0].position += first;
        work->axis[1].position += second;
    }
}

void func_00291C10(char *base, T6_PrEnt *ctx)
{
    Wkf0f4f8fCf10f14 *w = SLOT_WORK(Wkf0f4f8fCf10f14, base, ctx, 0);

    w->fC = w->f10 = w->f14 = w->f0 = w->f4 = w->f8 = 0.0f;
}

typedef struct PointLightWork {
    u8 pad0[8];
    float radius;
    Vec4 *pos;
    s16 *color;                /* four fixed-point channels, 1.0 = 0x4000 */
} PointLightWork;

typedef struct ModelLights {
    ScriptWorkRef light[4];
    ScriptWorkRef levels;
} ModelLights;

typedef struct ModelEvent {
    s32 frameTime;
    u32 model;
    ModelLights lights;
} ModelEvent;

typedef struct ModelDrawEvent {
    s32 frameTime;
    u32 model;
    u16 drawId;
    u8 padA[2];
    ModelLights lights;
} ModelDrawEvent;

typedef struct ModelScrollEvent {
    s32 frameTime;
    u32 model;
    float delta[6];
    ModelLights lights;
} ModelScrollEvent;

/* The three model event handlers have separate entry points for the same light conversion. */
#define DEFINE_MODEL_LIGHT(name) \
void name(Vec4 *pos, Vec4 *color, ScriptWorkRef *ref) \
{ \
    PointLightWork *w; \
    s16 *channels; \
 \
    if (ref->classIndex != 0xFFFFFFFF) { \
        w = (PointLightWork *)(ppvMng->classes[ref->classIndex].first->data + ref->offset); \
        channels = w->color; \
        pos->x = w->pos->x; \
        pos->y = w->pos->y; \
        pos->z = w->pos->z; \
        pos->w = w->radius; \
        color->x = func_002EC440(func_002EBC70(func_002ED038(channels[0]), 1.0 / 16384)); \
        color->y = func_002EC440(func_002EBC70(func_002ED038(channels[1]), 1.0 / 16384)); \
        color->z = func_002EC440(func_002EBC70(func_002ED038(channels[2]), 1.0 / 16384)); \
        color->w = func_002EC440(func_002EBC70(func_002ED038(channels[3]), 1.0 / 16384)); \
    } else { \
        *(u_long128 *)pos = 0; /* DEBT(CAST): cleared with one quadword store */ \
        *(u_long128 *)color = 0; /* DEBT(CAST): aligned colour vector clear */ \
        pos->w = 1.0f; \
    } \
}

DEFINE_MODEL_LIGHT(func_00291C40)

extern Vec4 D_006A3B30[4];
extern Vec4 D_006A3B70[4];
struct OpMdDrawReq;
extern int op1_md_draw(int a, struct OpMdDrawReq *req);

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
    /* 0x30 */ u32 x30;
    /* 0x34 */ u8 *x34;
    /* 0x38 */ T6_LtPt *x38;
    /* 0x3C */ u32 x3C;
    /* 0x40 */ u32 x40;
    /* 0x44 */ void *x44;
    /* 0x48 */ u32 x48;
    /* 0x4C */ u8 x4C;
    /* 0x4D */ u8 x4D;
    /* 0x4E */ u8 pad4E[0x1A];
} MdDrawParam;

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

void func_00291DA8(ScriptWork *base, ModelEvent *param, T6_PrEnt *ctx)
{
    MdDrawParam draw;
    T6_LtShape *mdl;
    u32 idx;

    if (param->model == 0xFFFF) {
        return;
    }
    PPP_MUL_COL(draw.col, SLOT_WORK(u8, base, ctx, 0), ppvMng->scale);
    if (draw.col[3] == 0) {
        return;
    }
    {
        T6_LtRes *res = &D_006A3924->res[param->model];
        mdl = res->shape;
    }
    if (mdl->flags & 1) {
        draw.flags = 0xC0;
    } else {
        draw.flags = 0x4C;
    }
    if (!(mdl->flags & 2)) {
        draw.flags |= 0x10;
    }
    draw.x08 = mdl->drawId;
    draw.x0A = 0;
    draw.x1C = ppvMng->w78;
    draw.x38 = base->pts;
    draw.x3C = base->w94;
    idx = param->lights.levels.classIndex;
    if (idx != 0xFFFFFFFFU) {
        ScriptAxisPair *p = scriptWorkRef(&param->lights.levels);
        draw.x4D = func_002EC338(func_002EBC70(func_002ED038(p->axis[0].position), 128.0));
        draw.x4C = func_002EC338(func_002EBC70(func_002ED038(p->axis[1].position), 128.0));
        func_00291C40(&D_006A3B30[0], &D_006A3B70[0], &param->lights.light[0]);
        func_00291C40(&D_006A3B30[1], &D_006A3B70[1], &param->lights.light[1]);
        func_00291C40(&D_006A3B30[2], &D_006A3B70[2], &param->lights.light[2]);
        func_00291C40(&D_006A3B30[3], &D_006A3B70[3], &param->lights.light[3]);
    }
    draw.x04 = D_00303550;
    draw.x20 = base->m50;
    draw.x24 = D_006A3B70;
    draw.x28 = D_006A3B30;
    draw.x2C = base->m10;
    draw.x34 = D_006A3BCC;
    draw.x0C = 0;
    draw.x10.d = 0;
    draw.x40 = 0;
    draw.x44 = 0;
    D_006A3BCC = (void *)op1_md_draw((int)mdl, (struct OpMdDrawReq *)&draw);
}

DEFINE_MODEL_LIGHT(func_00292008)

void func_00292170(ScriptWork *base, ModelDrawEvent *param, T6_PrEnt *ctx)
{
    MdDrawParam draw;
    T6_LtShape *mdl;
    u32 idx;

    if (param->model == 0xFFFF) {
        return;
    }
    PPP_MUL_COL(draw.col, SLOT_WORK(u8, base, ctx, 0), ppvMng->scale);
    if (draw.col[3] == 0) {
        return;
    }
    draw.flags = 0xC0;
    {
        T6_LtRes *res = &D_006A3924->res[param->model];
        mdl = res->shape;
    }
    if (!(mdl->flags & 2)) {
        draw.flags |= 0x10;
    }
    draw.x0A = 0;
    draw.x08 = param->drawId;
    draw.x1C = ppvMng->w78;
    draw.x38 = base->pts;
    draw.x3C = base->w94;
    idx = param->lights.levels.classIndex;
    if (idx != 0xFFFFFFFFU) {
        ScriptAxisPair *p = scriptWorkRef(&param->lights.levels);
        draw.x4D = func_002EC338(func_002EBC70(func_002ED038(p->axis[0].position), 128.0));
        draw.x4C = func_002EC338(func_002EBC70(func_002ED038(p->axis[1].position), 128.0));
        func_00292008(&D_006A3B30[0], &D_006A3B70[0], &param->lights.light[0]);
        func_00292008(&D_006A3B30[1], &D_006A3B70[1], &param->lights.light[1]);
        func_00292008(&D_006A3B30[2], &D_006A3B70[2], &param->lights.light[2]);
        func_00292008(&D_006A3B30[3], &D_006A3B70[3], &param->lights.light[3]);
    }
    draw.x0C = 0;
    draw.x10.d = 0;
    draw.x40 = 0;
    draw.x04 = D_00303550;
    draw.x20 = base->m50;
    draw.x44 = base->m50;
    draw.x24 = D_006A3B70;
    draw.x28 = D_006A3B30;
    draw.x2C = base->m10;
    draw.x34 = D_006A3BCC;
    D_006A3BCC = (void *)op1_md_draw((int)mdl, (struct OpMdDrawReq *)&draw);
}

void func_002923C0(char *base, T6_PrEnt *ctx)
{
    Wkf0f4f8fCf10f14 *w = SLOT_WORK(Wkf0f4f8fCf10f14, base, ctx, 2);

    w->f0 = w->f4 = w->f8 = w->fC = w->f10 = w->f14 = 0.0f;
}

DEFINE_MODEL_LIGHT(func_002923F0)
#undef DEFINE_MODEL_LIGHT

void func_00292558(ScriptWork *base, ModelScrollEvent *param, T6_PrEnt *ctx)
{
    MdDrawParam draw;
    float *work = SLOT_WORK(float, base, ctx, 2);
    T6_LtShape *mdl;
    u32 idx;

    if (D_006A3BC4 == 0) {
        work[1] += work[2];
        work[4] += work[5];
        work[0] += work[1];
        work[3] += work[4];
        if (param->frameTime == base->frameTime) {
            work[0] += param->delta[0];
            work[1] += param->delta[1];
            work[2] += param->delta[2];
            work[3] += param->delta[3];
            work[4] += param->delta[4];
            work[5] += param->delta[5];
        }
    }
    if (param->model == 0xFFFF) {
        return;
    }
    PPP_MUL_COL(draw.col, SLOT_WORK(u8, base, ctx, 0), ppvMng->scale);
    if (draw.col[3] == 0) {
        return;
    }
    {
        T6_LtRes *res = &D_006A3924->res[param->model];
        mdl = res->shape;
    }
    if (mdl->flags & 1) {
        draw.flags = 0xC0;
    } else {
        draw.flags = 0x4C;
    }
    if (!(mdl->flags & 2)) {
        draw.flags |= 0x10;
    }
    draw.x08 = mdl->drawId;
    draw.x0A = 0;
    draw.x1C = ppvMng->w78;
    draw.x38 = base->pts;
    draw.x3C = base->w94;
    idx = param->lights.levels.classIndex;
    if (idx != 0xFFFFFFFFU) {
        ScriptAxisPair *p = scriptWorkRef(&param->lights.levels);
        draw.x4D = func_002EC338(func_002EBC70(func_002ED038(p->axis[0].position), 128.0));
        draw.x4C = func_002EC338(func_002EBC70(func_002ED038(p->axis[1].position), 128.0));
        func_002923F0(&D_006A3B30[0], &D_006A3B70[0], &param->lights.light[0]);
        func_002923F0(&D_006A3B30[1], &D_006A3B70[1], &param->lights.light[1]);
        func_002923F0(&D_006A3B30[2], &D_006A3B70[2], &param->lights.light[2]);
        func_002923F0(&D_006A3B30[3], &D_006A3B70[3], &param->lights.light[3]);
    }
    draw.x04 = D_00303550;
    draw.x20 = base->m50;
    draw.x24 = D_006A3B70;
    draw.x10.w.a = (s32)(work[0] * 65536.0f);
    draw.x28 = D_006A3B30;
    draw.x10.w.b = (s32)(work[3] * 65536.0f);
    draw.x2C = base->m10;
    draw.x34 = D_006A3BCC;
    draw.x0C = 0;
    draw.x40 = 0;
    draw.x44 = 0;
    D_006A3BCC = (void *)op1_md_draw((int)mdl, (struct OpMdDrawReq *)&draw);
}

void func_00292880(char *base, T6_PrEnt *ctx) {
    Wkh0h2 *w = SLOT_WORK(Wkh0h2, base, ctx, 0);

    w->h2 = 0;
    w->h0 = 0;
}

void func_002928A0(ScriptWork *base, ScriptWorkRef *param, float *out)
{
    float pos[4] __attribute__((aligned(16)));
    Vec4 *b40;
    PointLightWork *src;
    Vec4 *p;
    s16 *col;
    float dist;
    float r;

    if (param->classIndex == 0xFFFFFFFF) {
        return;
    }
    {
        register T6_ColMgr *mng __asm__("$4") = ppvMng; /* DEBT(REG): reuse a0 for the class table lookup after saving the object */
        src = (PointLightWork *)(mng->classes[param->classIndex].first->data + param->offset);
    }
    b40 = &base->position;
    p = src->pos;
    col = src->color;
    pos[0] = p->x;
    pos[1] = p->y;
    pos[2] = p->z;
    VU0_LQC2(9, 0, pos);
    VU0_LQC2(10, 0, b40);
    VU0_OP("vsub.xyz $vf10, $vf10, $vf9");
    VU0_OP("vmul.xyz $vf10, $vf10, $vf10");
    VU0_OP("vaddy.x $vf10, $vf10, $vf10y");
    VU0_OP("vaddz.x $vf10, $vf10, $vf10z");
    VU0_OP("vsqrt Q, $vf10x");
    VU0_OP("vwaitq");
    VU0_OP("vaddq.x $vf10, $vf0, Q");
    VU0_QMFC2_NI(dist, 10);
    r = src->radius;
    if (r < dist) {
        dist = (r / dist) * (1.0 / 64.0);
        out[0] += (float)col[0] * dist;
        out[1] += (float)col[1] * dist;
        out[2] += (float)col[2] * dist;
        out[3] += (float)col[3] * dist;
    } else {
        out[0] += (float)col[0] * (1.0 / 64.0);
        out[1] += (float)col[1] * (1.0 / 64.0);
        out[2] += (float)col[2] * (1.0 / 64.0);
        out[3] += (float)col[3] * (1.0 / 64.0);
    }
}

typedef struct {
    u16 time;
    u16 frame;
} Wk292B20;

typedef struct {
    s16 ofs;
    s16 dur;
    s8 flags;
    u8 pad5[3];
} ShpKey292B20;

typedef struct {
    u8 pad0[6];
    s16 frames;
    u8 pad8[8];
    ShpKey292B20 keys[1];
} ShpHdr292B20;

typedef struct {
    u16 pad0;
    u16 flags;
    u8 col[4];
    u64 x08;
    void *matA;
    void *pkt;
    u8 x18;
    u8 pad19[3];
    void *matB;
    u8 pad20[0x10];
} ShpDraw292B20;

#define MUL_COL_292B20(dst, src, mng) \
    { \
        u8 *_s = (src); \
        u8 *_m = (mng); \
        u8 *_d = (dst); \
        __asm__ volatile("ld $8, 0(%0)" : : "r"(_s), "r"(_m), "r"(_d) : "$8", "$9", "memory"); \
        __asm__ volatile("ld $9, 0(%0)" : : "r"(_m) : "$9", "memory"); \
        __asm__ volatile("pextlh $8, $0, $8" : : : "$8"); \
        __asm__ volatile("pextlh $9, $0, $9" : : : "$9"); \
        __asm__ volatile("pmulth $8, $8, $9" : : : "$8"); \
        __asm__ volatile("psrlw $8, $8, 19" : : : "$8"); \
        __asm__ volatile("ppach $8, $0, $8" : : : "$8"); \
        __asm__ volatile("ppacb $8, $0, $8" : : : "$8"); \
        __asm__ volatile("sw $8, 0(%0)" : : "r"(_d) : "memory"); \
    }

typedef struct ShapeLightEvent {
    s32 frameTime;
    u32 shape;
    u16 step;
    u8 padA[2];
    ModelLights lights;
} ShapeLightEvent;

void func_00292B20(ScriptWork *base, ShapeLightEvent *param, T6_PrEnt *ctx)
{
    ShpDraw292B20 draw;
    union {
        float f[4];
        u_long128 q;
    } col;
    Wk292B20 *w = SLOT_WORK(Wk292B20, base, ctx, 0);
    s16 *colSrc = SLOT_WORK(s16, base, ctx, 1);
    ShpHdr292B20 *hdr;
    ShpKey292B20 *key;

    if (param->shape == 0xFFFF) {
        return;
    }

    {
        u32 idx = param->lights.levels.classIndex;
        if (idx != 0xFFFFFFFFU) {
            ScriptAxisPair *ref = scriptWorkRef(&param->lights.levels);
            u32 lightLevel = (u8)(u32)(ref->axis[0].position * 128.0);
            u32 baseLevel = (u8)(u32)(ref->axis[1].position * 128.0);
            s32 c;
            T6_ColMgr *mng;

            col.q = 0;
            func_002928A0(base, &param->lights.light[0], col.f);
            func_002928A0(base, &param->lights.light[1], col.f);
            func_002928A0(base, &param->lights.light[2], col.f);
            func_002928A0(base, &param->lights.light[3], col.f);

            mng = ppvMng;
            c = ((colSrc[0] * (s32)baseLevel) >> 7) + (s32)col.f[0] * (s32)lightLevel;
            if (c > 0x7FFF) c = 0x7FFF;
            draw.col[0] = (c * mng->scale[0]) >> 19;
            c = ((colSrc[1] * (s32)baseLevel) >> 7) + (s32)col.f[1] * (s32)lightLevel;
            if (c > 0x7FFF) c = 0x7FFF;
            draw.col[1] = (c * mng->scale[1]) >> 19;
            c = ((colSrc[2] * (s32)baseLevel) >> 7) + (s32)col.f[2] * (s32)lightLevel;
            if (c > 0x7FFF) c = 0x7FFF;
            draw.col[2] = (c * mng->scale[2]) >> 19;
            c = ((colSrc[3] * (s32)baseLevel) >> 7) + (s32)col.f[3] * (s32)lightLevel;
            if (c > 0x7FFF) c = 0x7FFF;
            draw.col[3] = (c * mng->scale[3]) >> 19;
        } else {
            MUL_COL_292B20(draw.col, (u8 *)colSrc, (u8 *)ppvMng->scale);
        }
    }

    {
        DataRef **entry = D_006A3924->tbl + param->shape;
        s32 ofs;
        draw.x18 = 0;
        draw.x08 = 0;
        draw.matA = draw.matB = base->m50;
        draw.flags = 0x80;
        hdr = (ShpHdr292B20 *)*entry;
        key = &hdr->keys[w->frame];
        ofs = key->ofs;
        draw.pkt = D_006A3BCC;
        D_006A3BCC = (void *)func_002CD590((u8 *)hdr + ofs, &draw);
    }
    if (D_006A3BC4 == 0) {
        w->time += param->step;
        if (w->time >= key->dur) {
            u16 prev;
            w->time -= key->dur;
            prev = w->frame;
            w->frame++;
            if (w->frame >= hdr->frames) {
                if (key->flags & 0x80) {
                    w->frame = 0;
                    w->time = 0;
                } else {
                    w->frame = prev;
                    w->time = 0;
                }
            }
        }
    }
}

void func_00292E70(float *a0, float *a1, ScriptWorkRef *ref) {
    u32 idx = ref->classIndex;
    if (idx != 0xFFFFFFFFU) {
        float sp00[4];
        T6_ColMgr *mng = ppvMng;
        PointLightWork *p = (PointLightWork *)(mng->classes[idx].first->data + ref->offset);
        Vec4 *src = p->pos;
        s16 *s = p->color;
        sp00[0] = src->x;
        sp00[1] = src->y;
        sp00[2] = src->z;
        sp00[3] = 1.0f;
        func_002DCE08((void *)a0, (void *)&D_006A3930, (void *)sp00);
        a0[3] = p->radius * mng->pose.scale[0];
        a1[0] = (float)((double)(float)s[0] * (1.0 / 16384.0));
        a1[1] = (float)((double)(float)s[1] * (1.0 / 16384.0));
        a1[2] = (float)((double)(float)s[2] * (1.0 / 16384.0));
        a1[3] = (float)((double)(float)s[3] * (1.0 / 16384.0));
    } else {
        *(u_long128 *)a0 = 0;
        *(u_long128 *)a1 = 0;
        a0[3] = 1.0f;
    }
}

typedef struct {
    float color[4][4];
    float pos[4][4];
    s32 enabled;
    u32 pad84;
    u8 lightLevel;
    u8 baseLevel;
} Ppp3010Work;

void func_00293010(u8 *arg0, ModelEvent *arg1, T6_PrEnt *arg2) {
    ScriptAxisPair *s0;
    Ppp3010Work *s2;
    s32 idx;

    idx = arg1->lights.levels.classIndex;
    if (idx != 0xFFFFFFFF) {
        s2 = SLOT_WORK(Ppp3010Work, arg0, arg2, 0);
        if (s2->enabled != 0) {
            s0 = scriptWorkRef(&arg1->lights.levels);
            s2->lightLevel = func_002EC338(func_002EBC70(func_002ED038(s0->axis[0].position), 128.0));
            s2->baseLevel = func_002EC338(func_002EBC70(func_002ED038(s0->axis[1].position), 128.0));
            func_00292E70(s2->pos[0], s2->color[0], &arg1->lights.light[0]);
            func_00292E70(s2->pos[1], s2->color[1], &arg1->lights.light[1]);
            func_00292E70(s2->pos[2], s2->color[2], &arg1->lights.light[2]);
            func_00292E70(s2->pos[3], s2->color[3], &arg1->lights.light[3]);
        }
    }
}

void func_00293138(void) {
}

void func_00293140(void) {
}

void func_00293148(void) {
    func_00266EA0((ListNode *)&D_0036F1F0); /* DEBT(CAST): ObjTable vs ListNode */
}

void func_00293158(void *unused1, void *unused2) {
}

void func_00293160(void *unused1, void *unused2) {
}

void func_00293168(void) {
}

void *func_00293170(HHead *h, int size) {
    return pppAlloc(h, size);
}

void func_00293190(void) {
}

void func_00293198(void) {
}

void *func_002931A0(void) {
    return D_00370918;
}
