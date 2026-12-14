/* tu_310 0x28b480-0x28d740: low; ~ppp (config/tu_map.tsv) */
/* Module guess: event-script VM / field-event runtime (no __FILE__ string found for this range). */
#include "common.h"
#include "ffx/w9.h"
#include "ffx/q6.h"
#include "ffx/t6.h"
#include "ffx/r6.h" /* needed by t6.h (R6Fvec) */
#include "ffx/u4.h"
#include "ffx/v6.h"

void pppKeLnsLpDraw(ScriptWork *base, ParticleLensMessage *msg, T6_PrEnt *ctx)
{
    ParticleLensWork *w = SLOT_WORK(ParticleLensWork, base, ctx, 0);
    Qword v;
    ParticleLensUpdate req;

    if (msg->id == base->frameTime) {
        w->range += msg->rangeDelta;
        w->rangeBias = msg->rangeBias;
        w->direction.angularLimit += msg->angularDelta;
        w->directional = msg->directional;
    }
    if (w->directional != 0) {
        v.ul128 = 0;
        v.f32[2] = 1.0f;
        v.f32[3] = 1.0f;
        func_002DCE08(v.f32, base->m10, v.f32);
        func_00282798(&w->direction, v.f32);
    }
    w->position[0] = base->position.x;
    w->position[1] = base->position.y;
    w->position[2] = base->position.z;
    req.position = &base->position;
    req.view = D_006A39B0;
    req.projection = D_006A3A70;
    req.work = w;
    KeLnsLp_Update(&req);
}

void func_0028B578(char *base, T6_PrEnt *ctx) {
    ParticleLensWork *w = SLOT_WORK(ParticleLensWork, base, ctx, 0);

    func_0027F928(w);
    w->direction.angularLimit = 0.0f;
    w->range = 0.0f;
}

void func_0028B5B8(char *base, T6_PrEnt *ctx) {
    ParticleLensWork *w = SLOT_WORK(ParticleLensWork, base, ctx, 0);

    w->direction.angularLimit = 0.0f;
    w->range = 0.0f;
}

void func_0028B5D8(ScriptWork *base, ScriptMsg *msg, T6_PrEnt *ctx) {
    AttachWork *w = SLOT_WORK(AttachWork, base, ctx, 0);
    ShapeAnimation **p;

    if (msg->id == base->frameTime) {
        w->lens = SLOT_WORK(ParticleLensWork, base, ctx, 1);
        if (msg->idx == 0xFFFF) {
            w->anim = 0;
        } else {
            p = D_006A3924->tbl + msg->idx;
            if (p != w->anim) {
                w->anim = p;
                w->cursor.elapsed = (*p)->frames[0].duration;
                w->cursor.frame.index = 0;
            }
        }
    }
}

void func_0028B658(ScriptWork *base, ParticleAttachMessage *msg, T6_PrEnt *ctx)
{
    T6_ColMgr *mgr = ppvMng;
    ParticleAttachDraw req;

    func_0028B5D8(base, &msg->animation, ctx);
    req.color.channel[0] = (msg->color[0] * ppvMng->scale[0]) >> 12;
    req.color.channel[1] = (msg->color[1] * ppvMng->scale[1]) >> 12;
    req.color.channel[2] = (msg->color[2] * ppvMng->scale[2]) >> 12;
    req.color.channel[3] = (msg->color[3] * ppvMng->scale[3]) >> 12;
    req.matrix = D_006A3A70;
    req.scale = msg->scale;
    req.axisScale = mgr->pose.scale;
    req.work = SLOT_WORK(void, base, ctx, 0);
    func_0027FD60(&req, 0);
}

void func_0028B740(char *base, T6_PrEnt *ctx) {
    func_0027FF00(SLOT_WORK(AttachWork, base, ctx, 0));
}

void func_0028B758(ScriptWork *base, ParticleLineMessage *msg, T6_PrEnt *ctx) {
    KeLnsSlot *w = SLOT_WORK(KeLnsSlot, base, ctx, 0);
    ShapeAnimation **p;

    if (msg->draw.animation.id == base->frameTime) {
        w->lens = SLOT_WORK(ParticleLensWork, base, ctx, 1);
        if (msg->draw.animation.idx == 0xFFFF) {
            w->anim = 0;
        } else {
            p = D_006A3924->tbl + msg->draw.animation.idx;
            if (p != w->anim) {
                func_0027FC48(w, p, msg->seed);
            }
        }
        w->spacing = msg->spacing;
        w->start = msg->start;
        w->invertAlpha = msg->invertAlpha;
    }
}

void func_0028B808(ScriptWork *base, ParticleLineMessage *msg, T6_PrEnt *ctx)
{
    T6_ColMgr *mgr = ppvMng;
    ParticleLineDraw req;

    func_0028B758(base, msg, ctx);
    req.color.channel[0] = (msg->draw.color[0] * ppvMng->scale[0]) >> 12;
    req.color.channel[1] = (msg->draw.color[1] * ppvMng->scale[1]) >> 12;
    req.color.channel[2] = (msg->draw.color[2] * ppvMng->scale[2]) >> 12;
    req.color.channel[3] = (msg->draw.color[3] * ppvMng->scale[3]) >> 12;
    req.scale = msg->draw.scale;
    req.length = msg->length;
    req.matrix = D_006A3A70;
    req.axisScale = mgr->pose.scale;
    req.slot = SLOT_WORK(void, base, ctx, 0);
    func_0027F960(&req, 0);
}

