/* tu_308 0x288570-0x289808: low; unk_288570 (config/tu_map.tsv) */
/* Module guess: event-script VM / field-event runtime (no __FILE__ string found for this range). */
#include "common.h"
#include "vu0.h"
#include "ffx/u4.h"
#include "ffx/w9.h"
#include "ffx/r6.h"
#include "ffx/t6.h"
#include "ffx/v6.h"

typedef u32 u128 __attribute__((mode(TI)));
extern u128 D_006F2D00[];

typedef struct {
    u64 OFX : 16;
    u64 pad16 : 16;
    u64 OFY : 16;
    u64 pad48 : 16;
} GsXyoffset288570;

void func_00288570(void *arg0, u8 *arg1)
{
    s32 idx;
    void *pkt;
    u64 *p64;
    u32 *p32;
    u128 *p128;
    u8 *env;
    u64 f;
    u64 tex0;
    GsXyoffset288570 *xy;
    u32 x;
    register s32 y __asm__("$4");

    if (arg1[4] == 2) {
        return;
    }

    pkt = func_002B3888(0xB0);
    p64 = (u64 *)pkt;
    p32 = (u32 *)pkt;
    p128 = (u128 *)pkt;
    {
        u8 *db = (u8 *)Sg_GetDBuffDC(&idx);
        s32 off = (idx & 1) * 0x170 + 0x60;
        env = db + off;
    }

    p64[2] = 0x020800D0ULL;
    p64[0] = 0xA08B400000008001ULL;
    p64[1] = 0x000000EE43431EEEULL;
    p64[3] = 0x4CULL;

    f = *(u64 *)env;
    tex0 = ((f & 0xFF) << 5) | (10ULL << 30);
    tex0 |= (((f >> 24) & 0x3F) << 20) | (((f >> 16) & 0x3F) << 14);
    tex0 |= (10 << 26);
    p64[4] = tex0;
    p64[5] = 6ULL;
    p64[6] = 0;
    p64[7] = 0x14ULL;

    xy = (GsXyoffset288570 *)(env + 0x20);
    p32[19] = 0x80;
    p32[18] = 0x80;
    p32[17] = 0x80;
    p32[16] = 0x80;
    x = xy->OFX;
    p32[32] = x;
    p32[24] = x;
    y = xy->OFY;
    {
        u32 ff = 0xFFFFFFFFU;
        register u32 c2000 __asm__("$8");
        register u32 x2000 __asm__("$10");
        register u32 c1a00 __asm__("$9");
        u128 q5;
        s32 y1a00;
        c2000 = 0x2000;
        x2000 = x + 0x2000;
        c1a00 = 0x1A00;
        __asm__("" : "+r"(c2000), "+r"(c1a00) : "r"(ff));
        ((volatile u128 *)p128)[9] = D_006F2D00[0];
        __asm__("" : "+r"(y), "+r"(c2000));
        ((volatile u32 *)p32)[28] = c2000;
        q5 = ((volatile u128 *)D_006F2D00)[5];
        __asm__("" : "+r"(y) : "r"(q5));
        y1a00 = y + 0x1A00;
        __asm__("" : "+r"(x2000) : "r"(y1a00));
        ((volatile u32 *)p32)[32] = x2000;
        ((volatile u32 *)p32)[29] = c1a00;
        ((volatile u32 *)p32)[33] = y1a00;
        ((volatile u32 *)p32)[26] = ff;
        ((volatile u128 *)p128)[10] = q5;
        ((volatile u32 *)p32)[25] = y;
        ((volatile u32 *)p32)[21] = 0;
        ((volatile u32 *)p32)[20] = 0;
        ((volatile u32 *)p32)[34] = ff;
        ((volatile u32 *)p32)[35] = 0;
        ((volatile u32 *)p32)[27] = 0;
    }

    while (*(volatile u32 *)0x1000A000 & 0x100) {
    }
    *(volatile u32 *)0x1000E010 = 4;
    *(volatile u32 *)0x1000A010 = (u32)pkt | 0x80000000;
    *(volatile u32 *)0x1000A020 = 0xB;
    *(volatile u32 *)0x1000A000 = 0x100;
    while (*(volatile u32 *)0x1000A000 & 0x100) {
    }

    func_002B39C0(0xB0);
}

