/* tu_313 0x291120-0x2931b0: medium; ~ppp (config/tu_map.tsv) */
/* Module guess: event-script VM / field-event runtime (no __FILE__ string found for this range). */
#include "common.h"
#include "ffx/model_draw.h"
#include "vu0.h"
#include "ffx/r6.h"
#include "ffx/w9.h"
#include "ffx/q6.h"
#include "ffx/u4.h"
#include "ffx/t6.h"
#include "ffx/v6.h"

void func_002DCFD8(void *dst, const void *src, float divisor);

typedef struct KeOfsPtKey {
    int frameTime;
    u8 pad4[0xC];
    float translationDelta[3];
    u8 pad1C[4];
    float pivotOffset[3];
    u32 model;
} KeOfsPtKey;

typedef struct KeOfsPtWork {
    Vec4 translation;
    Vec4 center;
    Vec4 pivotOffset;
} KeOfsPtWork;

/* Mean of the face centers. Each face has the same weight. */
static inline void KeOfsPtCenter(Vec4 *out, OmdH *h)
{
    Vec4 sum;
    Vec4 c;
    OmdPrimH *g;
    OmdPrimH *next;
    T6_LtPt *vb;
    int left;
    int i;

    c.w = 0.0f;
    sum.x = sum.y = sum.z = sum.w = 0.0f;
    g = omdPrimitives(h);
    vb = omdVertices(h);
    left = h->pc;
    if (left > 0) {
        do {
            next = g + 1;
            switch (g->ptype) {
            case OMD_G3: {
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
                next = (OmdPrimH *)p;
                break;
            }
            case OMD_GT3: {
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
                next = (OmdPrimH *)p;
                break;
            }
            case OMD_G4: {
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
                next = (OmdPrimH *)p;
                break;
            }
            case OMD_GT4: {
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
                next = (OmdPrimH *)p;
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
    OmdH *h;

    if (D_006A3BC4 != 0) {
        return;
    }
    if (base->frameTime != key->frameTime) {
        return;
    }
    if (base->frameTime == 0) {
        if (key->model == 0xFFFF) {
            return;
        }
        h = D_006A3924->res[key->model].shape;
        KeOfsPtCenter(&w->center, h);
    }
    w->translation.x += key->translationDelta[0];
    w->translation.y += key->translationDelta[1];
    w->translation.z += key->translationDelta[2];
    w->pivotOffset.x = key->pivotOffset[0];
    w->pivotOffset.y = key->pivotOffset[1];
    w->pivotOffset.z = key->pivotOffset[2];
}

void func_002918F0(char *base, T6_PrEnt *ctx) {
    KeOfsPtWork *w = SLOT_WORK(KeOfsPtWork, base, ctx, 0);

    w->pivotOffset.w = w->translation.x = w->translation.y = w->translation.z = 0.0f;
}

void func_00291918(void) {
}

/* Rotate and scale around the model center plus the scripted pivot offset. */
void pppKeOfsMatXYZ(ScriptWork *base, void *event, T6_PrEnt *ctx)
{
    Vec4 pivot;
    Vec4 transformed;
    Vec4 *matrix = base->m10;
    s32 *slots = ctx->slot;
    s32 scaleOffset = slots[2];
    register s32 workOffset __asm__("$18") = slots[0]; /* DEBT(REG): start the pivot offset in s2. */
    s32 angleOffset = slots[1];
    Vec4 *scale;
    register KeOfsPtWork *work __asm__("$18"); /* DEBT(REG): reuse s2 for the resolved pivot. */
    Vec4 *row;
    float zero;
    float one;
    Vec4 *offset;
    Vec4 *sum;
    Vec4 *center;
    register float scaleZ __asm__("$f1"); /* DEBT(REG): z scale crosses into the VU through f1. */

    scaleOffset += sizeof(ScriptWork);
    workOffset += sizeof(ScriptWork);
    /* DEBT(ORDER): compute both work offsets before adding the object base. */
    __asm__("" : "+r"(scaleOffset), "+r"(workOffset), "+r"(angleOffset));
    scale = (Vec4 *)((char *)base + scaleOffset);
    angleOffset += sizeof(ScriptWork);
    /* DEBT(ORDER): form the rotation address in the delay slot of the call. */
    __asm__("" : "+r"(scale), "+r"(angleOffset) : "r"(workOffset));
    work = (KeOfsPtWork *)((char *)base + workOffset);
    __asm__("" : "+r"(work), "+r"(angleOffset)); /* DEBT(ORDER): finish resolving the pivot first. */
    pppGetRotMatrixXYZ(matrix, (s32 *)((char *)base + angleOffset));
    VU0_QMTC2_NI(9, scale->x);
    VU0_LQC2(10, 0, matrix);
    VU0_OP("vmulx.xyz $vf10, $vf10, $vf9x");
    VU0_SQC2(10, 0, matrix);

    row = &matrix[1];
    VU0_QMTC2_NI(9, scale->y);
    VU0_LQC2(10, 0, row);
    VU0_OP("vmulx.xyz $vf10, $vf10, $vf9x");
    VU0_SQC2(10, 0, row);

    scaleZ = scale->z;
    row = &matrix[2];
    VU0_QMTC2_NI(9, scaleZ);
    VU0_LQC2(10, 0, row);
    VU0_OP("vmulx.xyz $vf10, $vf10, $vf9x");
    VU0_SQC2(10, 0, row);

    one = 1.0f;
    center = &work->center;
    zero = 0.0f;
    offset = &work->pivotOffset;
    base->position.w = one;
    __asm__ volatile("" : "+r"(offset) : : "memory"); /* DEBT(ORDER): set W before clearing XYZ. */
    sum = &pivot;
    __asm__("" : "+r"(sum), "+f"(zero)); /* DEBT(ORDER): prepare the output before the translation stores. */
    base->position.x = zero;
    base->position.z = zero;
    __asm__ volatile("" : "+f"(zero) : "r"(sum), "r"(center), "r"(offset) : "memory"); /* DEBT(ORDER): store y in the vector add delay slot. */
    base->position.y = zero;
    func_002DD020(sum, center, offset);
    func_002DCE08(&transformed, matrix, &pivot);
    base->position.x = (pivot.x + work->translation.x) - transformed.x;
    base->position.y = (pivot.y + work->translation.y) - transformed.y;
    base->position.z = (pivot.z + work->translation.z) - transformed.z;
    base->position.w = one;
}

void func_00291A70(ScriptWork *base, ScriptAxisEvent *event, T6_PrEnt *ctx)
{
    ScriptAxisWork *work = SLOT_WORK(ScriptAxisWork, base, ctx, 0);
    float velocity;

    if (D_006A3BC4 == 0) {
        if (event->owner == base->frameTime) {
            work->axis.acceleration += event->delta[0][0];
            work->velocitySource = SLOT_WORK(void, base, ctx, 1);
            work->positionSource = SLOT_WORK(void, base, ctx, 2);
            work->axis.velocity += event->delta[0][1];
            work->axis.position += event->delta[0][2];
        }
        velocity = work->axis.velocity + work->axis.acceleration;
        work->axis.velocity = velocity;
        work->axis.position += velocity;
    }
}

void func_00291B18(char *base, T6_PrEnt *ctx) {
    ScriptAxisWork *w = SLOT_WORK(ScriptAxisWork, base, ctx, 0);

    w->axis.acceleration = w->axis.velocity = w->axis.position = 0.0f;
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
    ScriptAxisPair *w = SLOT_WORK(ScriptAxisPair, base, ctx, 0);

    w->axis[1].acceleration = w->axis[1].velocity = w->axis[1].position =
        w->axis[0].acceleration = w->axis[0].velocity = w->axis[0].position = 0.0f;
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
        w = scriptWorkRef(ref); \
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
    OpMdDrawReq draw;
    OmdH *mdl;
    u32 idx;

    if (param->model == 0xFFFF) {
        return;
    }
    PPP_MUL_COL(draw.color.channel, SLOT_WORK(u8, base, ctx, 0), ppvMng->scale);
    if (draw.color.channel[3] == 0) {
        return;
    }
    {
        T6_LtRes *res = &D_006A3924->res[param->model];
        mdl = res->shape;
    }
    if (mdl->flag & 1) {
        draw.flags = 0xC0;
    } else {
        draw.flags = 0x4C;
    }
    if (!(mdl->flag & 2)) {
        draw.flags |= 0x10;
    }
    draw.drawId = omdDrawId(mdl);
    draw.x0A = 0;
    draw.x1C = ppvMng->w78;
    draw.geometry.tables.points = base->pts;
    draw.geometry.tables.normals = base->normals;
    idx = param->lights.levels.classIndex;
    if (idx != 0xFFFFFFFFU) {
        ScriptAxisPair *p = scriptWorkRef(&param->lights.levels);
        draw.lightLevel = func_002EC338(func_002EBC70(func_002ED038(p->axis[0].position), 128.0));
        draw.baseLevel = func_002EC338(func_002EBC70(func_002ED038(p->axis[1].position), 128.0));
        func_00291C40(&D_006A3B30[0], &D_006A3B70[0], &param->lights.light[0]);
        func_00291C40(&D_006A3B30[1], &D_006A3B70[1], &param->lights.light[1]);
        func_00291C40(&D_006A3B30[2], &D_006A3B70[2], &param->lights.light[2]);
        func_00291C40(&D_006A3B30[3], &D_006A3B70[3], &param->lights.light[3]);
    }
    draw.workBuffer = D_00303550;
    draw.matrix = base->m50;
    draw.lightColors = D_006A3B70;
    draw.lightPositions = D_006A3B30;
    draw.localMatrix = base->m10;
    draw.packet = D_006A3BCC;
    draw.x0C.word = 0;
    draw.uv.packed = 0;
    draw.x40 = 0;
    draw.x44 = 0;
    D_006A3BCC = op1_md_draw((OmdH *)mdl, &draw);
}

DEFINE_MODEL_LIGHT(func_00292008)

void func_00292170(ScriptWork *base, ModelDrawEvent *param, T6_PrEnt *ctx)
{
    OpMdDrawReq draw;
    OmdH *mdl;
    u32 idx;

    if (param->model == 0xFFFF) {
        return;
    }
    PPP_MUL_COL(draw.color.channel, SLOT_WORK(u8, base, ctx, 0), ppvMng->scale);
    if (draw.color.channel[3] == 0) {
        return;
    }
    draw.flags = 0xC0;
    {
        T6_LtRes *res = &D_006A3924->res[param->model];
        mdl = res->shape;
    }
    if (!(mdl->flag & 2)) {
        draw.flags |= 0x10;
    }
    draw.x0A = 0;
    draw.drawId = param->drawId;
    draw.x1C = ppvMng->w78;
    draw.geometry.tables.points = base->pts;
    draw.geometry.tables.normals = base->normals;
    idx = param->lights.levels.classIndex;
    if (idx != 0xFFFFFFFFU) {
        ScriptAxisPair *p = scriptWorkRef(&param->lights.levels);
        draw.lightLevel = func_002EC338(func_002EBC70(func_002ED038(p->axis[0].position), 128.0));
        draw.baseLevel = func_002EC338(func_002EBC70(func_002ED038(p->axis[1].position), 128.0));
        func_00292008(&D_006A3B30[0], &D_006A3B70[0], &param->lights.light[0]);
        func_00292008(&D_006A3B30[1], &D_006A3B70[1], &param->lights.light[1]);
        func_00292008(&D_006A3B30[2], &D_006A3B70[2], &param->lights.light[2]);
        func_00292008(&D_006A3B30[3], &D_006A3B70[3], &param->lights.light[3]);
    }
    draw.x0C.word = 0;
    draw.uv.packed = 0;
    draw.x40 = 0;
    draw.workBuffer = D_00303550;
    draw.matrix = base->m50;
    draw.x44 = base->m50;
    draw.lightColors = D_006A3B70;
    draw.lightPositions = D_006A3B30;
    draw.localMatrix = base->m10;
    draw.packet = D_006A3BCC;
    D_006A3BCC = op1_md_draw((OmdH *)mdl, &draw);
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
    OpMdDrawReq draw;
    float *work = SLOT_WORK(float, base, ctx, 2);
    OmdH *mdl;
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
    PPP_MUL_COL(draw.color.channel, SLOT_WORK(u8, base, ctx, 0), ppvMng->scale);
    if (draw.color.channel[3] == 0) {
        return;
    }
    {
        T6_LtRes *res = &D_006A3924->res[param->model];
        mdl = res->shape;
    }
    if (mdl->flag & 1) {
        draw.flags = 0xC0;
    } else {
        draw.flags = 0x4C;
    }
    if (!(mdl->flag & 2)) {
        draw.flags |= 0x10;
    }
    draw.drawId = omdDrawId(mdl);
    draw.x0A = 0;
    draw.x1C = ppvMng->w78;
    draw.geometry.tables.points = base->pts;
    draw.geometry.tables.normals = base->normals;
    idx = param->lights.levels.classIndex;
    if (idx != 0xFFFFFFFFU) {
        ScriptAxisPair *p = scriptWorkRef(&param->lights.levels);
        draw.lightLevel = func_002EC338(func_002EBC70(func_002ED038(p->axis[0].position), 128.0));
        draw.baseLevel = func_002EC338(func_002EBC70(func_002ED038(p->axis[1].position), 128.0));
        func_002923F0(&D_006A3B30[0], &D_006A3B70[0], &param->lights.light[0]);
        func_002923F0(&D_006A3B30[1], &D_006A3B70[1], &param->lights.light[1]);
        func_002923F0(&D_006A3B30[2], &D_006A3B70[2], &param->lights.light[2]);
        func_002923F0(&D_006A3B30[3], &D_006A3B70[3], &param->lights.light[3]);
    }
    draw.workBuffer = D_00303550;
    draw.matrix = base->m50;
    draw.lightColors = D_006A3B70;
    draw.uv.offset.u = (s32)(work[0] * 65536.0f);
    draw.lightPositions = D_006A3B30;
    draw.uv.offset.v = (s32)(work[3] * 65536.0f);
    draw.localMatrix = base->m10;
    draw.packet = D_006A3BCC;
    draw.x0C.word = 0;
    draw.x40 = 0;
    draw.x44 = 0;
    D_006A3BCC = op1_md_draw((OmdH *)mdl, &draw);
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
    ShapeDrawWork shapeWork;
    union {
        float f[4];
        u_long128 q;
    } col;
    Wk292B20 *w = SLOT_WORK(Wk292B20, base, ctx, 0);
    s16 *colSrc = SLOT_WORK(s16, base, ctx, 1);
    ShapeAnimation *hdr;
    ShapeFrame *key;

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
            shapeWork.draw.color.channel[0] = (c * mng->scale[0]) >> 19;
            c = ((colSrc[1] * (s32)baseLevel) >> 7) + (s32)col.f[1] * (s32)lightLevel;
            if (c > 0x7FFF) c = 0x7FFF;
            shapeWork.draw.color.channel[1] = (c * mng->scale[1]) >> 19;
            c = ((colSrc[2] * (s32)baseLevel) >> 7) + (s32)col.f[2] * (s32)lightLevel;
            if (c > 0x7FFF) c = 0x7FFF;
            shapeWork.draw.color.channel[2] = (c * mng->scale[2]) >> 19;
            c = ((colSrc[3] * (s32)baseLevel) >> 7) + (s32)col.f[3] * (s32)lightLevel;
            if (c > 0x7FFF) c = 0x7FFF;
            shapeWork.draw.color.channel[3] = (c * mng->scale[3]) >> 19;
        } else {
            MUL_COL_292B20(shapeWork.draw.color.channel, (u8 *)colSrc, (u8 *)ppvMng->scale);
        }
    }

    {
        ShapeAnimation **entry = D_006A3924->tbl + param->shape;
        s32 ofs;
        shapeWork.draw.field18 = 0;
        *(u64 *)shapeWork.draw.params = 0; /* DEBT(CAST): preserve the aligned 64-bit store after the frame lookup. */
        shapeWork.draw.matrix = shapeWork.draw.secondMatrix = base->m50;
        shapeWork.draw.flags = 0x80;
        hdr = *entry;
        key = &hdr->frames[w->frame];
        ofs = key->offset;
        shapeWork.draw.packet = D_006A3BCC;
        D_006A3BCC = func_002CD590((u8 *)hdr + ofs, &shapeWork.draw);
    }
    if (D_006A3BC4 == 0) {
        w->time += param->step;
        if (w->time >= key->duration) {
            u16 prev;
            w->time -= key->duration;
            prev = w->frame;
            w->frame++;
            if (w->frame >= hdr->packetCount) {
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
    func_00266EA0(&D_0036F1F0);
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
