/* tu_299 0x276e00-0x2781c8: medium; unk_276E00 (config/tu_map.tsv) */
#include "common.h"
#include "ffx/w8.h"
#include "ffx/q6.h"
#include "ffx/t6.h"
#include "ffx/w9.h"
#include "ffx/u4.h"
#include "ffx/r6.h"
#include "ffx/v6.h"

int func_00276E00(T6_PObj *o, T6_PKey *k, ScriptCtx *ctx)
{
    T6_PSysB *s = SLOT_WORK(T6_PSysB, o, ctx, 0);

    s->parts = pppMemAlloc(D_006A3924, D_006A3924->sub, k->count * 0xA0);
    if (s->parts == 0) {
        return 0;
    }
    func_002EF0D0(s->parts, 0, k->count * 0xA0);
    s->rec = pppMemAlloc(D_006A3924, D_006A3924->sub, s->nrec * 8);
    if (s->rec == 0) {
        return 0;
    }
    func_002EF0D0(s->rec, 0, s->nrec * 8);
    return 1;
}

void func_00276EC8(T6_PObj *o, ScriptCtx *ctx)
{
    T6_PLife *life = *o->life;
    T6_PSysB *s = SLOT_WORK(T6_PSysB, o, ctx, 0);

    func_002DD128(s);
    s->w44 = 0;
    s->w48 = 0;
    s->parts = 0;
    s->rec = 0;
    s->nrec = (life->len - life->start) / 4096 + 1;
    s->done = 0;
}

void func_00276F50(char *base, ScriptCtx *ctx)
{
    Wkp40p4C *w = SLOT_WORK(Wkp40p4C, base, ctx, 0);

    if (w->p40 != 0) {
        func_00267028(D_006A3924, D_006A3924->sub, w->p40);
        w->p40 = 0;
    }
    if (w->p4C != 0) {
        func_00267028(D_006A3924, D_006A3924->sub, w->p4C);
        w->p4C = 0;
    }
}

void func_00276FB8(T6_PObj *o, T6_PKey *k, ScriptCtx *ctx)
{
    T6_PLife *life = *o->life;
    T6_PSysB *s = SLOT_WORK(T6_PSysB, o, ctx, 0);
    T6_PRec *src;
    Particle *p;
    int t;
    int i;
    int n;

    if (k->id == 0xFFFF) {
        return;
    }
    if (D_006A3924->tbl[k->id] == 0) {
        return;
    }
    if (s->parts == 0 && !func_00276E00(o, k, ctx)) {
        return;
    }
    t = o->t;
    n = t / 4096;
    if (s->done == 0 && n < s->nrec) {
        src = SLOT_WORK(T6_PRec, o, ctx, 1);
        s->rec[n].h[0] = src->h[0];
        s->rec[n].h[1] = src->h[1];
        s->rec[n].h[2] = src->h[2];
        s->rec[n].h[3] = src->h[3];
    }
    if (t >= life->len - 0x1000) {
        p = s->parts;
        n = k->count;
        for (i = 0; i < n; i++, p++) {
            if (p->flags & 1) {
                break;
            }
        }
        if (i < n) {
            o->t = t - 0x1000;
        }
        s->done = 1;
    }
    if (D_006A3BC4 == 0) {
        if (ppvMng->b1D == 0) {
            func_00277298(o, k, ctx);
        }
        func_002773A0(o, k, ctx, s);
        func_00278000(k, s);
    }
}

#include "vu0.h"
extern void op_rot_m_z(void *, void *, float);

void func_00277188(u8 *a0, u8 *a1, void *a2)
{
    *(s16 *)(a0 + 0x4) = 0;
    *(s16 *)(a0 + 0x6) = 0;
    *(s32 *)(a0 + 0x8) = 0;
    *(u32 *)(a0 + 0x0) |= 1;
    VU0_SQC2(0, 0, a0 + 0x10);
    *(float *)(a0 + 0x20) = *(float *)(a1 + 0x30);
    *(float *)(a0 + 0x24) = *(float *)(a1 + 0x34);
    *(float *)(a0 + 0x28) = *(float *)(a1 + 0x38);
    *(float *)(a0 + 0x2C) = 0.0f;
    func_00270E40(a0 + 0x20, a1 + 0x40, 0);
    *(float *)(a0 + 0x30) = *(float *)(a1 + 0x60);
    *(float *)(a0 + 0x34) = *(float *)(a1 + 0x64);
    *(float *)(a0 + 0x38) = *(float *)(a1 + 0x68);
    *(float *)(a0 + 0x3C) = 0.0f;
    func_00270EE8(a0 + 0x30, a1 + 0x70, 0);
    *(float *)(a0 + 0x40) = *(float *)(a1 + 0x80);
    *(float *)(a0 + 0x44) = *(float *)(a1 + 0x84);
    *(float *)(a0 + 0x48) = *(float *)(a1 + 0x88);
    *(float *)(a0 + 0x4C) = 0.0f;
    VU0_SQC2(0, 0, a0 + 0x50);
    func_00270E40(a0 + 0x50, a1 + 0xA0, 0);
    func_002DD128(a0 + 0x60);
    op_rot_m_z(a0 + 0x60, a0 + 0x60, *(float *)(a0 + 0x58) * 4096.0f / 360.0f);
}

