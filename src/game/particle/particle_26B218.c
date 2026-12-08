/* tu_291 0x26b218-0x26bde0: low; unk_26B218 (config/tu_map.tsv) */
#include "common.h"
#include "vu0.h"
#include "ffx/r6.h"
#include "ffx/w9.h"
#include "ffx/w8.h"
#include "ffx/q6.h"
#include "ffx/u4.h"
#include "ffx/v6.h"
#include "ffx/t6.h"

typedef struct P26B218Key {
    int w0;
    u32 id;
    int w8;
    s16 grp;
} P26B218Key;

void func_0026B218(T6_MtxNode *base, P26B218Key *k, ScriptCtx *ctx)
{
    T6_LtGrp *grp;
    T6_LtPt *pt;
    R6Vec3 *dst;
    u16 *idxp;
    Vec4 v;

    if (k->id != 0xFFFFFFFF && k->grp >= 0) {
        idxp = SLOT_WORK(u16, base, ctx, 0);
        grp = &D_006A3924->grp[k->grp];
        pt = &D_006A3924->res[grp->res].pts[grp->idx[*idxp]];
        dst = SLOT_WORK(R6Vec3, base, ctx, 1);
        v.x = pt->x;
        v.y = pt->y;
        v.z = pt->z;
        v.w = 1.0f;
        func_002DCE08(&v, base->parent->m, &v);
        dst->x = v.x;
        dst->y = v.y;
        dst->z = v.z;
    }
}

void func_0026B318(char *base, ScriptCtx *ctx) {
    Wkh0h2 *w = SLOT_WORK(Wkh0h2, base, ctx, 0);

    w->h2 = w->h0 = 0;
}

void func_0026B338(ScriptWork *base, V6EvRefC *ev, T6_LtPt *pt)
{
    T6_MemEnt *e;
    T6_Mem *m;
    R6Vec3 *dst;
    Vec4 v;

    if (ev->idx != 0xFFFFFFFF) {
        e = &ppvMng->p3C[ev->idx];
        if (e == 0) {
            m = 0;
        } else {
            m = func_00267320(ppvMng, e);
            if (m == 0) {
                return;
            }
            m->user = base;
        }
        v.x = pt->x;
        v.y = pt->y;
        v.z = pt->z;
        v.w = 1.0f;
        func_002DCE08(&v, base->m10, &v);
        dst = (R6Vec3 *)((char *)m + (ev->ofs + 0xA0));
        dst->x = v.x;
        dst->y = v.y;
        dst->z = v.z;
    }
}

typedef struct {
    u16 h0;
    u16 h2;
} Wku16_26B;

typedef struct {
    s32 w0;
    s16 grp;
    u8 count;
    u8 wait;
    u8 mode;
    u8 pad9[3];
    s32 idx;
    s32 ofs;
} EvSpawn26B;

static inline float rand_01(void) {
    float a;
    register int t __asm__("$8");

    MIPS_ADDI0(t, -1);
    VU0_QMTC2_NI(2, t);
    VU0_OP("vrxor R, $vf2x");
    VU0_OP("vitof0.x $vf2, $vf2");
    VU0_OP("vrnext.x $vf1, R");
    VU0_OP("vadd.x $vf1, $vf1, $vf2");
    VU0_QMFC2_NI(a, 1);
    return a;
}

void func_0026B430(ScriptWork *base, EvSpawn26B *ev, ScriptCtx *ctx)
{
    Wku16_26B *w = SLOT_WORK(Wku16_26B, base, ctx, 0);
    T6_LtGrp *grp;
    T6_LtPt *pts;
    T6_LtPt pt;
    int i;

    if (D_006A3BC4 != 0) {
        return;
    }
    if (ev->grp < 0) {
        return;
    }
    if (w->h2 == 0) {
        grp = &D_006A3924->grp[ev->grp];
        pts = *(T6_LtPt **)((char *)base + 0x90);
        if (pts == 0) {
            pts = D_006A3924->res[grp->res].pts;
        }
        i = ev->count;
        switch (ev->mode) {
        case 0:
            while (i-- != 0) {
                if (w->h0 >= grp->n) {
                    w->h0 = 0;
                }
                pt = pts[grp->idx[w->h0++]];
                func_0026B338(base, (V6EvRefC *)ev, &pt);
            }
            break;
        case 1:
            while (i-- != 0) {
                register float r __asm__("$f1") = rand_01();
                pt = pts[grp->idx[(int)(r * (float)grp->n)]];
                func_0026B338(base, (V6EvRefC *)ev, &pt);
            }
            break;
        }
        w->h2 = ev->wait;
    }
    w->h2--;
}