void func_0028B900(char *base, T6_PrEnt *ctx) {
    KeLnsSlot *w = SLOT_WORK(KeLnsSlot, base, ctx, 0);

    func_0027FD48(w);
    w->count = 4;
}

void func_0028B940(ScriptWork *base, ScriptMsg *msg, T6_PrEnt *ctx) {
    AttachWork *w = SLOT_WORK(AttachWork, base, ctx, 0);
    ShapeAnimation **p;

    if (msg->id == base->frameTime) {
        w->lens = SLOT_WORK(ParticleLensWork, base, ctx, 1);
        if (msg->idx == 0xFFFF) {
            w->anim = 0;
        } else {
            p = D_006A3924->tbl + msg->idx;
            if (p != w->anim) {
                func_00280150(w, p);
            }
        }
    }
}

void func_0028B9B8(ScriptWork *base, ParticleTimedMessage *msg, T6_PrEnt *ctx)
{
    T6_ColMgr *mgr = ppvMng;
    ParticleTimedDraw req;

    func_0028B940(base, &msg->draw.animation, ctx);
    req.color.channel[0] = (msg->draw.color[0] * ppvMng->scale[0]) >> 12;
    req.color.channel[1] = (msg->draw.color[1] * ppvMng->scale[1]) >> 12;
    req.color.channel[2] = (msg->draw.color[2] * ppvMng->scale[2]) >> 12;
    req.color.channel[3] = (msg->draw.color[3] * ppvMng->scale[3]) >> 12;
    req.duration = msg->duration;
    req.mode = msg->mode;
    req.scale = msg->draw.scale;
    req.matrix = D_006A3A70;
    req.axisScale = mgr->pose.scale;
    req.work = SLOT_WORK(void, base, ctx, 0);
    func_0027FF18(&req, 0);
}

void func_0028BAB0(char *base, T6_PrEnt *ctx) {
    func_00280168(SLOT_WORK(AttachWork, base, ctx, 0));
}

void func_0028BAC8(ScriptWork *base, ScriptMsg *msg, T6_PrEnt *ctx) {
    AttachWork *w = SLOT_WORK(AttachWork, base, ctx, 0);
    ShapeAnimation **p;

    if (msg->id == base->frameTime) {
        w->lens = SLOT_WORK(ParticleLensWork, base, ctx, 1);
        if (msg->idx == 0xFFFF) {
            w->anim = 0;
        } else {
            p = D_006A3924->tbl + msg->idx;
            if (p != w->anim) {
                w->anim = p;
                w->cursor.elapsed = (*p)->frames[0].duration;
                w->cursor.frame.index = 0;
            }
        }
    }
}

void func_0028BB48(ScriptWork *base, ParticleTimedMessage *msg, T6_PrEnt *ctx)
{
    T6_ColMgr *mgr = ppvMng;
    ParticleTimedDraw req;

    func_0028BAC8(base, &msg->draw.animation, ctx);
    req.color.channel[0] = (msg->draw.color[0] * ppvMng->scale[0]) >> 12;
    req.color.channel[1] = (msg->draw.color[1] * ppvMng->scale[1]) >> 12;
    req.color.channel[2] = (msg->draw.color[2] * ppvMng->scale[2]) >> 12;
    req.color.channel[3] = (msg->draw.color[3] * ppvMng->scale[3]) >> 12;
    req.scale = msg->draw.scale;
    req.matrix = D_006A3A70;
    req.duration = msg->duration;
    req.mode = msg->mode;
    req.axisScale = mgr->pose.scale;
    req.work = SLOT_WORK(void, base, ctx, 0);
    func_00280180(&req, 0);
}

void func_0028BC40(char *base, T6_PrEnt *ctx) {
    func_002803A8(SLOT_WORK(AttachWork, base, ctx, 0));
}

void pppKeLnsLpTDraw(ScriptWork *base, ParticleLensSampleMessage *msg, T6_PrEnt *ctx)
{
    ParticleLensEmitter *w;
    float v[4];

    pppKeLnsLpDraw(base, &msg->lens, ctx);
    w = SLOT_WORK(ParticleLensEmitter, base, ctx, 0);
    if (msg->sample.id == base->frameTime) {
        w->sampleWidth = msg->sample.width << 3;
        w->sampleHeight = msg->sample.height << 2;
        w->work.intervalMinusOne = msg->sample.intervalMinusOne;
    }
    v[0] = 0.0f;
    v[1] = 0.0f;
    v[2] = 0.0f;
    v[3] = 1.0f;
    func_002DCE08(v, base->m50, v);
    func_002DD068(w->projected.vector, v, 1.0f / v[3]);
    w->projected.stamped.frame = D_0036F1F0.u.head.frame;
}

typedef struct {
    unsigned long FBP : 9;
    unsigned long pad09 : 7;
    unsigned long FBW : 6;
    unsigned long pad22 : 2;
    unsigned long PSM : 6;
    unsigned long pad30 : 2;
    unsigned long FBMSK : 32;
} GsFrameBD28;

typedef struct {
    unsigned long ZBP : 9;
    unsigned long pad09 : 15;
    unsigned long PSM : 4;
    unsigned long pad28 : 4;
    unsigned long ZMSK : 1;
    unsigned long pad33 : 31;
} GsZbufBD28;

