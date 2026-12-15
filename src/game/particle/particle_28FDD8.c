/* tu_312 0x28fdd8-0x291120: low; unk_28FDD8 (config/tu_map.tsv) */
/* Module guess: event-script VM / field-event runtime (no __FILE__ string found for this range). */
#include "common.h"
#include "vu0.h"
#include "ffx/w9.h"
#include "ffx/u4.h"
#include "ffx/r6.h"
#include "ffx/t6.h"
#include "ffx/v6.h"
#include "ffx/q6.h"
#include "particle_trail.h"
#include "particle_tail.h"

void func_0028FDD8(ScriptWork *base, void *ev, T6_PrEnt *ctx)
{
    particleTrailRecord(base, ctx);
}

/* Scales the xyz of a row; a function (not the bare macro) so the operands are evaluated once. */
static inline void KeScaleRowXyz(Vec4 *dst, Vec4 *src, float f)
{
    VU0_KE_SCALE_XYZ(dst, src, f);
}


/* Draws the shape n times along the ring of recorded positions (see func_002889F0 and func_00289160 in
 * particle_288570.c), with 8-bit colours faded by the alpha of slot 1, an optional first copy and draw flags. */
void func_0028FEB8(ScriptWork *base, ParticleGradientKey *ev, T6_PrEnt *ctx)
{
    /* DEBT(FAKE): the work data is one struct, so that each member address is a single frame-pointer sum; as separate
     * locals &draw.col is formed from &draw and the hoisted address computations come out in another order. */
    struct {
        Vec4 m0[4];
        Vec4 m1[4];
        Vec4 cur;
        Vec4 prev;
        Vec4 diff;
        Vec4 next;
        Vec4 col;
        Vec4 dcol;
        ShapeDrawParams draw;
        u8 padDraw[16];
    } wk;
    T6_ColMgr *mng = ppvMng;
    s16 *c;
    ParticleTrail *w;
    OpShapePacket *shape;
    ShapeAnimation *anm;
    ShapeFrame *ent;
    Vec4 *pts;
    int n;
    int idx0;
    int idx;
    int last;
    u16 old;
    ShapeAnimation **ref;
    float t;
    float dt;
    float step; /* DEBT(FAKE): first holds the alpha fade of slot 1 (one register, $f22) */
    float dstep;
    float acc;
    float seg; /* DEBT(FAKE): also holds the float copy count before the loop (one register, $f23) */
    float rest;

    if (ev->id == 0xFFFF) {
        return;
    }
    c = SLOT_WORK(s16, base, ctx, 1);
    step = c[3] * (1.0f / 16384.0f);
    wk.col.x = (ev->startColor[0] * mng->scale[0]) >> 12;
    wk.col.y = (ev->startColor[1] * mng->scale[1]) >> 12;
    wk.col.z = (ev->startColor[2] * mng->scale[2]) >> 12;
    wk.col.w = ((ev->startColor[3] * mng->scale[3]) >> 12) * step;
    wk.cur.x = (ev->endColor[0] * mng->scale[0]) >> 12;
    wk.cur.y = (ev->endColor[1] * mng->scale[1]) >> 12;
    wk.cur.z = (ev->endColor[2] * mng->scale[2]) >> 12;
    wk.cur.w = ((ev->endColor[3] * mng->scale[3]) >> 12) * step;
    n = ev->copies - 1;
    seg = n;
    func_002DD038(&wk.prev, &wk.col, &wk.cur);
    func_002DCFB8(&wk.dcol, &wk.prev, seg);
    w = SLOT_WORK(ParticleTrail, base, ctx, 0);
    wk.draw.flags = 0x80;
    ref = &D_006A3924->tbl[ev->id];
    wk.draw.params.depthBias = 0;
    wk.draw.params.otIndex = 0;
    wk.draw.params.p1 = 0;
    wk.draw.params.p0 = 0;
    wk.draw.field18 = 0;
    wk.draw.matrix = wk.m1;
    if (ev->flag800 != 0) {
        wk.draw.flags = 0x880;
    }
    if (ev->flag400 != 0) {
        wk.draw.flags |= 0x400;
    }
    if (ev->secondMatrix != 0) {
        wk.draw.secondMatrix = SLOT_WORK(void, base, ctx, 3);
    } else {
        wk.draw.secondMatrix = 0;
    }
    anm = *ref;
    ent = &anm->frames[w->frame];
    shape = shapePacketAt(anm, ent->offset);
    func_002DD0C0(wk.m0, base->m10);
    func_002DD128(wk.m1);
    t = ev->startScale;
    step = ev->spacing;
    dt = (t - ev->endScale) / seg;
    dstep = step * (dt / t);
    if (step == 0.0f) {
        n = -1;
    }
    idx = w->cur;
    idx0 = idx;
    pts = w->points;
    last = w->count - 1;
    func_002DD0B0(&wk.cur, &pts[idx]);
    idx++;
    func_002DD0B0(&wk.prev, &wk.cur);
    rest = step;
    if (idx0 == last) {
        idx = 0;
    }
    func_002DD0B0(&wk.next, &pts[idx]);
    func_002DD038(&wk.diff, &wk.next, &wk.prev);
    acc = KeVu0VecLen(&wk.diff);
    seg = acc;
    if (ev->drawFirst == 0) {
        goto skip;
    }
    for (;;) {
        VU0_KE_FTOI0_SB4(&wk.draw.color.channel[0], &wk.col);
        KeScaleRowXyz(&wk.m1[0], &wk.m0[0], t * mng->pose.scale[0]);
        KeScaleRowXyz(&wk.m1[1], &wk.m0[1], t * mng->pose.scale[1]);
        VU0_KE_APPLY_MATRIX(&wk.m1[3], D_006A39B0, &wk.cur);
        VU0_MUL_MATRIX(wk.m1, D_006A3A70, wk.m1);
        wk.draw.packet = D_006A3BCC;
        D_006A3BCC = func_002CD590(shape, &wk.draw);
    skip:
        if (n == 0) {
            goto done; /* DEBT(FAKE): a break here makes the compiler rotate the loop */
        }
        VU0_KE_SUB_XYZW(&wk.col, &wk.col, &wk.dcol);
        step -= dstep;
        t -= dt;
        if (step <= 0.0f) {
            goto done;
        }
        for (;;) {
            if (step <= acc) {
                VU0_KE_SCALE_XYZW(&wk.cur, &wk.diff, rest / seg);
                VU0_KE_ADD_XYZW(&wk.cur, &wk.prev, &wk.cur);
                rest += step;
                acc -= step;
                break;
            }
            if (idx++ == last) {
                idx = 0;
            }
            if (idx == idx0) {
                goto done;
            }
            VU0_KE_COPY_XYZW(&wk.prev, &wk.next);
            VU0_KE_COPY_XYZW(&wk.next, (Vec4 *)((idx << 4) + (u32)pts)); /* DEBT(CAST): index-first sum */
            VU0_KE_SUB_XYZW(&wk.diff, &wk.next, &wk.prev);
            rest -= seg;
            seg = VU0_KE_LENGTH_XYZ(&wk.diff);
            acc += seg;
        }
        n--;
    }
done:
    if (D_006A3BC4 == 0) {
        w->time += ev->rate;
        if (w->time >= ent->duration) {
            w->time -= ent->duration;
            old = w->frame;
            w->frame = old + 1;
            if (w->frame >= anm->packetCount) {
                if (ent->flags & 0x80) {
                    w->frame = 0;
                    w->time = 0;
                } else {
                    w->frame = old;
                    w->time = 0;
                }
            }
        }
    }
}