void func_0026B648(void) {
}

void func_0026B650(void) {
}

void func_0026B658(char *base, ScriptCtx *ctx) {
    Wkh0h2 *w = SLOT_WORK(Wkh0h2, base, ctx, 0);

    w->h2 = w->h0 = 0;
}

/* DEBT(CAST) */ /* DEBT(GOTO) */
void func_0026B678(ScriptWork *arg0, void *arg1, void *arg2) {
    T6_Mem *var_4;
    T6_MemEnt *temp_5;
    s32 temp_3;
    void *temp_2;

    temp_3 = (*(s32 *)((u8 *)(arg1) + (0xC)));
    if (temp_3 != 0xFFFFFFFF) {
        temp_5 = &ppvMng->p3C[temp_3];
        __asm__ volatile("" : "+r"(temp_5));
        if (temp_5 != 0) {
            var_4 = func_00267320(ppvMng, temp_5);
            if (var_4 != 0) {
                var_4->user = arg0;
                goto block_4;
            }
        } else {
            var_4 = 0;
block_4:
            __asm__ volatile("" : : : "memory");
            temp_2 = ((T6_Mem *)((u8 *)var_4 + (((*(s32 *)((u8 *)(arg1) + (0x10))) + 0xA0))));
            (*(float *)((u8 *)(temp_2) + (0))) = (float) (*(s16 *)((u8 *)(arg2) + (0)));
            (*(float *)((u8 *)(temp_2) + (4))) = (float) (*(s16 *)((u8 *)(arg2) + (2)));
            (*(float *)((u8 *)(temp_2) + (8))) = (float) (*(s16 *)((u8 *)(arg2) + (4)));
        }
    }
}

void func_0026B730(ScriptWork *base, EvSpawn26B *ev, ScriptCtx *ctx)
{
    Wku16_26B *w = SLOT_WORK(Wku16_26B, base, ctx, 0);
    T6_LtGrp *grp;
    T6_LtPt *pts;
    T6_LtPt pt;
    int i;

    if (D_006A3BC4 != 0) {
        return;
    }
    if (ev->grp < 0) {
        return;
    }
    if (w->h2 == 0) {
        grp = &D_006A3924->grp[ev->grp];
        pts = *(T6_LtPt **)((char *)base + 0x90);
        if (pts == 0) {
            pts = D_006A3924->res[grp->res].pts;
        }
        i = ev->count;
        switch (ev->mode) {
        case 0:
            while (i-- != 0) {
                if (w->h0 >= grp->n) {
                    w->h0 = 0;
                }
                pt = pts[grp->idx[w->h0++]];
                func_0026B678(base, (V6EvRefC *)ev, &pt);
            }
            break;
        case 1:
            while (i-- != 0) {
                register float r __asm__("$f1") = rand_01();
                pt = pts[grp->idx[(int)(r * (float)grp->n)]];
                func_0026B678(base, (V6EvRefC *)ev, &pt);
            }
            break;
        }
        w->h2 = ev->wait;
    }
    w->h2--;
}

void func_0026B948(char *base, ScriptCtx *ctx) {
    Wkh0h2 *w = SLOT_WORK(Wkh0h2, base, ctx, 0);

    w->h2 = w->h0 = 0;
}

void func_0026B968(ScriptWork *base, V6EvRefC *ev, u16 h)
{
    T6_MemEnt *e;
    T6_Mem *m;

    if (ev->idx != 0xFFFFFFFF) {
        e = &ppvMng->p3C[ev->idx];
        if (e == 0) {
            m = 0;
        } else {
            m = func_00267320(ppvMng, e);
            if (m == 0) {
                return;
            }
            m->user = base;
        }
        *(u16 *)((char *)m + (ev->ofs + 0xA0)) = h; /* DEBT(CAST): work field of the other memory */
    }
}