typedef struct {
    unsigned long OFX : 16;
    unsigned long pad16 : 16;
    unsigned long OFY : 16;
    unsigned long pad48 : 16;
} GsXyoffsetBD28;

typedef struct {
    unsigned long SCAX0 : 11;
    unsigned long pad11 : 5;
    unsigned long SCAX1 : 11;
    unsigned long pad27 : 5;
    unsigned long SCAY0 : 11;
    unsigned long pad43 : 5;
    unsigned long SCAY1 : 11;
    unsigned long pad59 : 5;
} GsScissorBD28;

typedef struct {
    GsFrameBD28 frame1;
    u64 frame1addr;
    GsZbufBD28 zbuf1;
    u64 zbuf1addr;
    GsXyoffsetBD28 xyoffset1;
    u64 xyoffset1addr;
    GsScissorBD28 scissor1;
    u64 scissor1addr;
} GsDrawEnvBD28;

void func_002DD0E8(void *out, void *in);
void func_002B39C0(int size);

void func_0028BD28(void *context, int index, int frame)
{
    ParticleLensEmitter *w = context;
    int v0[4];
    int v10[4];
    int rect1[4];
    int rect2[4];
    u_long128 store_img[7];
    int i;
    int d0;
    int d1;
    u8 *db;
    GsDrawEnvBD28 *s1;
    int s6;
    int s7;
    int s2;
    int s5;
    int s4;
    int s0_h;
    float f20;
    u8 *p;
    int z;
    int j;
    int b8c;
    int div;

    /* DEBT(ORDER): separate the slot base from the incoming pointer for rectangle load scheduling. */
    __asm__("" : "+r"(w));
    if (w->projected.stamped.frame != D_0036F1F0.u.head.frame) {
        w->work.basis.offset.intensity = 0.0f;
        return;
    }
    if (w->work.basis.offset.intensity == 0.0f) {
        return;
    }
    div = w->work.intervalMinusOne + 1;
    b8c = w->work.phase;
    i = div;
    if ((b8c % div) != (frame % div)) {
        w->work.basis.offset.intensity *= w->work.attenuation;
        return;
    }
    db = (u8 *)Sg_GetDBuffDC(&i);
    s1 = (GsDrawEnvBD28 *)((i & 1) ? (db + 0x1D0) : (db + 0x60));
    s6 = s1->xyoffset1.OFY;
    s7 = s1->xyoffset1.OFX;
    rect2[0] = s1->scissor1.SCAX0;
    rect2[1] = s1->scissor1.SCAY0;
    rect2[2] = s1->scissor1.SCAX1;
    rect2[3] = s1->scissor1.SCAY1;
    rect2[0] = s7 + (rect2[0] << 4);
    rect2[1] = s6 + (rect2[1] << 4);
    rect2[2] = s7 + ((rect2[2] + 1) << 4);
    rect2[3] = s6 + ((rect2[3] + 1) << 4);
    func_002DD0E8(v10, w->projected.vector);
    d0 = w->sampleWidth;
    d1 = w->sampleHeight;
    rect1[0] = v10[0] - (d0 << 3);
    rect1[2] = v10[0] + (d0 << 3);
    rect1[1] = v10[1] - (d1 << 3);
    rect1[3] = v10[1] + (d1 << 3);
    if (rect1[0] < rect2[0]) {
        rect1[0] = rect2[0];
    } else if (rect1[0] > rect2[2]) {
        rect1[0] = rect2[2];
    }
    if (rect1[1] < rect2[1]) {
        rect1[1] = rect2[1];
    } else if (rect1[1] > rect2[3]) {
        rect1[1] = rect2[3];
    }
    if (rect1[2] < rect2[0]) {
        rect1[2] = rect2[0];
    } else if (rect1[2] > rect2[2]) {
        rect1[2] = rect2[2];
    }
    if (rect1[3] < rect2[1]) {
        rect1[3] = rect2[1];
    } else if (rect1[3] > rect2[3]) {
        rect1[3] = rect2[3];
    }
    s2 = (rect1[2] - rect1[0] + 0xF) >> 4;
    s5 = (rect1[3] - rect1[1] + 0xF) >> 4;
    if (s2 <= 0 || s5 <= 0) {
        w->work.basis.offset.intensity = 0.0f;
        w->work.attenuation = 0.0f;
        return;
    }
    s4 = (s2 + 7) & ~7;
    s7 = (rect1[0] - s7) >> 4;
    s0_h = (s5 + 3) & ~3;
    s6 = (rect1[1] - s6) >> 4;
    f20 = 0.0f;
    p = (u8 *)func_002B3888(0x3060);
    ((void (*)(void *, u16, u16, int, s16, s16, s16, s16))func_002DAB10)(
        store_img, s1->zbuf1.ZBP << 5, s1->frame1.FBW, 0x31, s7, s6, s4, s0_h);
    p += 0x60;
    func_002F8660(0);
    func_002DADD0((struct GsStoreImage *)store_img, (u_long128 *)p);
    func_002DA610(0, 0);
    z = v10[2] >> 4;
    for (i = 0; i < s5; i++) {
        for (j = 0; j < s2; j++) {
            u32 px = p[0] | (p[1] << 8) | (p[2] << 16);
            if (px < (u32)z) {
                f20 += 1.0f;
            }
            p += 3;
        }
        p += (s4 - s2) * 3;
    }
    func_002B39C0(0x3060);
    f20 /= (float)(d0 * d1);
    w->work.attenuation = f20;
    w->work.basis.offset.intensity *= f20;
}

