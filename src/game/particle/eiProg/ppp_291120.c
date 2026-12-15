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

void func_002918F0(ScriptWork *base, T6_PrEnt *ctx) {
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

/* Events add to the motion before the current frame is integrated. */
typedef struct LightMotion {
    float acceleration, velocity, value;
} LightMotion;

typedef struct PointLightWork {
    LightMotion radius;
    Vec4 *pos;
    s16 *color; /* four fixed-point channels, 1.0 = 0x4000 */
} PointLightWork;

typedef struct PointLightEvent {
    s32 frameTime;
    LightMotion radius;
} PointLightEvent;

typedef struct LightLevels {
    LightMotion light, base;
} LightLevels;

typedef struct LightLevelsEvent {
    s32 frameTime;
    LightLevels delta;
} LightLevelsEvent;

void func_00291A70(ScriptWork *base, PointLightEvent *event, T6_PrEnt *ctx)
{
    PointLightWork *work = SLOT_WORK(PointLightWork, base, ctx, 0);
    float velocity;

    if (D_006A3BC4 == 0) {
        if (event->frameTime == base->frameTime) {
            work->radius.acceleration += event->radius.acceleration;
            work->pos = SLOT_WORK(Vec4, base, ctx, 1);
            work->color = SLOT_WORK(s16, base, ctx, 2);
            work->radius.velocity += event->radius.velocity;
            work->radius.value += event->radius.value;
        }
        velocity = work->radius.velocity + work->radius.acceleration;
        work->radius.velocity = velocity;
        work->radius.value += velocity;
    }
}

void func_00291B18(ScriptWork *base, T6_PrEnt *ctx) {
    PointLightWork *w = SLOT_WORK(PointLightWork, base, ctx, 0);

    w->radius.acceleration = w->radius.velocity = w->radius.value = 0.0f;
}

void func_00291B40(ScriptWork *base, LightLevelsEvent *event, T6_PrEnt *ctx)
{
    LightLevels *work = SLOT_WORK(LightLevels, base, ctx, 0);
    float first;
    float second;

    if (D_006A3BC4 == 0) {
        if (event->frameTime == base->frameTime) {
            work->light.acceleration += event->delta.light.acceleration;
            work->light.velocity += event->delta.light.velocity;
            work->light.value += event->delta.light.value;
            work->base.acceleration += event->delta.base.acceleration;
            work->base.velocity += event->delta.base.velocity;
            work->base.value += event->delta.base.value;
        }
        first = work->light.velocity + work->light.acceleration;
        second = work->base.velocity + work->base.acceleration;
        work->light.velocity = first;
        work->base.velocity = second;
        work->light.value += first;
        work->base.value += second;
    }
}

void func_00291C10(ScriptWork *base, T6_PrEnt *ctx)
{
    LightLevels *w = SLOT_WORK(LightLevels, base, ctx, 0);

    w->base.acceleration = w->base.velocity = w->base.value =
        w->light.acceleration = w->light.velocity = w->light.value = 0.0f;
}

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
    ParticleUvMotion delta;
    ModelLights lights;
} ModelScrollEvent;

/* The three model event handlers have separate entry points for the same light conversion. */
#define DEFINE_MODEL_LIGHT(name) \
void name(V2Vec4 *pos, V2Vec4 *color, ScriptWorkRef *ref) \
{ \
    PointLightWork *w; \
    Vec4 *source; \
    s16 *channels; \
 \
    if (ref->classIndex != 0xFFFFFFFF) { \
        w = scriptWorkRef(ref); \
        channels = w->color; \
        source = w->pos; \
        pos->vec.x = source->x; \
        pos->vec.y = source->y; \
        pos->vec.z = source->z; \
        pos->vec.w = w->radius.value; \
        color->vec.x = func_002EC440(func_002EBC70(func_002ED038(channels[0]), 1.0 / 16384)); \
        color->vec.y = func_002EC440(func_002EBC70(func_002ED038(channels[1]), 1.0 / 16384)); \
        color->vec.z = func_002EC440(func_002EBC70(func_002ED038(channels[2]), 1.0 / 16384)); \
        color->vec.w = func_002EC440(func_002EBC70(func_002ED038(channels[3]), 1.0 / 16384)); \
    } else { \
        pos->q = 0; \
        color->q = 0; \
        pos->vec.w = 1.0f; \
    } \
}