extern u8 D_006A3970[];

void func_00277298(struct T6_PObj *o, struct T6_PKey *k, ScriptCtx *ctx)
{
    u8 *a0 = (u8 *)o;
    u8 *a1 = (u8 *)k;
    u8 *a2 = (u8 *)ctx;
    u8 *s1 = a0 + (**(u32 **)(a2 + 0xC) + 0xA0);
    float mat[4][4];
    register int i __asm__("$19");

    if (*(s32 *)(s1 + 0x44) == 0) {
        register u32 cnt __asm__("$2");
        func_002DCF48((u32)mat, (u32)D_006A3970);
        i = 0;
        cnt = a1[0xB0];
        if (cnt != 0) {
            do {
                u8 *p = *(u8 **)(s1 + 0x40) + *(u32 *)(s1 + 0x48) * 0xA0;
                register u8 *q;
                register u32 idx __asm__("$2");
                func_00277188(p, a1, s1);
                q = p + 0x10;
                __asm__("" : "+r"(q));
                VU0_LQC2(31, 0, &mat[3][0]);
                VU0_SQC2(31, 0, q);
                func_00270E40(q, a1 + 0x10, a1[0x20]);
                idx = *(u32 *)(s1 + 0x48) + 1;
                *(u32 *)(s1 + 0x48) = idx;
                if (idx >= *(u32 *)(a1 + 0x8)) {
                    *(u32 *)(s1 + 0x48) = 0;
                }
                {
                    register int lim __asm__("$2") = a1[0xB0];
                    if (++i >= lim) {
                        break;
                    }
                }
            } while (1);
        }
        *(s32 *)(s1 + 0x44) = a1[0xB1] - 1;
    } else {
        (*(s32 *)(s1 + 0x44))--;
    }
}

typedef struct {
    /* 0x00 */ u16 unk00;
    /* 0x02 */ u16 flags;
    /* 0x04 */ u8 col[4];
    /* 0x08 */ u64 unk08;
    /* 0x10 */ void *mtx;
    /* 0x14 */ u8 *pkt;
    /* 0x18 */ u8 unk18;
    /* 0x1C */ void *mtx2;
    /* 0x20 */ u32 pad20[4];
} Pkt2773A0;