void func_0028C150(char *base, T6_PrEnt *ctx) {
    ParticleLensEmitter *w = SLOT_WORK(ParticleLensEmitter, base, ctx, 0);

    func_0027F928(&w->work);
    w->work.direction.angularLimit = 0.0f;
    w->work.range = 0.0f;
    w->work.phase = D_003730E4;
    w->sampleWidth = 0;
    w->sampleHeight = 0;
    w->work.intervalMinusOne = 2;
    func_00266EB8(&D_0036F1F0, &w->node, func_0028BD28, w);
    w->projected.stamped.frame = ~D_0036F1F0.u.head.frame;
    D_003730E4++;
}

void func_0028C1F0(char *base, T6_PrEnt *ctx) {
    ParticleLensEmitter *w = SLOT_WORK(ParticleLensEmitter, base, ctx, 0);

    w->work.direction.angularLimit = 0.0f;
    w->work.range = 0.0f;
}

void func_0028C210(char *base, T6_PrEnt *ctx) {
    func_00266EE8(&D_0036F1F0, &SLOT_WORK(ParticleLensEmitter, base, ctx, 0)->node);
}

void func_0028C230(ScriptWork *base, ParticleAttachMessage *msg, T6_PrEnt *ctx)
{
    T6_ColMgr *mgr = ppvMng;
    ParticleAttachEmitter *w = SLOT_WORK(ParticleAttachEmitter, base, ctx, 0);

    func_0028B5D8(base, &msg->animation, ctx);
    if (msg->animation.id == base->frameTime) {
        w->scale = msg->scale;
    }
    w->color.channel[0] = (msg->color[0] * ppvMng->scale[0]) >> 12;
    w->color.channel[1] = (msg->color[1] * ppvMng->scale[1]) >> 12;
    w->color.channel[2] = (msg->color[2] * ppvMng->scale[2]) >> 12;
    w->color.channel[3] = (msg->color[3] * ppvMng->scale[3]) >> 12;
    func_002DD0B0(w->axisScale, mgr->pose.scale);
}

void func_0028C310(void *context, int index, int frame) {
    ParticleAttachEmitter *o = context;
    ParticleAttachDraw req;

    req.work = &o->work;
    req.color.word = o->color.word;
    req.scale = o->scale;
    req.matrix = D_006A3A70;
    req.axisScale = o->axisScale;
    func_0027FD60(&req, 4);
}

void func_0028C360(char *base, T6_PrEnt *ctx) {
    ParticleAttachEmitter *w = SLOT_WORK(ParticleAttachEmitter, base, ctx, 0);

    func_0027FF00(&w->work);
    func_00266EB8(&D_0036F1F0, &w->node, func_0028C310, w);
}

void func_0028C3B0(char *base, T6_PrEnt *ctx) {
    func_00266EE8(&D_0036F1F0, &SLOT_WORK(ParticleAttachEmitter, base, ctx, 0)->node);
}

void func_0028C3D0(ScriptWork *base, ParticleLineMessage *msg, T6_PrEnt *ctx)
{
    T6_ColMgr *mgr = ppvMng;
    ParticleLineEmitter *w = SLOT_WORK(ParticleLineEmitter, base, ctx, 0);

    func_0028B758(base, msg, ctx);
    if (msg->draw.animation.id == base->frameTime) {
        w->scale = msg->draw.scale;
        w->length = msg->length;
    }
    w->color.channel[0] = (msg->draw.color[0] * ppvMng->scale[0]) >> 12;
    w->color.channel[1] = (msg->draw.color[1] * ppvMng->scale[1]) >> 12;
    w->color.channel[2] = (msg->draw.color[2] * ppvMng->scale[2]) >> 12;
    w->color.channel[3] = (msg->draw.color[3] * ppvMng->scale[3]) >> 12;
    func_002DD0B0(w->axisScale, mgr->pose.scale);
}

void func_0028C4C0(void *context, int index, int frame) {
    ParticleLineEmitter *o = context;
    ParticleLineDraw req;

    req.slot = &o->slot;
    req.length = o->length;
    req.color.word = o->color.word;
    req.scale = o->scale;
    req.matrix = D_006A3A70;
    req.axisScale = o->axisScale;
    func_0027F960(&req, 4);
}

void func_0028C518(char *base, T6_PrEnt *ctx) {
    ParticleLineEmitter *w = SLOT_WORK(ParticleLineEmitter, base, ctx, 0);

    func_0027FD48(&w->slot);
    w->slot.count = 4;
    func_00266EB8(&D_0036F1F0, &w->node, func_0028C4C0, w);
}

void func_0028C570(char *base, T6_PrEnt *ctx) {
    func_00266EE8(&D_0036F1F0, &SLOT_WORK(ParticleLineEmitter, base, ctx, 0)->node);
}

