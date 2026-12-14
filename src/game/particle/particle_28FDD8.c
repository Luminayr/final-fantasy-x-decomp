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

void func_0028FDD8(ScriptWork *base, void *ev, T6_PrEnt *ctx)
{
    WkRing *w;
    Vec4 *p;
    int n;
    Vec4 v;

    if (D_006A3BC4 == 0) {
        w = SLOT_WORK(WkRing, base, ctx, 0);
        if (base->frameTime == 0) {
            p = w->v;
            func_002DD0B0(&v, &base->position);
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
        func_00282798(&w->v[w->cur], &base->position);
    }
}

/* Scales the xyz of a row; a function (not the bare macro) so the operands are evaluated once. */
static inline void KeScaleRowXyz(Vec4 *dst, Vec4 *src, float f)
{
    VU0_KE_SCALE_XYZ(dst, src, f);
}

void func_002DCFB8(void *dst, void *a, float s);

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
    u8 *shape;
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
    wk.draw.params[3] = 0;
    wk.draw.params[2] = 0;
    wk.draw.params[1] = 0;
    wk.draw.params[0] = 0;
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
    shape = (u8 *)anm + ent->offset;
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


void func_00290550(char *base, T6_PrEnt *ctx) {
    Wkb0b1h2h4 *w = SLOT_WORK(Wkb0b1h2h4, base, ctx, 0);

    w->b0 = 0x1F;
    w->h4 = 0;
    w->b1 = 0;
    w->h2 = 0;
}

typedef struct Wk290578 {
    s16 a[4];
    s16 b[4];
    s16 va[4];
    s16 aa[4];
    s16 vb[4];
    s16 ab[4];
    Vec4 ring[28];
    u8 pad1F0[8];
    u8 cur;
} Wk290578;

typedef struct Ev290578 {
    s32 frame;
    u8 pad4[0x1C];
    s16 a[4];
    s16 b[4];
    s16 va[4];
    s16 aa[4];
    s16 vb[4];
    s16 ab[4];
} Ev290578;

void func_00290578(ScriptWork *base, Ev290578 *ev, T6_PrEnt *ctx)
{
    Wk290578 *w;
    Vec4 *p;
    int n;
    Vec4 v;

    if (D_006A3BC4 != 0) {
        return;
    }
    w = SLOT_WORK(Wk290578, base, ctx, 0);
    if (base->frameTime == 0) {
        p = w->ring;
        func_002DD0B0(&v, &base->position);
        v.w = 1.0f;
        for (n = 28; n > 0; n--) {
            func_002DD0B0(p, &v);
            p++;
        }
    }
    if (w->cur == 0) {
        w->cur = 28;
    }
    w->cur--;
    func_00282798(&w->ring[w->cur], &base->position);
    w->va[0] += w->aa[0];
    w->a[0] += w->va[0];
    w->va[1] += w->aa[1];
    w->a[1] += w->va[1];
    w->va[2] += w->aa[2];
    w->a[2] += w->va[2];
    w->va[3] += w->aa[3];
    w->a[3] += w->va[3];
    w->vb[0] += w->ab[0];
    w->b[0] += w->vb[0];
    w->vb[1] += w->ab[1];
    w->b[1] += w->vb[1];
    w->vb[2] += w->ab[2];
    w->b[2] += w->vb[2];
    w->vb[3] += w->ab[3];
    w->b[3] += w->vb[3];
    if (base->frameTime == ev->frame) {
        w->a[0] += ev->a[0];
        w->a[1] += ev->a[1];
        w->a[2] += ev->a[2];
        w->a[3] += ev->a[3];
        w->va[0] += ev->va[0];
        w->va[1] += ev->va[1];
        w->va[2] += ev->va[2];
        w->va[3] += ev->va[3];
        w->aa[0] += ev->aa[0];
        w->aa[1] += ev->aa[1];
        w->aa[2] += ev->aa[2];
        w->aa[3] += ev->aa[3];
        w->b[0] += ev->b[0];
        w->b[1] += ev->b[1];
        w->b[2] += ev->b[2];
        w->b[3] += ev->b[3];
        w->vb[0] += ev->vb[0];
        w->vb[1] += ev->vb[1];
        w->vb[2] += ev->vb[2];
        w->vb[3] += ev->vb[3];
        w->ab[0] += ev->ab[0];
        w->ab[1] += ev->ab[1];
        w->ab[2] += ev->ab[2];
        w->ab[3] += ev->ab[3];
    }
}

/* Event record of func_002908D0. DEBT(NAME): field names are guesses. */
typedef struct Ev2908D0 {
    u8 pad0[4];
    u32 id;         /* 0x04 */
    s32 rate;       /* 0x08 */
    float fC;       /* scale of the first copy */
    float f10;      /* scale of the last copy */
    float f14;      /* random scale variation */
    float f18;      /* distance between copies */
    u8 n;           /* 0x1C */
    u8 b1D;         /* draw the first copy */
    u16 h1E;        /* random roll */
    u8 pad20[0x30];
    u8 b50;
    u8 b51;
    u8 b52;
} Ev2908D0;

/* Work area at slot[0] (PppTailWork28 of ppp_289808.c): colours, the ring of 28 points and the animation clock. */
typedef struct TailWork {
    u16 v0[4];
    u16 v1[4];
    u8 pad10[0x20];
    float pos[28][4];
    s32 w1F0;
    s16 h1F4;
    s16 h1F6;
    u8 idx;
} TailWork;

/* Scratch block of the tail drawers (0x180 bytes from func_002B3888): the two matrices, the scaled axes, the
 * matrix handed to func_002CD590 and the VU0 registers saved around that call. */
typedef struct TailBuf {
    Vec4 view[4];       /* 0x00 */
    Vec4 proj[4];       /* 0x40 */
    Vec4 ax[2];         /* 0x80 */
    u8 padA0[0x20];
    Vec4 out[4];        /* 0xC0 */
    Vec4 save[3];       /* 0x100 */
} TailBuf;

extern float eff_sin_t[];

void func_002908D0(ScriptWork *base, Ev2908D0 *ev, T6_PrEnt *ctx)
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
    u8 *shape;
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

    if (ev->id == 0xFFFF) {
        return;
    }
    w = SLOT_WORK(TailWork, base, ctx, 0);
    buf = func_002B3888(0x180);
    step = SLOT_WORK(s16, base, ctx, 1)[3] * (1.0f / 16384.0f);
    wk.col.x = (((s16)w->v0[0] * ppvMng->scale[0]) >> 19);
    wk.col.y = (((s16)w->v0[1] * ppvMng->scale[1]) >> 19);
    wk.col.z = (((s16)w->v0[2] * ppvMng->scale[2]) >> 19);
    wk.col.w = (((s16)w->v0[3] * ppvMng->scale[3]) >> 19) * step;
    wk.cur.x = (((s16)w->v1[0] * ppvMng->scale[0]) >> 19);
    wk.cur.y = (((s16)w->v1[1] * ppvMng->scale[1]) >> 19);
    wk.cur.z = (((s16)w->v1[2] * ppvMng->scale[2]) >> 19);
    wk.cur.w = (((s16)w->v1[3] * ppvMng->scale[3]) >> 19) * step;
    n = ev->n - 1;
    seg = n;
    func_002DD038(&wk.prev, &wk.col, &wk.cur);
    func_002DCFB8(&wk.dcol, &wk.prev, seg);
    ref = &D_006A3924->tbl[ev->id];
    wk.draw.matrix = buf->out;
    wk.draw.flags = 0x80;
    wk.draw.params[3] = 0;
    wk.draw.params[2] = 0;
    wk.draw.params[1] = 0;
    wk.draw.params[0] = 0;
    wk.draw.field18 = 0;
    if (ev->b50 != 0) {
        wk.draw.flags = 0x880;
    }
    if (ev->b51 != 0) {
        wk.draw.flags |= 0x400;
    }
    if (ev->b52 != 0) {
        wk.draw.secondMatrix = SLOT_WORK(void, base, ctx, 3);
    } else {
        wk.draw.secondMatrix = 0;
    }
    anm = *ref;
    func_002DD0C0(wk.m0, base->m10);
    func_002DD128(wk.m1);
    t = ev->fC;
    step = ev->f18;
    dt = (t - ev->f10) / seg;
    dstep = step * (dt / t);
    if (step == 0.0f) {
        n = -1;
    }
    idx = w->idx;
    idx0 = idx;
    pts = (Vec4 *)w->pos;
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
    time = w->w1F0;
    div = anm->frames[0].duration;
    frames = anm->packetCount;
    seed = (u16)w->h1F6;
    setup();
    VU0_TAIL_LOAD_RING(&wk.cur, &wk.prev, &wk.diff, &wk.next);
    if (ev->b1D == 0) {
        goto skip;
    }
    for (;;) {
        seed = (seed * 0x80D + 7) & 0xFFFF;
        r = (float)seed / 65535.0f;
        shape = (u8 *)anm + anm->frames[((time + seed) / div) % frames].offset;
        VU0_KE_FTOI0_SB4(&wk.draw.color.channel[0], &wk.col);
        /* DEBT(REG): r reused for the factor keeps the original's $f0/$f1/$f2 assignment */
        r = 1.0f - r * ev->f14;
        wk.tmp.x = t * r;
        VU0_TAIL_AXES_POS(&wk.tmp);
        if (ev->h1E != 0) {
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
    func_002B39C0(0x180);
    if (D_006A3BC4 == 0) {
        w->w1F0 += ev->rate;
    }
}


void func_00291090(char *base, T6_PrEnt *ctx)
{
    Wkq0q8q10q18q20q28w1F0h1F4b1F8 *w = SLOT_WORK(Wkq0q8q10q18q20q28w1F0h1F4b1F8, base, ctx, 0);

    w->b1F8 = 0;
    w->h1F4 = 0;
    w->w1F0 = 0;
    w->h1F6 = func_002EFD78();
    w->q0 = 0;
    w->q8 = 0;
    w->q10 = 0;
    w->q18 = 0;
    w->q20 = 0;
    w->q28 = 0;
}

void func_002910E8(char *base, T6_PrEnt *ctx) {
    Wkq0q8q10q18q20q28w1F0h1F4b1F8 *w = SLOT_WORK(Wkq0q8q10q18q20q28w1F0h1F4b1F8, base, ctx, 0);

    w->b1F8 = 0;
    w->h1F4 = 0;
    w->w1F0 = 0;
    w->q0 = 0;
    w->q8 = 0;
    w->q10 = 0;
    w->q18 = 0;
    w->q20 = 0;
    w->q28 = 0;
}