void func_0026B9F8(ScriptWork *base, EvSpawn26B *ev, ScriptCtx *ctx)
{
    Wku16_26B *w = SLOT_WORK(Wku16_26B, base, ctx, 0);
    T6_LtGrp *grp;
    int i;

    if (D_006A3BC4 != 0) {
        return;
    }
    if (ev->grp < 0) {
        return;
    }
    if (w->h2 == 0) {
        grp = &D_006A3924->grp[ev->grp];
        i = ev->count;
        switch (ev->mode) {
        case 0:
            while (i-- != 0) {
                if (w->h0 >= grp->n) {
                    w->h0 = 0;
                }
                func_0026B968(base, (V6EvRefC *)ev, w->h0++);
            }
            break;
        case 1:
            while (i-- != 0) {
                u16 r = (int)(rand_01() * (float)grp->n);
                func_0026B968(base, (V6EvRefC *)ev, r);
            }
            break;
        }
        w->h2 = ev->wait;
    }
    w->h2--;
}

/* Morph between two s16 point lists: out[i] = a[i] + (b[i] - a[i]) * t, one inline VU0 block per point. */
void func_0026BB78(char *base, u8 *k, ScriptCtx *ctx)
{
    float *w = (float *)(base + (ctx->info->slot[0] + 0xA0));
    T6_LtRes *res;
    u32 ia;
    u32 ib;
    T6_LtRes *ra;
    T6_LtRes *rb;
    s16 *a;
    s16 *b;
    s16 *dst;
    s16 *out;
    int n;
    float t;

    if (D_006A3BC4 == 0) {
        w[1] += w[2];
        w[0] += w[1];
        if (*(s32 *)k == *(s32 *)(base + 0xC)) {
            w[0] += *(float *)(k + 0xC);
            w[1] += *(float *)(k + 0x10);
            w[2] += *(float *)(k + 0x14);
        }
    }
    ia = *(u32 *)(k + 4);
    if (ia == 0xFFFF && *(u32 *)(k + 8) == ia) {
        return;
    }
    ib = *(u32 *)(k + 8);
    res = D_006A3924->res;
    /* DEBT(CAST): index first, base second (the operand order of the original address sums) */
    ra = (T6_LtRes *)((ia << 5) + (u32)res);
    rb = (T6_LtRes *)((ib << 5) + (u32)res);
    t = w[0];
    b = (s16 *)rb->pts;
    a = (s16 *)ra->pts;
    n = *(s32 *)ra;
    dst = *(s16 **)&w[3];
    if (dst == 0) {
        s16 *p = pppMemAlloc(D_006A3924, (u8 *)D_006A3924 + 0x10, n << 3);
        *(s16 **)&w[3] = p;
        if (p == 0) {
            return;
        }
        dst = p;
    }
    out = dst;
    VU0_QMTC2_NI(6, t);
    /* the per-point block ends in the original with the count step and three padding nops before the loop branch */
    n--;
    if (n != -1) {
        do {
            VU0_MORPH_S16_POINT(out, a, b);
            n--;
            MIPS_NOP();
            MIPS_NOP_B();
            VU0_OP_NR("nop");
        } while (n != -1);
    }
    *(s16 **)(base + 0x90) = dst;
}


void func_0026BD48(char *base, ScriptCtx *ctx)
{
    Wkf0f4f8 *w = SLOT_WORK(Wkf0f4f8, base, ctx, 0);

    w->f0 = w->f4 = w->f8 = 0.0f;
}

void func_0026BD70(char *base, ScriptCtx *ctx)
{
    Wkf0f4f8wC *w = SLOT_WORK(Wkf0f4f8wC, base, ctx, 0);

    w->f0 = w->f4 = w->f8 = 0.0f;
    w->wC = 0;
}

void func_0026BD98(char *base, ScriptCtx *ctx) {
    R6HeapRef1 *w = SLOT_WORK(R6HeapRef1, base, ctx, 0);

    if (w->pC != 0) {
        func_00267028(D_006A3924, D_006A3924->sub, w->pC);
        w->pC = 0;
    }
}