extern void func_002B2A28(void *, s32, s32, s32);

void func_00288780(void)
{
    s32 idx;
    u8 *base = D_006A3BCC;
    u8 *pkt;
    u64 *p64;
    u32 *p32;
    u128 *p128;
    u8 *env;
    u64 f;
    u64 tex0;
    GsXyoffset288570 *xy;
    u32 x;
    s32 y;

    pkt = base + 0x10;
    p64 = (u64 *)pkt;
    p32 = (u32 *)pkt;
    p128 = (u128 *)pkt;
    {
        u8 *db = (u8 *)Sg_GetDBuffDC(&idx);
        s32 off = (idx & 1) * 0x170 + 0x60;
        env = db + off;
    }

    p64[2] = 0x020800D0ULL;
    p64[0] = 0xA08B400000008001ULL;
    p64[1] = 0x000000EE43431EEEULL;
    p64[3] = 0x4CULL;

    f = *(u64 *)env;
    tex0 = ((f & 0xFF) << 5) | (10ULL << 30);
    tex0 |= (((f >> 24) & 0x3F) << 20) | (((f >> 16) & 0x3F) << 14);
    tex0 |= (10 << 26);
    p64[4] = tex0;
    p64[5] = 6ULL;
    p64[6] = 0;
    p64[7] = 0x14ULL;

    xy = (GsXyoffset288570 *)(env + 0x20);
    p32[19] = 0x80;
    p32[18] = 0x80;
    p32[17] = 0x80;
    p32[16] = 0x80;
    x = xy->OFX;
    p32[32] = x;
    p32[24] = x;
    y = xy->OFY;
    *(u128 *)(pkt + 0x90) = D_006F2D00[0];
    p32[20] = 0;
    *(u128 *)(pkt + 0xA0) = D_006F2D00[5];
    p32[35] = 0;
    p32[27] = 0;
    p32[34] = 0xFFFFFFFF;
    p32[28] = 0x2000;
    p32[32] = x + 0x2000;
    p32[29] = 0x1A00;
    p32[33] = y + 0x1A00;
    p32[26] = 0xFFFFFFFF;
    p32[25] = y;
    p32[21] = 0;
    func_002B2A28(D_006A3BCC, 0xC, 0xF, 0);
    D_006A3BCC = base + 0xD0;
}


void func_00288910(ScriptWork *base, void *ev, T6_PrEnt *ctx)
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

/* Event record of the trail drawers (func_002889F0 and its siblings). DEBT(NAME): field names are guesses. */
typedef struct Ev2889F0 {
    u8 pad0[4];
    u32 id;         /* 0x04 */
    u16 rate;       /* 0x08 */
    u8 padA[6];
    s16 col[4];     /* 0x10 */
    float f18;
    float f1C;
    u16 n;          /* 0x20 */
} Ev2889F0;

/* Work area at slot[0]: WkRing plus the animation clock of the shape drawn along the ring. */
typedef struct WkTrail {
    u8 count;
    u8 cur;
    u16 time;
    u16 frame;
    u8 pad6[0xA];
    Vec4 v[1];
} WkTrail;

/* Animation table of a shape set: per frame the offset of the shape, its duration and a loop flag (0x80). */
typedef struct TrailAnmEnt {
    s16 ofs;
    s16 dur;
    s8 flag;
    u8 pad5[3];
} TrailAnmEnt;

typedef struct TrailAnm {
    u8 pad0[6];
    s16 frames;
    u8 pad8[8];
    TrailAnmEnt ent[1];
} TrailAnm;

/* draw parameter block of func_002CD590 (see Draw25CD18 in abm_25AEB0.c) */
typedef struct TrailDraw {
    u16 x00;
    u16 x02;
    u8 col[4];
    union {
        u32 w;
        u16 h[2];
    } x08; /* cleared as a word by func_002889F0 and as two halves by func_00289160 */
    u16 x0C;
    u16 x0E;
    void *x10;
    u8 *x14;
    u8 x18;
    u8 pad19[3];
    u32 x1C;
    u8 pad20[0x10];
} TrailDraw;

void func_002DCFB8(void *dst, void *a, float s);

/* Draws the shape n times along the ring of recorded positions, stepping a fixed distance back along the path for
 * each copy while the colour and the scale fade linearly, then advances the shape animation. */