void func_0028C590(ScriptWork *base, ParticleTimedMessage *msg, T6_PrEnt *ctx)
{
    T6_ColMgr *mgr = ppvMng;
    ParticleTimedEmitter *w = SLOT_WORK(ParticleTimedEmitter, base, ctx, 0);

    func_0028B940(base, &msg->draw.animation, ctx);
    if (msg->draw.animation.id == base->frameTime) {
        w->draw.scale = msg->draw.scale;
        w->duration = msg->duration;
        w->fade = msg->mode;
    }
    w->draw.color.channel[0] = (msg->draw.color[0] * ppvMng->scale[0]) >> 12;
    w->draw.color.channel[1] = (msg->draw.color[1] * ppvMng->scale[1]) >> 12;
    w->draw.color.channel[2] = (msg->draw.color[2] * ppvMng->scale[2]) >> 12;
    w->draw.color.channel[3] = (msg->draw.color[3] * ppvMng->scale[3]) >> 12;
    func_002DD0B0(w->draw.axisScale, mgr->pose.scale);
}

void func_0028C690(void *context, int index, int frame)
{
    ParticleTimedEmitter *o = context;
    ParticleTimedDraw req;

    req.work = &o->draw.work;
    req.color.word = o->draw.color.word;
    req.duration = o->duration;
    req.mode = o->fade;
    req.scale = o->draw.scale;
    req.matrix = D_006A3A70;
    req.axisScale = o->draw.axisScale;
    func_0027FF18(&req, 4);
}

void func_0028C700(char *base, T6_PrEnt *ctx) {
    ParticleTimedEmitter *w = SLOT_WORK(ParticleTimedEmitter, base, ctx, 0);

    func_00280168(&w->draw.work);
    func_00266EB8(&D_0036F1F0, &w->draw.node, func_0028C690, w);
}

void func_0028C750(char *base, T6_PrEnt *ctx) {
    func_00266EE8(&D_0036F1F0, &SLOT_WORK(ParticleTimedEmitter, base, ctx, 0)->draw.node);
}

void func_0028C770(ScriptWork *base, ParticleTimedMessage *msg, T6_PrEnt *ctx)
{
    T6_ColMgr *mgr = ppvMng;
    ParticleAxisEmitter *w = SLOT_WORK(ParticleAxisEmitter, base, ctx, 0);

    func_0028BAC8(base, &msg->draw.animation, ctx);
    if (msg->draw.animation.id == base->frameTime) {
        w->draw.scale = msg->draw.scale;
        w->duration = msg->duration;
        w->mode = msg->mode;
    }
    w->draw.color.channel[0] = (msg->draw.color[0] * ppvMng->scale[0]) >> 12;
    w->draw.color.channel[1] = (msg->draw.color[1] * ppvMng->scale[1]) >> 12;
    w->draw.color.channel[2] = (msg->draw.color[2] * ppvMng->scale[2]) >> 12;
    w->draw.color.channel[3] = (msg->draw.color[3] * ppvMng->scale[3]) >> 12;
    func_002DD0B0(w->draw.axisScale, mgr->pose.scale);
}

void func_0028C868(void *context, int index, int frame)
{
    ParticleAxisEmitter *o = context;
    ParticleTimedDraw req;

    req.work = &o->draw.work;
    req.color.word = o->draw.color.word;
    req.scale = o->draw.scale;
    req.duration = o->duration;
    req.mode = o->mode;
    req.matrix = D_006A3A70;
    req.axisScale = o->draw.axisScale;
    func_00280180(&req, 4);
}

void func_0028C8D0(char *base, T6_PrEnt *ctx) {
    ParticleAxisEmitter *w = SLOT_WORK(ParticleAxisEmitter, base, ctx, 0);

    func_002803A8(&w->draw.work);
    func_00266EB8(&D_0036F1F0, &w->draw.node, func_0028C868, w);
}

void func_0028C920(char *base, T6_PrEnt *ctx) {
    func_00266EE8(&D_0036F1F0, &SLOT_WORK(ParticleAxisEmitter, base, ctx, 0)->draw.node);
}

void func_0028C940(ScriptWork *base, R6FMsg2 *msg, T6_PrEnt *ctx)
{
    ParticleLensWork *w;
    ParticleLensDelta *d;

    if (D_006A3BC4 == 0) {
        d = SLOT_WORK(ParticleLensDelta, base, ctx, 0);
        w = SLOT_WORK(ParticleLensWork, base, ctx, 1);
        if (base->frameTime == msg->id) {
            d->angularDelta += msg->f4;
            d->rangeDelta += msg->f8;
            if (base->frameTime == 0) {
                return;
            }
        }
        w->direction.angularLimit += d->angularDelta;
        w->range += d->rangeDelta;
    }
}

void func_0028C9C8(char *base, T6_PrEnt *ctx) {
    ParticleLensDelta *w = SLOT_WORK(ParticleLensDelta, base, ctx, 0);

    w->angularDelta = 0.0f;
    w->rangeDelta = 0.0f;
}

typedef struct {
    s32 id;
    float blend;
    ScriptWorkRef target;
} HmgMsg;

typedef struct {
    float blend;
    Vec4 *target;
} HmgWk;

typedef union {
    Vec4 vector;
    float f[4];
    u64 d[2];
} Vec4U;

void func_002DCEC8(void *dst, void *src);
void func_002DCFF8(void *dst, void *a, void *b, float t);
int func_00282628(void);
void func_00282830(void *dst, void *a, void *b);

