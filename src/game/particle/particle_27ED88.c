/* tu_304 0x27ed88-0x27f2e8: low; unk_27ED88 (config/tu_map.tsv) */
/* Module guess: event-script VM / field-event runtime (no __FILE__ string found for this range). */
#include "common.h"
#include "vu0.h"
#include "ffx/w6.h"
#include "ffx/r6.h"
#include "ffx/w9.h"
#include "ffx/q6.h"
#include "ffx/u4.h"
#include "ffx/v6.h"
#include "ffx/g4.h"

void func_0027ED88(int a, R6Wvec *w) {
    w->w0 = a;
    w->w8 = 0;
    w->w4 = 0;
}

void func_0027ED98(char *base, ScriptCtx *ctx) {
    Wkw0w4w8 *w = SLOT_WORK(Wkw0w4w8, base, ctx, 1);

    w->w0 = 0;
}

void func_0027EDB0(void) {
}

void func_0027EDB8(void) {
}

void func_0027EDC0(char *base, U4WrapKey *k, ScriptCtx *ctx)
{
    R6Wvec *w = SLOT_WORK(R6Wvec, base, ctx, 1);

    if (w->w0 == 0) {
        func_0027ED88((int)k, w);
    }
    func_0027EE38(base, k, ctx);
    func_0027EED0(base, k, ctx);
}

void func_0027EE38(char *base, U4WrapKey *k, ScriptCtx *ctx)
{
    U4WrapPos *p = SLOT_WORK(U4WrapPos, base, ctx, 1);
    u32 w;
    u32 h;

    p->x += k->dx;
    p->y += k->dy;
    w = k->w << 8;
    h = k->h << 8;
    if (p->x < 0) {
        p->x += w;
    }
    if ((u32)p->x >= w) {
        p->x -= w;
    }
    if (p->y < 0) {
        p->y += h;
    }
    if ((u32)p->y >= h) {
        p->y -= h;
    }
}

/* ppvMng is declared (with its struct) further down in this unit */
extern u8 *ppvMng_27EED0 __asm__("ppvMng");
typedef union {
    u_long128 q;
    unsigned long d[2];
    u32 w[4];
} QW27EED0;
typedef struct {
    QW27EED0 *base;
    QW27EED0 *ptr;
    s32 size;
} PrcPacket27EED0;

extern void prcPacketDataClose(PrcPacket27EED0 *);
extern void rcCalcTex0Prm(int w, int h, int *tw, int *th, int *tbw);
extern void func_002B2E50(void *fn, void *arg, int a, int b);

void func_0027EED0(char *base, U4WrapKey *k_raw, ScriptCtx *ctx)
{
    PrcPacket27EED0 pkt;
    union { u64 d; u32 w; u8 b[4]; } col; /* 8 bytes of frame */
    int tw;
    int th;
    int tbw;
    u8 *k = (u8 *)k_raw;
    QW27EED0 *q;
    U4WrapPos *p;
    char *src;

    pkt.base = (QW27EED0 *)D_006A3BCC;
    q = pkt.ptr = pkt.base + 1;
    src = base + (ctx->info->slot[0] + 0xA0);
    base = (char *)SLOT_WORK(U4WrapPos, base, ctx, 1); /* the position work replaces base (same register) */
    pkt.size = 0x7FFFFFFF;
    MMI_MUL_COLOR(&col, src, ppvMng_27EED0 + 0x70);
    rcCalcTex0Prm(*(s32 *)(k + 0xC), *(s32 *)(k + 0x10), &tw, &th, &tbw);
    q->d[0] = 0x1000000000000006ULL;
    q->d[1] = 0xE;
    q++;
    q->d[0] = SCE_GS_SET_TEX0(*(u32 *)(k + 4), tbw, 0x13, tw, th, 1, 0, *(u32 *)(k + 8), 0, 0, 0, 1);
    q->d[1] = 6;
    q++;
    q->w[0] = k[0x24];
    q->w[1] = k[0x25];
    q->d[1] = 0x42;
    q++;
    q->w[0] = col.w;
    q->d[1] = 1;
    q->w[1] = 0;
    q++;
    q->d[0] = 0;
    q->d[1] = 8;
    q++;
    q->d[0] = 0x3000F;
    q->d[1] = 0x47;
    q++;
    q->d[0] = 0x131000108ULL;
    q->d[1] = 0x4E;
    q++;
    {
        int x = ((U4WrapPos *)base)->x >> 4;
        int y = ((U4WrapPos *)base)->y >> 4;
        int w = *(s32 *)(k + 0x14);
        int h = *(s32 *)(k + 0x18);
        int sx = 0x6FF8; /* DEBT(ORDER): a named local; the constant is materialised here, before the tag below */

    q->d[0] = 0x40AB400000000001ULL;
    q->d[1] = 0x5353;
    q++;
    q->w[0] = x;
    q->w[1] = y;
    q++;
    q->w[0] = sx;
    q->w[1] = 0x72F8;
    q->d[1] = 0;
    q++;
    q->w[0] = x + (w << 4);
    q->w[1] = y + (h << 4);
    q++;
    q->w[0] = 0x8FF8;
    q->w[1] = 0x8CF8;
    q->d[1] = 0;
    q++;
    }
    q->d[0] = 0x1000000000000001ULL;
    q->d[1] = 0xE;
    q++;
    q->d[0] = 0x31000108;
    q->d[1] = 0x4E;
    q++;
    pkt.ptr = q;
    prcPacketDataClose(&pkt);
    D_006A3BCC = (u8 *)(++pkt.ptr);
    func_002B2E50(func_0027F178, pkt.base, 0, 1);
}


void func_0027F178(int a) {
    func_00270C80(a);
}

#include "ffx/t6.h"

int func_0027F180(char *base, void *ev, EvFrameCb cb, u16 *work, int a, int b, int c)
{
    int out[4];
    T6_LtGrp *grp;
    T6_LtPt *pts;
    u8 rand_mode = b;
    u8 count = c;
    int idx;

    pts = ((T6_LtWork *)base)->pts;
    grp = &D_006A3924->grp[(s16)a];
    if (pts == 0) {
        pts = D_006A3924->res[grp->res].pts;
    }
    if (rand_mode != 0) {
        idx = func_00282628() % grp->n;
    } else {
        idx = *work;
    }
    while (count != 0) {
        cb(base, ev, &pts[grp->idx[idx]], out);
        if (out[0] == 0) {
            return 0;
        }
        if (rand_mode != 0) {
            idx = func_00282628() % grp->n;
        } else {
            idx++;
            if (idx >= grp->n) {
                idx = 0;
            }
        }
        count--;
    }
    *work = idx;
    return 1;
}