void func_00290550(ScriptWork *base, T6_PrEnt *ctx)
{
    particleTrailReset(base, ctx);
}

void func_00290578(ScriptWork *base, TailKey *ev, T6_PrEnt *ctx)
{
    TailWork *w;
    Vec4 *p;
    int n;
    Vec4 v;

    if (D_006A3BC4 != 0) {
        return;
    }
    w = SLOT_WORK(TailWork, base, ctx, 0);
    if (base->frameTime == 0) {
        p = w->points;
        func_002DD0B0(&v, &base->position.vector);
        v.w = 1.0f;
        for (n = 28; n > 0; n--) {
            func_002DD0B0(p, &v);
            p++;
        }
    }
    if (w->index == 0) {
        w->index = 28;
    }
    w->index--;
    func_00282798(&w->points[w->index], &base->position.vector);
    /* Apply acceleration before advancing each color channel. */
    w->colors.startVelocity[0] += w->colors.startAcceleration[0];
    w->colors.start[0] += w->colors.startVelocity[0];
    w->colors.startVelocity[1] += w->colors.startAcceleration[1];
    w->colors.start[1] += w->colors.startVelocity[1];
    w->colors.startVelocity[2] += w->colors.startAcceleration[2];
    w->colors.start[2] += w->colors.startVelocity[2];
    w->colors.startVelocity[3] += w->colors.startAcceleration[3];
    w->colors.start[3] += w->colors.startVelocity[3];
    w->colors.endVelocity[0] += w->colors.endAcceleration[0];
    w->colors.end[0] += w->colors.endVelocity[0];
    w->colors.endVelocity[1] += w->colors.endAcceleration[1];
    w->colors.end[1] += w->colors.endVelocity[1];
    w->colors.endVelocity[2] += w->colors.endAcceleration[2];
    w->colors.end[2] += w->colors.endVelocity[2];
    w->colors.endVelocity[3] += w->colors.endAcceleration[3];
    w->colors.end[3] += w->colors.endVelocity[3];
    if (base->frameTime == ev->frame) {
        tailApplyDelta(w, ev);
    }
}