void pppKeHmgEff(ScriptWork *base, HmgMsg *msg, T6_PrEnt *ctx)
{
    Vec4U toward;
    Vec4U sum;
    Vec4U direction;
    HmgWk *w = SLOT_WORK(HmgWk, base, ctx, 2);

    if (base->frameTime == msg->id) {
        w->blend = msg->blend;
        if (msg->target.classIndex != 0xFFFFFFFF) {
            w->target = scriptWorkRef(&msg->target);
        } else {
            w->target = (void *)D_006EA450;
        }
        if (base->frameTime == 0) {
            return;
        }
    }
    if (D_006A3BC4 == 0 && w->target != (void *)D_006EA450) {
        Vec4 *position = SLOT_WORK(Vec4, base, ctx, 0);
        Vec4 *velocity = SLOT_WORK(Vec4, base, ctx, 1);
        float speed;

        func_002DD038(&toward.vector, w->target, position);
        func_002DCEC8(&toward.vector, &toward.vector);
        func_002DD0B0(&direction.vector, velocity);
        speed = KeVu0VecLen(&direction.vector);
        func_002DCEC8(&direction.vector, &direction.vector);
        func_002DD020(&sum.vector, &direction.vector, &toward.vector);
        if (sum.d[0] == 0 && sum.d[1] == 0) {
            toward.f[func_00282628() % 3] += 0.05f;
        }
        func_002DCFF8(&toward.vector, &toward.vector, &direction.vector, w->blend);
        func_002DCEC8(&toward.vector, &toward.vector);
        func_002DD068(&toward.vector, &toward.vector, speed);
        func_00282798(velocity, &toward.vector);
    }
}

void func_0028CBA8(void) {
}

void func_0028CBB0(ScriptWork *base, R6FMsg2 *msg, T6_PrEnt *ctx) {
    ParticlePullField *w;

    if (base->frameTime == msg->id) {
        w = SLOT_WORK(ParticlePullField, base, ctx, 1);
        w->radius = msg->f4;
        w->center = SLOT_WORK(Vec4, base, ctx, 0);
        w->strength = msg->f8;
    }
}

void func_0028CC00(char *base, T6_PrEnt *ctx) {
    ParticlePullField *w = SLOT_WORK(ParticlePullField, base, ctx, 1);

    w->center = 0;
}

typedef struct {
    s32 id;
    ScriptWorkRef target;
} PullMsg;

typedef struct {
    ParticlePullField *field;
} PullWk;

void func_0028CC18(ScriptWork *object, PullMsg *msg, T6_PrEnt *ctx)
{
    Vec4 delta;
    register ScriptWork *base __asm__("$7") = object; /* DEBT(REG): keep the script base in a3 across the frame check. */
    register s32 *slots __asm__("$8") = ctx->slot; /* DEBT(REG): retain slot offsets in t0 across target lookup. */
    PullWk *wk = (PullWk *)(base->data + slots[2]);
    s32 frame = base->frameTime;

    if (frame == msg->id) {
        if (msg->target.classIndex != 0xFFFFFFFF) {
            wk->field = scriptWorkRef(&msg->target);
        } else {
            wk->field = (void *)D_006EA450;
        }
        if (frame == 0) {
            return;
        }
    }
    if (D_006A3BC4 == 0) {
        ParticlePullField *tgt = wk->field;
        if (tgt != (void *)D_006EA450) {
            Vec4 *position = (Vec4 *)(base->data + slots[0]);
            Vec4 *velocity = (Vec4 *)(base->data + slots[1]);
            float len;

            func_002DD038(&delta, tgt->center, position);
            len = KeVu0VecLen(&delta);
            func_002DCEC8(&delta, &delta);
            if (len < tgt->radius) {
                func_002DD068(&delta, &delta, (1.0f - len / tgt->radius) * tgt->strength);
                func_00282830(velocity, velocity, &delta);
            }
        }
    }
}

void func_0028CD58(void) {
}

void func_0028CD60(ScriptWork *base, R6FMsg *msg, T6_PrEnt *ctx) {
    ParticleSphere *w;

    if (base->frameTime == msg->id) {
        w = SLOT_WORK(ParticleSphere, base, ctx, 1);
        w->center = SLOT_WORK(Vec4, base, ctx, 0);
        w->radius = msg->f4;
    }
}

void func_0028CDA8(void) {
}

void func_0028CDB0(ScriptWork *base, ParticleHitMessage *msg, T6_PrEnt *ctx)
{
    u8 *flags = SLOT_WORK(u8, base, ctx, 2);
    ParticleHit *w;
    T6_PrCls *e;
    ScriptWork *m;
    char *dst;
    Vec4 *src;

    if (*flags & PARTICLE_SPAWN_DONE) {
        return;
    }
    if (base->frameTime == msg->frameTime) {
        if (msg->option != 0) {
            *flags |= PARTICLE_SPAWN_AT_SOURCE;
        } else {
            *flags &= ~PARTICLE_SPAWN_AT_SOURCE;
        }
    }
    if (D_006A3BC4 == 0) {
        w = SLOT_WORK(ParticleHit, base, ctx, 1);
        if ((w->flags & PARTICLE_HIT_FOUND) && msg->target.classIndex != 0xFFFFFFFF) {
            e = &ppvMng->classes[msg->target.classIndex];
            if (e == 0) {
                m = 0;
            } else {
                m = func_00267320(ppvMng, e);
                if (m == 0) {
                    return;
                }
                m->user = base;
            }
            src = SLOT_WORK(Vec4, base, ctx, 0);
            dst = m->data + msg->target.offset;
            if (!(*flags & PARTICLE_SPAWN_AT_SOURCE)) {
                *flags |= PARTICLE_SPAWN_DONE;
                func_00282798(dst, &w->position);
            } else {
                func_00282798(dst, src);
            }
        }
    }
}