#define k ((u8 *)k_)
void func_002773A0(T6_PObj *o, T6_PKey *k_, ScriptCtx *ctx, T6_PSysB *s_)
{
    Pkt2773A0 pkt;
    float m30[4][4] __attribute__((aligned(16)));
    float m70[4][4] __attribute__((aligned(16)));
    float mB0[4][4] __attribute__((aligned(16)));
    float mF0[4][4] __attribute__((aligned(16)));
    float m130[4][4] __attribute__((aligned(16)));
    float m170[4][4] __attribute__((aligned(16)));
    float m1B0[4][4] __attribute__((aligned(16)));
    float m1F0[4][4] __attribute__((aligned(16)));
    float pos[4];
    u8 *s = (u8 *)s_;
    u8 **entry;
    u8 *shape;
    u8 *data;
    u8 *part;
    float *w;
    s32 n;
    s32 i;
    float zero;

    if (*(u32 *)(k + 4) == 0xFFFF) {
        return;
    }
    entry = *(u8 ***)((u8 *)D_006A3924 + 0x24) + *(u32 *)(k + 4);
    pkt.flags = 0;
    if (k[0xB2] != 0) {
        pkt.flags = 0x800;
    }
    if (k[0xB3] != 0) {
        pkt.flags |= 0x400;
    }
    if (k[0xB4] != 0) {
        pkt.mtx2 = m70;
    } else {
        pkt.mtx2 = 0;
    }
    pkt.unk18 = 0;
    data = *entry;
    zero = 0.0f;
    pkt.unk08 = 0;
    pkt.mtx = m30;
    func_002DD0C0(mF0, D_006A3970);
    mF0[3][2] = zero;
    mF0[3][1] = zero;
    mF0[3][0] = zero;
    func_002DCF48(mF0, mF0);
    func_002DD0C0(m170, D_006A3930);
    func_002DCEC8(m170[0], m170[0]);
    func_002DCEC8(m170[1], m170[1]);
    func_002DCEC8(m170[2], m170[2]);
    m170[3][2] = zero;
    m170[3][1] = zero;
    m170[3][0] = zero;
    func_002DCF48(m170, m170);
    func_002DCE38(mF0, m170, mF0);
    func_002DD128(m170);
    if (*(float *)(k + 0xD0) != zero || *(float *)(k + 0xD4) != zero || *(float *)(k + 0xD8) != zero) {
        m170[0][0] = *(float *)(k + 0xD0);
        m170[1][1] = *(float *)(k + 0xD4);
        m170[2][2] = *(float *)(k + 0xD8);
    } else {
        m170[2][2] = 1.0f;
        m170[1][1] = 1.0f;
        m170[0][0] = 1.0f;
    }
    m170[3][0] = *(float *)(k + 0xC0);
    m170[3][1] = *(float *)(k + 0xC4);
    m170[3][2] = *(float *)(k + 0xC8);
    func_002DD128(m130);
    VU0_MUL_MATRIX(m1B0, D_006A3A70, D_006A3970);
    VU0_MUL_MATRIX(m1F0, m1B0, D_006A3930);
    part = *(u8 **)(s + 0x40);
    w = (float *)((u8 *)o + (ctx->info->slot[2] + 0xA0));
    n = *(s32 *)(k + 8);
    pos[0] = w[0] - ((float *)D_006A3930)[12];
    pos[1] = w[1] - ((float *)D_006A3930)[13];
    pos[2] = w[2] - ((float *)D_006A3930)[14];
    pos[3] = 0.0f;
    for (i = 0; i < n; i++, part += 0xA0) {
        if (*(u32 *)part & 1) {
            /* DEBT(CAST): keys[h6].ofs of the shape header at +0x10; the integer sum keeps the index first */
            shape = data + *(s16 *)(((*(u16 *)(part + 6) << 3) + (s32)data) + 0x10);
            MMI_MUL_COLOR(pkt.col, *(u8 **)(s + 0x4C) + (*(s32 *)(part + 8) << 3), (u8 *)ppvMng + 0x70);
            func_002DD128(mB0);
            mB0[0][0] = *(float *)(part + 0x30);
            mB0[1][1] = *(float *)(part + 0x34);
            mB0[2][2] = *(float *)(part + 0x38);
            VU0_MUL_MATRIX(mB0, part + 0x60, mB0);
            m130[3][0] = *(float *)(part + 0x10) + pos[0];
            m130[3][1] = *(float *)(part + 0x14) + pos[1];
            m130[3][2] = *(float *)(part + 0x18) + pos[2];
            VU0_MUL_MATRIX(m30, mF0, mB0);
            VU0_MUL_MATRIX(m30, m130, m30);
            VU0_MUL_MATRIX(m30, m1F0, m30);
            if (k[0xB4] != 0) {
                VU0_MUL_MATRIX(m70, mF0, mB0);
                switch (k[0xE0]) {
                case 0:
                    VU0_MUL_MATRIX(m70, m170, m70);
                    VU0_MUL_MATRIX(m70, m130, m70);
                    VU0_MUL_MATRIX(m70, m1F0, m70);
                    break;
                case 1:
                    VU0_MUL_MATRIX(m70, m130, m70);
                    VU0_MUL_MATRIX(m70, D_006A3930, m70);
                    VU0_MUL_MATRIX(m70, D_006A3970, m70);
                    VU0_MUL_MATRIX(m70, m170, m70);
                    VU0_MUL_MATRIX(m70, D_006A3A70, m70);
                    break;
                case 2:
                    VU0_MUL_MATRIX(m70, m130, m70);
                    VU0_MUL_MATRIX(m70, D_006A3930, m70);
                    VU0_MUL_MATRIX(m70, m170, m70);
                    VU0_MUL_MATRIX(m70, m1B0, m70);
                    break;
                }
            }
            pkt.pkt = D_006A3BCC;
            D_006A3BCC = (u8 *)func_002CD590(shape, &pkt);
        }
    }
}
#undef k


void func_00278000(PtEmitterB *e, PtOwnerB *o)
{
    PtAnim *anim = D_006A3924->tbl[e->id];
    Particle *p = o->parts;
    PtKey *k;
    int i;
    u16 f;
    int n = e->count;

    for (i = 0; i < n; i++, p++) {
        if (p->flags & 1) {
            p->age++;
            k = &anim->keys[p->frame];
            if (p->age >= o->nrec) {
                p->flags &= ~1;
            }
            p->vel.x += e->velB.x;
            p->vel.y += e->velB.y;
            p->vel.z += e->velB.z;
            func_002DD020(&p->v10, &p->v10, &p->vel);
            p->acc.x += e->accB.x;
            p->acc.y += e->accB.y;
            p->acc.z += e->accB.z;
            p->pos.x += p->acc.x;
            p->pos.y += p->acc.y;
            p->pos.z += p->acc.z;
            p->time += e->speed.h;
            if (p->time >= k->dur) {
                p->time -= k->dur;
                f = p->frame;
                if (++p->frame >= anim->frames) {
                    if (k->flags & 0x80) {
                        p->frame = 0;
                    } else {
                        p->frame = f;
                    }
                    p->time = 0;
                }
            }
        }
    }
}