void func_002908D0(ScriptWork *base, TailMatrixKey *ev, T6_PrEnt *ctx)
{
    struct {
        Vec4 m0[4];
        Vec4 m1[4];
        Vec4 cur;
        Vec4 prev;
        Vec4 diff;
        Vec4 next;
        Vec4 tmp;
        Vec4 col;
        Vec4 dcol;
        ShapeDrawParams draw;
        u8 padDraw[16];
    } wk;
    T6_ColMgr *mng = ppvMng;
    TailWork *w;
    TailBuf *buf;
    Vec4 *pts;
    ShapeAnimation *anm;
    ShapeAnimation **ref;
    OpShapePacket *shape;
    int n;
    int idx0;
    int idx;
    int old;
    int div;
    int frames;
    u32 time;
    u32 seed;
    float t;
    float dt;
    float step;
    float dstep;
    float acc;
    float seg;
    float rest;
    float r;
    /* A GNU C nested function: buf, base and mng live in the frame (0x120, 0x124, 0x128) because it reads them, and
     * buf is read again for every row.  DEBT(CAST): the rows are stored through an integer address, which is what
     * makes the compiler reload buf after each store.  The first load of the saved ring state (buf->save) in
     * VU0_TAIL_SETUP reads the fresh, unwritten scratch block, as the original does; VU0_TAIL_LOAD_RING replaces
     * those registers before they are used. */
    inline void setup(void)
    {
        *(u_long128 *)(u32)&buf->view[0] = ((u_long128 *)D_006A39B0)[0];
        *(u_long128 *)(u32)&buf->view[1] = ((u_long128 *)D_006A39B0)[1];
        *(u_long128 *)(u32)&buf->view[2] = ((u_long128 *)D_006A39B0)[2];
        *(u_long128 *)(u32)&buf->view[3] = ((u_long128 *)D_006A39B0)[3];
        *(u_long128 *)(u32)&buf->proj[0] = ((u_long128 *)D_006A3A70)[0];
        *(u_long128 *)(u32)&buf->proj[1] = ((u_long128 *)D_006A3A70)[1];
        *(u_long128 *)(u32)&buf->proj[2] = ((u_long128 *)D_006A3A70)[2];
        *(u_long128 *)(u32)&buf->proj[3] = ((u_long128 *)D_006A3A70)[3];
        buf->out[0].w = 0.0f;
        buf->out[1].w = 0.0f;
        VU0_TAIL_SETUP(buf, base->m10, mng->pose.scale);
    }

    if (ev->tail.animation == 0xFFFF) {
        return;
    }
    w = SLOT_WORK(TailWork, base, ctx, 0);
    buf = func_002B3888(sizeof(*buf));
    step = SLOT_WORK(s16, base, ctx, 1)[3] * (1.0f / 16384.0f);
    wk.col.x = (((s16)w->colors.start[0] * ppvMng->scale[0]) >> 19);
    wk.col.y = (((s16)w->colors.start[1] * ppvMng->scale[1]) >> 19);
    wk.col.z = (((s16)w->colors.start[2] * ppvMng->scale[2]) >> 19);
    wk.col.w = (((s16)w->colors.start[3] * ppvMng->scale[3]) >> 19) * step;
    wk.cur.x = (((s16)w->colors.end[0] * ppvMng->scale[0]) >> 19);
    wk.cur.y = (((s16)w->colors.end[1] * ppvMng->scale[1]) >> 19);
    wk.cur.z = (((s16)w->colors.end[2] * ppvMng->scale[2]) >> 19);
    wk.cur.w = (((s16)w->colors.end[3] * ppvMng->scale[3]) >> 19) * step;
    n = ev->tail.count - 1;
    seg = n;
    func_002DD038(&wk.prev, &wk.col, &wk.cur);
    func_002DCFB8(&wk.dcol, &wk.prev, seg);
    ref = &D_006A3924->tbl[ev->tail.animation];
    wk.draw.matrix = buf->out;
    wk.draw.flags = 0x80;
    wk.draw.params.depthBias = 0;
    wk.draw.params.otIndex = 0;
    wk.draw.params.p1 = 0;
    wk.draw.params.p0 = 0;
    wk.draw.field18 = 0;
    if (ev->enable800 != 0) {
        wk.draw.flags = 0x880;
    }
    if (ev->enable400 != 0) {
        wk.draw.flags |= 0x400;
    }
    if (ev->useSlot3 != 0) {
        wk.draw.secondMatrix = SLOT_WORK(void, base, ctx, 3);
    } else {
        wk.draw.secondMatrix = 0;
    }
    anm = *ref;
    func_002DD0C0(wk.m0, base->m10);
    func_002DD128(wk.m1);
    t = ev->tail.startScale;
    step = ev->tail.spacing;
    dt = (t - ev->tail.endScale) / seg;
    dstep = step * (dt / t);
    if (step == 0.0f) {
        n = -1;
    }
    idx = w->index;
    idx0 = idx;
    pts = w->points;
    func_002DD0B0(&wk.cur, &pts[idx]);
    idx++;
    func_002DD0B0(&wk.prev, &wk.cur);
    rest = step;
    if (idx0 == 27) {
        idx = 0;
    }
    func_002DD0B0(&wk.next, &pts[idx]);
    func_002DD038(&wk.diff, &wk.next, &wk.prev);
    acc = KeVu0VecLen(&wk.diff);
    seg = acc;
    time = w->time;
    div = anm->frames[0].duration;
    frames = anm->packetCount;
    seed = w->seed;
    setup();
    VU0_TAIL_LOAD_RING(&wk.cur, &wk.prev, &wk.diff, &wk.next);
    if (ev->tail.drawFirst == 0) {
        goto skip;
    }
    for (;;) {
        seed = (seed * 0x80D + 7) & 0xFFFF;
        r = (float)seed / 65535.0f;
        shape = shapePacketAt(anm, anm->frames[((time + seed) / div) % frames].offset);
        VU0_KE_FTOI0_SB4(&wk.draw.color.channel[0], &wk.col);
        /* DEBT(REG): r reused for the factor keeps the original's $f0/$f1/$f2 assignment */
        r = 1.0f - r * ev->tail.scaleVariation;
        wk.tmp.x = t * r;
        VU0_TAIL_AXES_POS(&wk.tmp);
        if (ev->tail.randomRoll != 0) {
            wk.tmp.x = eff_sin_t[seed >> 4];
            wk.tmp.y = eff_sin_t[((seed + 0x4000) >> 4) & 0xFFF];
            VU0_TAIL_ROLL_AXES(&wk.tmp);
        }
        /* the original never builds the third column (vf4) but still projects and stores it: see VU0_TAIL_PROJECT */
        VU0_TAIL_PROJECT();
        wk.draw.packet = D_006A3BCC;
        VU0_TAIL_STORE(buf);
        D_006A3BCC = func_002CD590(shape, &wk.draw);
        VU0_TAIL_LOAD_STATE(buf);
    skip:
        if (n == 0) {
            goto done;
        }
        VU0_KE_SUB_XYZW(&wk.col, &wk.col, &wk.dcol);
        step -= dstep;
        t -= dt;
        if (step <= 0.0f) {
            goto done;
        }
        for (;;) {
            if (step <= acc) {
                wk.tmp.x = rest / seg;
                VU0_TAIL_LERP(&wk.tmp);
                rest += step;
                acc -= step;
                break;
            }
            /* DEBT(ORDER): the old index in a variable of its own gives the original's move/xori/addiu order */
            old = idx;
            idx++;
            if (old == 27) {
                idx = 0;
            }
            if (idx == idx0) {
                goto done;
            }
            VU0_TAIL_NEXT(&pts[idx]);
            rest -= seg;
            VU0_TAIL_SEG_LENGTH(&wk.tmp);
            seg = wk.tmp.x;
            acc += seg;
        }
        n--;
    }
done:
    func_002B39C0(sizeof(*buf));
    if (D_006A3BC4 == 0) {
        w->time += ev->tail.rate;
    }
}


void func_00291090(ScriptWork *base, T6_PrEnt *ctx)
{
    TailStorage *w = SLOT_WORK(TailStorage, base, ctx, 0);

    w->trail.index = 0;
    w->trail.unk1F4 = 0;
    w->trail.time = 0;
    w->trail.seed = func_002EFD78();
    tailClearColors(w);
}

void func_002910E8(ScriptWork *base, T6_PrEnt *ctx) {
    TailStorage *w = SLOT_WORK(TailStorage, base, ctx, 0);

    w->trail.index = 0;
    w->trail.unk1F4 = 0;
    w->trail.time = 0;
    tailClearColors(w);
}