void func_0028CEF8(char *base, T6_PrEnt *ctx) {
    *SLOT_WORK(u8, base, ctx, 2) = 0;
}

extern float D_005744A8;
void func_00282810(void *a, void *b, void *c);

void pppKeHitChkPxB(ScriptWork *base, ParticleHitMessage *msg, T6_PrEnt *ctx)
{
    BallLine ball;
    Vec4 offset;
    ParticleHit *hit = SLOT_WORK(ParticleHit, base, ctx, 2);
    ParticleSphere *sphere;
    Vec4 *velocity;
    Vec4 *position;

    if (hit->flags & PARTICLE_HIT_FOUND) {
        return;
    }
    if (base->frameTime == msg->frameTime) {
        if (msg->target.classIndex != 0xFFFFFFFF) {
            hit->sphere = scriptWorkRef(&msg->target);
        } else {
            hit->sphere = (void *)D_006EA450;
        }
        if (msg->option != 0) {
            hit->flags |= PARTICLE_HIT_STOP;
        }
        if (base->frameTime == 0) {
            return;
        }
    }
    if (D_006A3BC4 == 0) {
        sphere = hit->sphere;
        if (sphere != (void *)D_006EA450) {
            position = SLOT_WORK(Vec4, base, ctx, 0);
            velocity = SLOT_WORK(Vec4, base, ctx, 1);
            if (sphere->radius != 0.0f) {
                ball.radius = sphere->radius;
                func_002DD038(&ball.origin, position, sphere->center);
                func_002DD0B0(&ball.displacement, velocity);
                if (KeVu0ItrsBallLine(&ball) != 0) {
                    if (!(ball.t < D_005744A8) && !(ball.t > 1.0f)) {
                        hit->flags |= PARTICLE_HIT_FOUND;
                        func_002DD068(&offset, &ball.displacement, ball.t);
                        func_002DD020(&offset, &offset, &ball.origin);
                        func_002DD020(&hit->position, hit->sphere->center, &offset);
                        if (hit->flags & PARTICLE_HIT_STOP) {
                            func_00282810(velocity, &hit->position, position);
                            base->frameTime = 0xFFFF0000;
                        }
                    }
                }
            }
        }
    }
}

void func_0028D100(char *base, T6_PrEnt *ctx)
{
    ParticleHit *w = SLOT_WORK(ParticleHit, base, ctx, 2);

    w->position.w = 1.0f;
    w->flags = 0;
}

typedef struct ParticlePositionMessage {
    int frameTime;
    u8 pad4[0xC];
    float x, y, z;
} ParticlePositionMessage;

void func_0028D128(ScriptWork *base, ParticlePositionMessage *msg, T6_PrEnt *ctx) {
    Vec4 *position;

    if (base->frameTime == msg->frameTime) {
        position = SLOT_WORK(Vec4, base, ctx, 0);
        position->x = msg->x;
        position->y = msg->y;
        position->z = msg->z;
    }
}

void func_0028D168(char *base, T6_PrEnt *ctx)
{
    SLOT_WORK(Vec4, base, ctx, 0)->w = 1.0f;
}

typedef struct IVec4 {
    int x, y, z, w;
} __attribute__((aligned(8))) IVec4;

typedef struct ParticleRotationWork {
    u8 pad0[0x40];
    Qword rotation[4];
    IVec4 previous;
} ParticleRotationWork;

extern u_long128 D_003730A0;

void func_0028D188(char *base, int unused, T6_PrEnt *ctx) {
    IVec4 t;
    IVec4 *s = SLOT_WORK(IVec4, base, ctx, 1);
    ParticleRotationWork *d = SLOT_WORK(ParticleRotationWork, base, ctx, 0);
    int x, y, z;

    x = s->x;
    t = d->previous;
    d->previous.x = x;
    y = s->y;
    d->previous.y = y;
    z = s->z;
    t.x -= x;
    t.y -= y;
    t.z -= z;
    d->previous.z = z;
    pppGetRotMatrixXYZ(d->rotation, &t.x);
    d->rotation[3].ul128 = D_003730A0;
}

void func_0028D230(char *base, T6_PrEnt *ctx) {
    ParticleRotationWork *w = SLOT_WORK(ParticleRotationWork, base, ctx, 0);

    w->previous.x = 0;
    w->previous.y = 0;
    w->previous.z = 0;
}

void func_0028D250(T6_MtxNode *o)
{
    T6_MtxNode *p = o->parent;
    float rot[4][4];
    Vec4 pos;

    func_002DCEC8(rot[0], p->m[0]);
    func_002DCEC8(rot[1], p->m[1]);
    func_002DCEC8(rot[2], p->m[2]);
    func_002DCE08(&pos, p->m, o->m[3]);
    func_002DCE38(o->m, rot, o->m);
    func_002DD0B0(o->m[3], &pos);
}

typedef struct ClutGradWork {
    float position;
    float velocity;
    float acceleration;
} ClutGradWork;

typedef struct ClutGradMsg {
    s32 id;
    u32 idx;
    float positionDelta;
    float velocityDelta;
    float accelerationDelta;
    u32 col1;
    u32 col0;
} ClutGradMsg;