void func_002889F0(ScriptWork *base, Ev2889F0 *ev, T6_PrEnt *ctx)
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
        TrailDraw draw;
    } wk;
    T6_ColMgr *mng = ppvMng;
    s16 *c;
    WkTrail *w;
    u8 *shape;
    TrailAnm *anm;
    TrailAnmEnt *ent;
    Vec4 *pts;
    int n;
    int idx0;
    int idx;
    int last;
    u16 old;
    TrailAnm **ref;
    float t;
    float dt;
    float step;
    float dstep;
    float acc;
    float seg; /* DEBT(FAKE): also holds the float copy count before the loop (one register, $f23) */
    float rest;

    if (ev->id == 0xFFFF) {
        return;
    }
    c = SLOT_WORK(s16, base, ctx, 1);
    wk.col.x = (c[0] * mng->scale[0]) >> 19;
    wk.col.y = (c[1] * mng->scale[1]) >> 19;
    wk.col.z = (c[2] * mng->scale[2]) >> 19;
    wk.col.w = (c[3] * mng->scale[3]) >> 19;
    wk.cur.x = (ev->col[0] * mng->scale[0]) >> 19;
    wk.cur.y = (ev->col[1] * mng->scale[1]) >> 19;
    wk.cur.z = (ev->col[2] * mng->scale[2]) >> 19;
    wk.cur.w = (ev->col[3] * mng->scale[3]) >> 19;
    n = ev->n - 1;
    seg = n;
    func_002DD038(&wk.prev, &wk.col, &wk.cur);
    func_002DCFB8(&wk.dcol, &wk.prev, seg);
    w = SLOT_WORK(WkTrail, base, ctx, 0);
    wk.draw.x02 = 0x80;
    ref = (TrailAnm **)&D_006A3924->tbl[ev->id];
    wk.draw.x18 = 0; /* DEBT(ORDER): between the table lookup and its load */
    anm = *ref;
    ent = &anm->ent[w->frame];
    wk.draw.x10 = wk.m1;
    wk.draw.x08.w = 0;
    wk.draw.x1C = 0;
    wk.draw.x0C = 0;
    wk.draw.x0E = 0;
    shape = (u8 *)anm + ent->ofs;
    func_002DD0C0(wk.m0, base->m10);
    VU0_KE_SCALE_XYZ(&wk.m0[0], &wk.m0[0], mng->pose.scale[0]);
    VU0_KE_SCALE_XYZ(&wk.m0[1], &wk.m0[1], mng->pose.scale[1]);
    t = 1.0f;
    func_002DD128(wk.m1);
    step = ev->f1C;
    dt = (t - ev->f18) / seg;
    dstep = step * dt;
    if (step == 0.0f) {
        n = -1;
    }
    idx = w->cur;
    idx0 = idx;
    pts = w->v;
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
    for (;;) {
        VU0_KE_FTOI0_SB4(&wk.draw.col[0], &wk.col);
        VU0_KE_SCALE_XYZ(&wk.m1[0], &wk.m0[0], t);
        VU0_KE_SCALE_XYZ(&wk.m1[1], &wk.m0[1], t);
        VU0_KE_APPLY_MATRIX(&wk.m1[3], D_006A39B0, &wk.cur);
        VU0_MUL_MATRIX(wk.m1, D_006A3A70, wk.m1);
        wk.draw.x14 = D_006A3BCC;
        D_006A3BCC = func_002CD590(shape, &wk.draw);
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
        if (w->time >= ent->dur) {
            w->time -= ent->dur;
            old = w->frame;
            w->frame = old + 1;
            if (w->frame >= anm->frames) {
                if (ent->flag & 0x80) {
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


void func_00289058(char *base, T6_PrEnt *ctx) {
    Wkb0b1h2h4 *w = SLOT_WORK(Wkb0b1h2h4, base, ctx, 0);

    w->b0 = 0x1F;
    w->h4 = 0;
    w->b1 = 0;
    w->h2 = 0;
}

void func_00289080(ScriptWork *base, void *ev, T6_PrEnt *ctx)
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

/* Event record of func_00289160. DEBT(NAME): field names are guesses. */
typedef struct Ev289160 {
    u8 pad0[4];
    u32 id;         /* 0x04 */
    u16 rate;       /* 0x08 */
    u8 padA[2];
    float fC;       /* scale of the first copy */
    float f10;      /* scale of the last copy */
    u8 c0[4];       /* 0x14 colour of the first copy */
    u8 c1[4];       /* 0x18 colour of the last copy */
    float f1C;      /* distance between copies */
    u16 n;          /* 0x20 */
    u8 b22;         /* draw the first copy */
} Ev289160;

/* Like func_002889F0, with 8-bit colours faded by the alpha of slot 1 and an optional first copy. */
void func_00289160(ScriptWork *base, Ev289160 *ev, T6_PrEnt *ctx)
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
        TrailDraw draw;
    } wk;
    T6_ColMgr *mng = ppvMng;
    s16 *c;
    WkTrail *w;
    u8 *shape;
    TrailAnm *anm;
    TrailAnmEnt *ent;
    Vec4 *pts;
    int n;
    int idx0;
    int idx;
    int last;
    u16 old;
    TrailAnm **ref;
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
    wk.col.x = (ev->c0[0] * mng->scale[0]) >> 12;
    wk.col.y = (ev->c0[1] * mng->scale[1]) >> 12;
    wk.col.z = (ev->c0[2] * mng->scale[2]) >> 12;
    wk.col.w = ((ev->c0[3] * mng->scale[3]) >> 12) * step;
    wk.cur.x = (ev->c1[0] * mng->scale[0]) >> 12;
    wk.cur.y = (ev->c1[1] * mng->scale[1]) >> 12;
    wk.cur.z = (ev->c1[2] * mng->scale[2]) >> 12;
    wk.cur.w = ((ev->c1[3] * mng->scale[3]) >> 12) * step;
    n = ev->n - 1;
    seg = n;
    func_002DD038(&wk.prev, &wk.col, &wk.cur);
    func_002DCFB8(&wk.dcol, &wk.prev, seg);
    w = SLOT_WORK(WkTrail, base, ctx, 0);
    wk.draw.x02 = 0x80;
    ref = (TrailAnm **)&D_006A3924->tbl[ev->id];
    wk.draw.x18 = 0; /* DEBT(ORDER): between the table lookup and its load */
    anm = *ref;
    ent = &anm->ent[w->frame];
    wk.draw.x10 = wk.m1;
    wk.draw.x0E = 0;
    wk.draw.x0C = 0;
    wk.draw.x08.h[1] = 0;
    wk.draw.x08.h[0] = 0;
    wk.draw.x1C = 0;
    shape = (u8 *)anm + ent->ofs;
    func_002DD0C0(wk.m0, base->m10);
    VU0_KE_SCALE_XYZ(&wk.m0[0], &wk.m0[0], mng->pose.scale[0]);
    VU0_KE_SCALE_XYZ(&wk.m0[1], &wk.m0[1], mng->pose.scale[1]);
    func_002DD128(wk.m1);
    t = ev->fC;
    step = ev->f1C;
    dt = (t - ev->f10) / seg;
    dstep = step * (dt / t);
    if (step == 0.0f) {
        n = -1;
    }
    idx = w->cur;
    idx0 = idx;
    pts = w->v;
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
    if (ev->b22 == 0) {
        goto skip;
    }
    for (;;) {
        VU0_KE_FTOI0_SB4(&wk.draw.col[0], &wk.col);
        VU0_KE_SCALE_XYZ(&wk.m1[0], &wk.m0[0], t);
        VU0_KE_SCALE_XYZ(&wk.m1[1], &wk.m0[1], t);
        VU0_KE_APPLY_MATRIX(&wk.m1[3], D_006A39B0, &wk.cur);
        VU0_MUL_MATRIX(wk.m1, D_006A3A70, wk.m1);
        wk.draw.x14 = D_006A3BCC;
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
        if (w->time >= ent->dur) {
            w->time -= ent->dur;
            old = w->frame;
            w->frame = old + 1;
            if (w->frame >= anm->frames) {
                if (ent->flag & 0x80) {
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


void func_002897E0(char *base, T6_PrEnt *ctx) {
    Wkb0b1h2h4 *w = SLOT_WORK(Wkb0b1h2h4, base, ctx, 0);

    w->b0 = 0x1F;
    w->h4 = 0;
    w->b1 = 0;
    w->h2 = 0;
}