DEFINE_MODEL_LIGHT(func_00291C40)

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
    PPP_MUL_COL(draw.color.channel, SLOT_WORK(ParticleColor16, base, ctx, 0), ppvMng->scale);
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
        LightLevels *p = scriptWorkRef(&param->lights.levels);
        draw.lightLevel = func_002EC338(func_002EBC70(func_002ED038(p->light.value), 128.0));
        draw.baseLevel = func_002EC338(func_002EBC70(func_002ED038(p->base.value), 128.0));
        func_00291C40(&D_006A3B30.rows[0], &D_006A3B70.rows[0], &param->lights.light[0]);
        func_00291C40(&D_006A3B30.rows[1], &D_006A3B70.rows[1], &param->lights.light[1]);
        func_00291C40(&D_006A3B30.rows[2], &D_006A3B70.rows[2], &param->lights.light[2]);
        func_00291C40(&D_006A3B30.rows[3], &D_006A3B70.rows[3], &param->lights.light[3]);
    }
    draw.workBuffer = D_00303550;
    draw.matrix = base->m50;
    draw.lightColors = D_006A3B70.vectors;
    draw.lightPositions = D_006A3B30.vectors;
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
    PPP_MUL_COL(draw.color.channel, SLOT_WORK(ParticleColor16, base, ctx, 0), ppvMng->scale);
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
        LightLevels *p = scriptWorkRef(&param->lights.levels);
        draw.lightLevel = func_002EC338(func_002EBC70(func_002ED038(p->light.value), 128.0));
        draw.baseLevel = func_002EC338(func_002EBC70(func_002ED038(p->base.value), 128.0));
        func_00292008(&D_006A3B30.rows[0], &D_006A3B70.rows[0], &param->lights.light[0]);
        func_00292008(&D_006A3B30.rows[1], &D_006A3B70.rows[1], &param->lights.light[1]);
        func_00292008(&D_006A3B30.rows[2], &D_006A3B70.rows[2], &param->lights.light[2]);
        func_00292008(&D_006A3B30.rows[3], &D_006A3B70.rows[3], &param->lights.light[3]);
    }
    draw.x0C.word = 0;
    draw.uv.packed = 0;
    draw.x40 = 0;
    draw.workBuffer = D_00303550;
    draw.matrix = base->m50;
    draw.x44 = base->m50;
    draw.lightColors = D_006A3B70.vectors;
    draw.lightPositions = D_006A3B30.vectors;
    draw.localMatrix = base->m10;
    draw.packet = D_006A3BCC;
    D_006A3BCC = op1_md_draw((OmdH *)mdl, &draw);
}

void func_002923C0(ScriptWork *base, T6_PrEnt *ctx)
{
    ParticleUvMotion *w = SLOT_WORK(ParticleUvMotion, base, ctx, 2);

    w->u = w->vu = w->au = w->v = w->vv = w->av = 0.0f;
}

DEFINE_MODEL_LIGHT(func_002923F0)
#undef DEFINE_MODEL_LIGHT

void func_00292558(ScriptWork *base, ModelScrollEvent *param, T6_PrEnt *ctx)
{
    OpMdDrawReq draw;
    ParticleUvMotion *work = SLOT_WORK(ParticleUvMotion, base, ctx, 2);
    OmdH *mdl;
    u32 idx;

    if (D_006A3BC4 == 0) {
        work->vu += work->au;
        work->vv += work->av;
        work->u += work->vu;
        work->v += work->vv;
        if (param->frameTime == base->frameTime) {
            work->u += param->delta.u;
            work->vu += param->delta.vu;
            work->au += param->delta.au;
            work->v += param->delta.v;
            work->vv += param->delta.vv;
            work->av += param->delta.av;
        }
    }
    if (param->model == 0xFFFF) {
        return;
    }
    PPP_MUL_COL(draw.color.channel, SLOT_WORK(ParticleColor16, base, ctx, 0), ppvMng->scale);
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
        LightLevels *p = scriptWorkRef(&param->lights.levels);
        draw.lightLevel = func_002EC338(func_002EBC70(func_002ED038(p->light.value), 128.0));
        draw.baseLevel = func_002EC338(func_002EBC70(func_002ED038(p->base.value), 128.0));
        func_002923F0(&D_006A3B30.rows[0], &D_006A3B70.rows[0], &param->lights.light[0]);
        func_002923F0(&D_006A3B30.rows[1], &D_006A3B70.rows[1], &param->lights.light[1]);
        func_002923F0(&D_006A3B30.rows[2], &D_006A3B70.rows[2], &param->lights.light[2]);
        func_002923F0(&D_006A3B30.rows[3], &D_006A3B70.rows[3], &param->lights.light[3]);
    }
    draw.workBuffer = D_00303550;
    draw.matrix = base->m50;
    draw.lightColors = D_006A3B70.vectors;
    draw.uv.offset.u = (s32)(work->u * 65536.0f);
    draw.lightPositions = D_006A3B30.vectors;
    draw.uv.offset.v = (s32)(work->v * 65536.0f);
    draw.localMatrix = base->m10;
    draw.packet = D_006A3BCC;
    draw.x0C.word = 0;
    draw.x40 = 0;
    draw.x44 = 0;
    D_006A3BCC = op1_md_draw((OmdH *)mdl, &draw);
}

