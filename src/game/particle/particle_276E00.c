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

INCLUDE_ASM("build/ee_asm/game/particle/particle_276E00", func_002773A0);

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