extern s32 D_006A3BC4;
extern u_long128 D_00373060[2];
extern s8 D_00373080[32];
void *func_002B3888(s32 size);
void func_002B39C0(s32 size);
void func_002DCFB8(void *dst, void *a, float s);
u32 func_002ECF38(float v);
void func_002F8660(s32 mode);

typedef union ClutTbl32 {
    u_long128 q[2];
    s8 b[32];
} ClutTbl32;

typedef struct ClutBuf {
    u32 clut[256];
    ClutTbl32 tbl;
} ClutBuf;

void func_0028D2F0(ScriptWork *base, void *p_v, T6_PrEnt *ctx)
{
    ClutGradWork *w = SLOT_WORK(ClutGradWork, base, ctx, 0);
    register ClutGradMsg *msg __asm__("$17") = p_v; /* DEBT(REG): preserve the gradient key in s1 across allocation. */
    ClutBuf *buf;
    u32 *dst;
    s32 pos;
    s32 i;
    u32 col1;
    u32 col0;
    float span;
    Vec4 delta;
    Vec4 cur;
    Qword gs_img[6];
    V2Tex0 tex0;

    if (D_006A3BC4 == 0) {
        /* DEBT(ORDER): Read the key after checking the update flag. */
        __asm__("" : "+r"(msg));
        w->velocity += w->acceleration;
        w->position += w->velocity;
        if (base->frameTime == msg->id) {
            w->position += msg->positionDelta;
            w->velocity += msg->velocityDelta;
            w->acceleration += msg->accelerationDelta;
        }
    }
    if (msg->idx == 0xFFFF) {
        return;
    }
    buf = (ClutBuf *)func_002B3888(sizeof(ClutBuf));
    {
        u_long128 *src = D_00373060;
        register u_long128 q __asm__("$2"); /* DEBT(REG): load both palette stride quadwords through v0. */
        T6_LtRes *e;
        float f0;
        u32 idx;

        f0 = w->position;
        q = src[0];
        /* DEBT(ORDER): Read the palette index after position and the first stride quadword. */
        __asm__("" : "+r"(msg) : "f"(f0), "r"(q));
        idx = msg->idx;
        buf->tbl.q[0] = q;
        col1 = msg->col1;
        /* DEBT(ORDER): Load the second stride quadword after the color and texture offset. */
        __asm__("" : "+r"(src) : "r"(col1), "r"(idx * sizeof(T6_LtRes)));
        q = src[1];
        /* DEBT(ORDER): Convert the gradient position after the second stride load. */
        __asm__("" : "+f"(f0) : "r"(q));
        pos = (s32)f0;
        /* DEBT(ORDER): Read the first color after converting the position. */
        __asm__("" : "+r"(msg) : "r"(pos));
        col0 = msg->col0;
        buf->tbl.q[1] = q;
        /* DEBT(ORDER): Store both stride quadwords before loading texture metadata. */
        __asm__("" : "+r"(col0) : "r"(q), "r"(pos) : "memory");
        e = &D_006A3924->res[idx];
        {
            u64 packed = ((u64)e->tex0Hi << 32) | (u64)e->tex0Lo;
            __builtin_memcpy(&tex0, &packed, sizeof(tex0));
        }
    }
    if (pos < 0) {
        if (pos < -0x100) {
            pos = -0x100;
        }
        pos += 0x100;
        dst = buf->clut + ((pos & 0xE0) + D_00373080[pos & 0x1F]);
        for (i = pos; i < 0x100; i++) {
            *dst = col1;
            dst += buf->tbl.b[i & 0x1F];
        }
        span = (float)pos;
        i = 0;
        dst = buf->clut;
    } else {
        if (pos >= 0x100) {
            pos = 0xFF;
        }
        dst = buf->clut;
        for (i = 0; i < pos; i++) {
            *dst = col0;
            dst += buf->tbl.b[i & 0x1F];
        }
        span = 256.0f - (float)pos;
        pos = 0x100;
    }
    cur.x = (float)(s32)(col0 & 0xFF);
    cur.y = (float)(s32)((col0 >> 8) & 0xFF);
    cur.z = (float)(s32)((col0 >> 16) & 0xFF);
    cur.w = (float)(s32)(col0 >> 24);
    delta.x = (float)(s32)(col1 & 0xFF);
    delta.y = (float)(s32)((col1 >> 8) & 0xFF);
    delta.z = (float)(s32)((col1 >> 16) & 0xFF);
    delta.w = (float)(s32)(col1 >> 24);
    func_002DD038(&delta, &delta, &cur);
    func_002DCFB8(&delta, &delta, span);
    for (; i < pos; i++) {
        u32 c = func_002ECF38(cur.w) << 24;
        u32 gb;

        c |= func_002ECF38(cur.x);
        gb = func_002ECF38(cur.y) << 8;
        gb |= func_002ECF38(cur.z) << 16;
        *dst = c | gb;
        func_002DD020(&cur, &cur, &delta);
        dst += buf->tbl.b[i & 0x1F];
    }
    func_002DA928(gs_img, (u16)tex0.cbp, 4, (u16)tex0.cpsm, 0, 0, 16, 16);
    func_002F8660(0);
    func_002DAC50(gs_img, buf);
    func_002DA610(0, 0);
    func_002B39C0(sizeof(ClutBuf));
}