void func_00292880(ScriptWork *base, T6_PrEnt *ctx) {
    ParticleFrameCursor *w = SLOT_WORK(ParticleFrameCursor, base, ctx, 0);

    w->frame.word = 0;
    w->elapsed = 0;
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
    r = src->radius.value;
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
    ParticleFrameCursor *w = SLOT_WORK(ParticleFrameCursor, base, ctx, 0);
    s16 *colSrc = SLOT_WORK(s16, base, ctx, 1);
    ShapeAnimation *hdr;
    ShapeFrame *key;

    if (param->shape == 0xFFFF) {
        return;
    }

    {
        u32 idx = param->lights.levels.classIndex;
        if (idx != 0xFFFFFFFFU) {
            LightLevels *ref = scriptWorkRef(&param->lights.levels);
            u32 lightLevel = (u8)(u32)(ref->light.value * 128.0);
            u32 baseLevel = (u8)(u32)(ref->base.value * 128.0);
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
        *(u64 *)&shapeWork.draw.params = 0; /* DEBT(CAST): preserve the single doubleword clear after the matrix store. */
        shapeWork.draw.matrix = shapeWork.draw.secondMatrix = base->m50;
        shapeWork.draw.flags = 0x80;
        hdr = *entry;
        key = &hdr->frames[w->frame.word];
        ofs = key->offset;
        shapeWork.draw.packet = D_006A3BCC;
        D_006A3BCC = func_002CD590((u8 *)hdr + ofs, &shapeWork.draw);
    }
    if (D_006A3BC4 == 0) {
        w->elapsed += param->step;
        if (w->elapsed >= key->duration) {
            u16 prev;
            w->elapsed -= key->duration;
            prev = w->frame.word;
            w->frame.word++;
            if (w->frame.word >= hdr->packetCount) {
                if (key->flags & 0x80) {
                    w->frame.word = 0;
                    w->elapsed = 0;
                } else {
                    w->frame.word = prev;
                    w->elapsed = 0;
                }
            }
        }
    }
}

void func_00292E70(V2Vec4 *position, V2Vec4 *color, ScriptWorkRef *ref) {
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
        func_002DCE08(position->f, &D_006A3930, sp00);
        position->f[3] = p->radius.value * mng->pose.scale[0];
        color->f[0] = (float)((double)(float)s[0] * (1.0 / 16384.0));
        color->f[1] = (float)((double)(float)s[1] * (1.0 / 16384.0));
        color->f[2] = (float)((double)(float)s[2] * (1.0 / 16384.0));
        color->f[3] = (float)((double)(float)s[3] * (1.0 / 16384.0));
    } else {
        position->q = 0;
        color->q = 0;
        position->f[3] = 1.0f;
    }
}

typedef struct {
    V2Vec4 color[4];
    V2Vec4 pos[4];
    s32 enabled;
    u32 pad84;
    u8 lightLevel;
    u8 baseLevel;
} ModelLightWork;

void func_00293010(ScriptWork *base, ModelEvent *event, T6_PrEnt *ctx) {
    LightLevels *levels;
    ModelLightWork *work;
    s32 idx;

    idx = event->lights.levels.classIndex;
    if (idx != 0xFFFFFFFF) {
        work = SLOT_WORK(ModelLightWork, base, ctx, 0);
        if (work->enabled != 0) {
            levels = scriptWorkRef(&event->lights.levels);
            work->lightLevel = func_002EC338(func_002EBC70(func_002ED038(levels->light.value), 128.0));
            work->baseLevel = func_002EC338(func_002EBC70(func_002ED038(levels->base.value), 128.0));
            func_00292E70(&work->pos[0], &work->color[0], &event->lights.light[0]);
            func_00292E70(&work->pos[1], &work->color[1], &event->lights.light[1]);
            func_00292E70(&work->pos[2], &work->color[2], &event->lights.light[2]);
            func_00292E70(&work->pos[3], &work->color[3], &event->lights.light[3]);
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
