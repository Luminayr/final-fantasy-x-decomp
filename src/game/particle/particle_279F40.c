/* tu_302 0x279f40-0x27bc40: medium; unk_279F40 (config/tu_map.tsv) */
/* Module guess: event-script VM / field-event runtime (no __FILE__ string found for this range). */
#include "common.h"
#include "vu0.h"
#include "ffx/r6.h"
#include "ffx/w9.h"
#include "ffx/q6.h"
#include "ffx/t6.h"
#include "ffx/u4.h"
#include "ffx/v6.h"

typedef struct {
    u8 b0;
    u8 b1;
    u8 b2;
    u8 b3;
} Fl279F40;

void func_00279F40(void *base_v, void *arg1, void *ctx_v)
{
    u8 *base = (u8 *)base_v;
    ScriptCtx *ctx = (ScriptCtx *)ctx_v;
    float s[4];
    u8 *mat = base + 0x10;
    s32 *ofs = (s32 *)ctx->info;
    s32 o2 = ofs[2];
    register s32 o5 __asm__("$2") = ofs[5];
    register s32 o0 __asm__("$6") = ofs[0];
    s32 o1;
    register Fl279F40 *fl __asm__("$18");
    float *sc;
    float *pos;
    void *rot;
    u8 *row1;
    u8 *row2;

    __asm__("" : "+r"(o2), "+r"(o5), "+r"(o0) : "r"(ofs));
    o2 += 0xA0;
    __asm__("" : "+r"(o2), "+r"(ofs) : "r"(o5), "r"(o0));
    o1 = ofs[1];
    __asm__("" : "+r"(o1), "+r"(o5), "+r"(o0));
    o5 += 0xA0;
    o0 += 0xA0;
    fl = (Fl279F40 *)(base + o5);
    __asm__("" : "+r"(fl), "+r"(o1), "+r"(o2), "+r"(o0));
    o1 += 0xA0;
    sc = (float *)(base + o2);
    pos = (float *)(base + o0);
    rot = base + o1;
    pppGetRotMatrixXYZ(mat, rot);
    {
        register u32 f1 __asm__("$2") = fl->b1;
        float t0 = sc[0];
        u32 f2;
        float t1;
        u32 f3;
        float t2;
        if (f1 != 0) t0 = -t0;
        f2 = fl->b2;
        s[0] = t0;
        t1 = sc[1];
        if (f2 != 0) t1 = -t1;
        f3 = fl->b3;
        s[1] = t1;
        t2 = sc[2];
        if (f3 != 0) t2 = -t2;
        s[2] = t2;
    }

    VU0_QMTC2_NI(9, s[0]);
    VU0_LQC2(10, 0, mat);
    VU0_OP("vmulx.xyz $vf10, $vf10, $vf9x");
    VU0_SQC2(10, 0, mat);

    row1 = base + 0x20;
    VU0_QMTC2_NI(9, s[1]);
    VU0_LQC2(10, 0, row1);
    VU0_OP("vmulx.xyz $vf10, $vf10, $vf9x");
    VU0_SQC2(10, 0, row1);

    row2 = base + 0x30;
    VU0_QMTC2_NI(9, s[2]);
    VU0_LQC2(10, 0, row2);
    VU0_OP("vmulx.xyz $vf10, $vf10, $vf9x");
    VU0_SQC2(10, 0, row2);

    {
        register float p0 __asm__("$f1") = pos[0];
        *(float *)(base + 0x40) = p0;
    }
    *(float *)(base + 0x44) = pos[1];
    *(float *)(base + 0x48) = pos[2];
    func_002DCE38(base + 0x50, D_006A3AB0, mat);
}

void func_0027A078(T6_RKey *k, Wkb0b1b2b3 *w)
{
    w->b0 = 1;
    if (k->bD != 0 && func_002B3DB0(1.0f) > 0.0f) {
        w->b1 = 1;
    }
    if (k->bE != 0 && func_002B3DB0(1.0f) > 0.0f) {
        w->b2 = 1;
    }
    if (k->bF != 0 && func_002B3DB0(1.0f) > 0.0f) {
        w->b3 = 1;
    }
}

void func_0027A150(char *base, ScriptCtx *ctx) {
    Wkb0b1b2b3 *w = SLOT_WORK(Wkb0b1b2b3, base, ctx, 5);

    w->b0 = 0;
    w->b3 = 0;
    w->b2 = 0;
    w->b1 = 0;
}

extern void func_00279F40(void *, void *, void *);
struct OpMdDrawReq;
extern int op1_md_draw(int a, struct OpMdDrawReq *req);
extern u8 *D_006A3BCC;
extern s32 D_00303550;
extern Vec4 D_006A3B30[4];
extern Vec4 D_006A3B70[4];

typedef struct {
    /* 0x00 */ u32 flags;
    /* 0x04 */ s32 x04;
    /* 0x08 */ u16 x08;
    /* 0x0A */ u8 x0A;
    /* 0x0B */ u8 pad0B;
    /* 0x0C */ u32 x0C;
    /* 0x10 */ u64 x10;
    /* 0x18 */ u8 col[4];
    /* 0x1C */ u32 x1C;
    /* 0x20 */ void *x20;
    /* 0x24 */ void *x24;
    /* 0x28 */ void *x28;
    /* 0x2C */ void *x2C;
    /* 0x30 */ void *x30;
    /* 0x34 */ u8 *x34;
    /* 0x38 */ u32 x38;
    /* 0x3C */ u32 x3C;
    /* 0x40 */ u32 x40;
    /* 0x44 */ void *x44;
    /* 0x48 */ u32 pad48[10];
} Draw27A178;

#define MUL_COL_27A178(dst_p, src_p, mng_p) { \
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

void func_0027A178(char *base, T6_RKey *k, ScriptCtx *ctx)
{
    Draw27A178 draw;
    float mat[16] __attribute__((aligned(16)));
    u8 *w;
    u8 *mdl;

    w = (u8 *)(base + (ctx->info->slot[5] + 0xA0));
    if (*(u32 *)((u8 *)k + 4) == 0xFFFF) {
        return;
    }
    if (*w == 0) {
        func_0027A078(k, (Wkb0b1b2b3 *)w);
    }
    MUL_COL_27A178(draw.col, base + (ctx->info->slot[3] + 0xA0), (u8 *)ppvMng + 0x70);
    if (draw.col[3] == 0) {
        return;
    }
    mdl = *(u8 **)(*(u8 **)((u8 *)D_006A3924 + 0x20) + (*(u32 *)((u8 *)k + 4) << 5) + 0x1C);
    func_00279F40(base, k, ctx);
    draw.flags = 0;
    if (*(u8 *)((u8 *)k + 8) & 2) {
        draw.flags = 4;
        if (!(*(u32 *)mdl & 1)) {
            draw.flags |= 8;
        }
    } else {
        if (*(u8 *)((u8 *)k + 8) & 1) {
            draw.flags = 0x80;
        }
        if (!(*(u32 *)mdl & 1)) {
            draw.flags |= 8;
        }
    }
    if (!(*(u32 *)mdl & 2)) {
        draw.flags |= 0x10;
    }
    if (*(u8 *)((u8 *)k + 9) != 0) {
        draw.flags |= 0x200;
    }
    if (*(u8 *)((u8 *)k + 0xB) != 0) {
        draw.flags |= 0x100;
    }
    if (*(u8 *)((u8 *)k + 0xA) != 0) {
        draw.flags |= 0x2000;
        draw.x30 = mat;
        func_002DCE38(mat, D_006A39B0, base + 0x10);
    }
    if (*(u8 *)((u8 *)k + 0xC) != 0) {
        draw.x44 = base + (ctx->info->slot[4] + 0xA0);
    } else {
        draw.x44 = 0;
    }
    draw.x08 = *(u16 *)(mdl + 0x16);
    draw.x0A = 0;
    draw.x1C = *(u32 *)((u8 *)ppvMng + 0x78);
    draw.x38 = *(u32 *)(base + 0x90);
    draw.x3C = *(u32 *)(base + 0x94);
    draw.x04 = D_00303550;
    draw.x20 = base + 0x50;
    draw.x24 = D_006A3B70;
    draw.x28 = D_006A3B30;
    draw.x2C = base + 0x10;
    draw.x34 = D_006A3BCC;
    draw.x0C = 0;
    draw.x10 = 0;
    draw.x40 = 0;
    D_006A3BCC = (void *)op1_md_draw((int)mdl, (struct OpMdDrawReq *)&draw);
}

void func_0027A3F0(T6TransformFrame *frame, int unused1, T6TransformInput *input)
{
    T6_ColMgr *manager;
    float scaleX;
    float scaleY;
    float *matrix;
    u8 *flags;
    float *world;
    float *scale;
    float *position;
    int *offsets;

    matrix = frame->matrix[0];
    offsets = input->offsets;
    /* DEBT(CAST): offsets select byte flags and float vectors in the payload. */
    /* DEBT(ORDER): independent payload views preserve original load scheduling. */
    flags = (u8 *)(frame->payload + offsets[0]);
    position = (float *)(frame->payload + offsets[1]);
    scale = (float *)(frame->payload + offsets[2]);
    manager = ppvMng;
    func_002DD128(matrix);
    scaleX = scale[0];
    if (flags[1] & 2)
    {
        scaleX = -scaleX;
    }
    frame->matrix[0][0] = scaleX;
    scaleY = scale[1];
    if (flags[1] & 1)
    {
        scaleY = -scaleY;
    }
    frame->matrix[1][1] = scaleY;
    world = frame->world[0];
    frame->matrix[2][2] = (float) scale[2];
    frame->matrix[3][0] = (float) position[0];
    frame->matrix[3][1] = (float) position[1];
    frame->matrix[3][2] = (float) position[2];
    func_002DD068(world, matrix, manager->pose.scale[0]);
    func_002DD068(frame->world[1], frame->matrix[1], manager->pose.scale[1]);
    func_002DD068(frame->world[2], frame->matrix[2], manager->pose.scale[2]);
    func_002DCE08(frame->world[3], D_006A39B0, frame->matrix[3]);
    func_002DCE38(world, D_006A3A70, world);
}

void func_0027A520(T6_RKey *k, Wkb0b1h2h4 *w)
{
    w->b0 = 1;
    w->b1 = 0;
    if ((k->bF & 1) && func_002B3DB0(1.0f) > 0.0f) {
        w->b1 |= 1;
    }
    if ((k->bF & 2) && func_002B3DB0(1.0f) > 0.0f) {
        w->b1 |= 2;
    }
}

void func_0027A5D8(char *base, ScriptCtx *ctx) {
    Wkb0b1h2h4 *w = SLOT_WORK(Wkb0b1h2h4, base, ctx, 0);

    w->b0 = 0;
    w->b1 = 0;
    w->h4 = 0;
    w->h2 = 0;
}

extern u8 *D_006A3BCC;
extern s32 D_006A3BC4;

typedef struct {
    /* 0x00 */ u16 unk00;
    /* 0x02 */ u16 flags;
    /* 0x04 */ u8 col[4];
    /* 0x08 */ u64 unk08;
    /* 0x10 */ void *mtx;
    /* 0x14 */ u8 *pkt;
    /* 0x18 */ u8 unk18;
    /* 0x1C */ void *unk1C;
    /* 0x20 */ u32 pad20[2];
} Pkt27A600;

typedef struct {
    /* 0x00 */ s16 ofs;
    /* 0x02 */ s16 dur;
    /* 0x04 */ s8 flag;
    /* 0x05 */ u8 pad[3];
} Frame27A600;

typedef struct {
    /* 0x00 */ u8 b0;
    /* 0x01 */ u8 b1;
    /* 0x02 */ u16 h2;
    /* 0x04 */ u16 h4;
} Work27A600;

#define MUL_COL_27A600(dst_p, src_p, mng_p) { \
        register void *_m __asm__("$2") = (mng_p); \
        void *_d = (dst_p); \
        __asm__ volatile("ld $8, 0(%0)" : : "r"(src_p), "r"(_m), "r"(_d) : "$8", "memory"); \
        __asm__ volatile("ld $9, 0(%0)" : : "r"(_m), "r"(src_p) : "$9", "memory"); \
        __asm__ volatile("pextlh $8, $0, $8" : : : "$8"); \
        __asm__ volatile("pextlh $9, $0, $9" : : : "$9"); \
        __asm__ volatile("pmulth $8, $8, $9" : : : "$8"); \
        __asm__ volatile("psrlw $8, $8, 19" : : : "$8"); \
        __asm__ volatile("ppach $8, $0, $8" : : : "$8"); \
        __asm__ volatile("ppacb $8, $0, $8" : : : "$8"); \
        __asm__ volatile("sw $8, 0(%0)" : : "r"(_d), "r"(src_p), "r"(_m) : "memory"); \
    }

void func_0027A600(char *base, T6_RKey *k, ScriptCtx *ctx)
{
    Pkt27A600 pkt;
    u8 *col_src;
    Work27A600 *w;
    u8 **entry;
    u8 *data;
    Frame27A600 *frame;
    s32 ofs;

    w = SLOT_WORK(Work27A600, base, ctx, 0);
    col_src = SLOT_WORK(u8, base, ctx, 3);
    if (*(u32 *)((u8 *)k + 4) == 0xFFFF) {
        return;
    }
    if (w->b0 == 0) {
        func_0027A520(k, (Wkb0b1h2h4 *)w);
    }
    func_0027A3F0((T6TransformFrame *)base, (int)k, (T6TransformInput *)ctx);
    entry = *(u8 ***)((u8 *)D_006A3924 + 0x24) + *(u32 *)((u8 *)k + 4);
    pkt.flags = 0x80;
    if (*(u8 *)((u8 *)k + 0xC) != 0) {
        pkt.flags = 0x880;
    }
    if (*(u8 *)((u8 *)k + 0xD) != 0) {
        pkt.flags |= 0x400;
    }
    if (*(u8 *)((u8 *)k + 0xE) != 0) {
        pkt.unk1C = base + (ctx->info->slot[4] + 0xA0);
    } else {
        pkt.unk1C = 0;
    }
    pkt.mtx = base + 0x50;
    pkt.unk08 = 0;
    pkt.unk18 = 0;
    MUL_COL_27A600(pkt.col, col_src, (u8 *)ppvMng + 0x70);
    data = *entry;
    frame = (Frame27A600 *)(data + ((w->h4 << 3) + 0x10));
    ofs = frame->ofs;
    pkt.pkt = D_006A3BCC;
    D_006A3BCC = (u8 *)func_002CD590(data + ofs, &pkt);
    if (D_006A3BC4 == 0) {
        __asm__("" : : "r"(k));
        w->h2 += *(u16 *)((u8 *)k + 8);
        if (w->h2 >= frame->dur) {
            u16 old_h4 = w->h4;
            w->h2 -= (u16)frame->dur;
            w->h4 = old_h4 + 1;
            if (w->h4 >= *(s16 *)(data + 6)) {
                if (frame->flag & 0x80) {
                    w->h2 = 0;
                    __asm__("" : : : "memory");
                    w->h4 = 0;
                } else {
                    w->h4 = old_h4;
                    w->h2 = 0;
                }
            }
        }
    }
}

int func_0027A7F0(T6_PObj *o, PtEmitter *k, ScriptCtx *ctx)
{
    T6_PSysW *s = SLOT_WORK(T6_PSysW, o, ctx, 0);

    s->parts = pppMemAlloc(D_006A3924, D_006A3924->sub, k->count * sizeof(*s->parts));
    if (s->parts == 0) {
        return 0;
    }
    func_002EF0D0(s->parts, 0, k->count * sizeof(*s->parts));
    s->aux = pppMemAlloc(D_006A3924, D_006A3924->sub, 0xC);
    if (s->aux == 0) {
        return 0;
    }
    s->rec = pppMemAlloc(D_006A3924, D_006A3924->sub, s->nrec * sizeof(*s->rec));
    if (s->rec == 0) {
        return 0;
    }
    func_002EF0D0(s->rec, 0, s->nrec * sizeof(*s->rec));
    return 1;
}

void func_0027A8D0(T6_PObj *o, ScriptCtx *ctx)
{
    T6_PLife *life = *o->life;
    T6_PSysW *s = SLOT_WORK(T6_PSysW, o, ctx, 0);

    func_002DD128(s);
    s->delay = 0;
    s->parts = 0;
    s->next = 0;
    s->aux = 0;
    s->nrec = (life->len - life->start) / 4096 + 1;
    s->rec = 0;
    s->done = 0;
}

void func_0027A958(T6_PObj *o, ScriptCtx *ctx)
{
    T6_PSysW *s = SLOT_WORK(T6_PSysW, o, ctx, 0);

    if (s->parts != 0) {
        func_00267028(D_006A3924, D_006A3924->sub, s->parts);
        s->parts = 0;
    }
    func_00267028(D_006A3924, D_006A3924->sub, s->aux);
    if (s->rec != 0) {
        func_00267028(D_006A3924, D_006A3924->sub, s->rec);
        s->rec = 0;
    }
}

void func_0027A9D0(T6_PObj *o, PtEmitter *k, ScriptCtx *ctx)
{
    T6_PLife *life = *o->life;
    T6_PSysW *s = SLOT_WORK(T6_PSysW, o, ctx, 0);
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
    if (s->parts == 0 && !func_0027A7F0(o, k, ctx)) {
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
    if (D_006A3BC4 == 0 && ppvMng->b1D == 0) {
        func_0027AD60(o, k, ctx);
    }
    func_0027AE48(o, k, ctx, s);
    if (D_006A3BC4 == 0) {
        func_0027BA78(k, s);
    }
}

#include "vu0.h"
extern void op_rot_m_z(void *, void *, float);
extern float func_002B3DB0(float);

void func_0027ABB0(Particle *p, PtEmitter *k, T6_PSysW *s)
{
    p->time = 0;
    p->frame = 0;
    p->age = 0;
    p->flags |= 1;
    VU0_SQC2(0, 0, &p->position);
    p->vel.x = k->velocity.x;
    p->vel.y = k->velocity.y;
    p->vel.z = k->velocity.z;
    p->vel.w = 0.0f;
    func_00270E40(&p->vel.x, k->velocityRange, 0);
    p->scale.x = k->scale.x;
    p->scale.y = k->scale.y;
    p->scale.z = k->scale.z;
    p->scale.w = 0.0f;
    func_00270EE8(&p->scale.x, k->scaleRange, 0);
    p->scaleStep.x = k->scaleStep.x;
    p->scaleStep.y = k->scaleStep.y;
    p->scaleStep.z = k->scaleStep.z;
    p->scaleStep.w = 0.0f;
    VU0_SQC2(0, 0, &p->rotation);
    func_00270E40(&p->rotation.x, k->rotationRange, 0);
    func_002DD128(p->transform);
    op_rot_m_z(p->transform, p->transform, p->rotation.z * 4096.0f / 360.0f);
    if ((k->draw.local.flipMask & 2) && func_002B3DB0(1.0f) > 0.0f) {
        p->scale.x = -p->scale.x;
        p->scaleStep.x = -p->scaleStep.x;
    }
    if ((k->draw.local.flipMask & 1) && func_002B3DB0(1.0f) > 0.0f) {
        p->scale.y = -p->scale.y;
        p->scaleStep.y = -p->scaleStep.y;
    }
}

void func_0027AD60(struct T6_PObj *o, struct PtEmitter *k, ScriptCtx *ctx)
{
    T6_PSysW *s = SLOT_WORK(T6_PSysW, o, ctx, 0);
    register int i __asm__("$19"); /* DEBT(REG): keep the burst counter in s3 across calls */

    if (s->delay == 0) {
        i = 0;
        if (k->draw.burst != 0) {
            do {
                Particle *p = &s->parts[s->next];
                u32 idx;
                func_0027ABB0(p, k, s);
                VU0_SQC2(0, 0, &p->position.x);
                func_00270E40(&p->position.x, k->spread, k->spreadMode);
                idx = s->next + 1;
                s->next = idx;
                if (idx >= (u32)k->count) {
                    s->next = 0;
                }
                {
                    register int lim __asm__("$2") = k->draw.burst; /* DEBT(REG): compare the reloaded burst limit in v0 */
                    if (++i >= lim) {
                        break;
                    }
                }
            } while (1);
        }
        s->delay = k->draw.interval - 1;
    } else {
        s->delay--;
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
} Pkt27AE48;

void func_0027AE48(T6_PObj *o, PtEmitter *k, ScriptCtx *ctx, T6_PSysW *s)
{
    Pkt27AE48 pkt;
    float m30[4][4] __attribute__((aligned(16)));
    float m70[4][4] __attribute__((aligned(16)));
    float mB0[4][4] __attribute__((aligned(16)));
    float mF0[4][4] __attribute__((aligned(16)));
    float m130[4][4] __attribute__((aligned(16)));
    float m170[4][4] __attribute__((aligned(16)));
    float m1B0[4][4] __attribute__((aligned(16)));
    float m1F0[4][4] __attribute__((aligned(16)));
    PtAnim **entry;
    u8 *shape;
    PtAnim *data;
    Particle *part;
    float *w;
    s32 n;
    s32 i;
    float zero;

    if (k->id == 0xFFFF) {
        return;
    }
    entry = D_006A3924->tbl + k->id;
    pkt.flags = 0;
    if (k->draw.flag800 != 0) {
        pkt.flags = 0x800;
    }
    if (k->draw.flag400 != 0) {
        pkt.flags |= 0x400;
    }
    if (k->draw.secondMatrix != 0) {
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
    if (k->draw.local.scale.x != zero || k->draw.local.scale.y != zero || k->draw.local.scale.z != zero) {
        m170[0][0] = k->draw.local.scale.x;
        m170[1][1] = k->draw.local.scale.y;
        m170[2][2] = k->draw.local.scale.z;
    } else {
        m170[2][2] = 1.0f;
        m170[1][1] = 1.0f;
        m170[0][0] = 1.0f;
    }
    m170[3][0] = k->draw.local.translation.x;
    m170[3][1] = k->draw.local.translation.y;
    m170[3][2] = k->draw.local.translation.z;
    func_002DD128(m130);
    VU0_MUL_MATRIX(m1B0, D_006A3A70, D_006A3970);
    VU0_MUL_MATRIX(m1F0, m1B0, D_006A3930);
    part = s->parts;
    w = SLOT_WORK(float, o, ctx, 2);
    n = k->count;
    for (i = 0; i < n; i++, part++) {
        if (part->flags & 1) {
            shape = (u8 *)data + (part->frame + data->keys)->ofs;
            MMI_MUL_COLOR(pkt.col, &s->rec[part->age], ppvMng->scale);
            func_002DD128(mB0);
            mB0[0][0] = part->scale.x;
            mB0[1][1] = part->scale.y;
            mB0[2][2] = part->scale.z;
            VU0_MUL_MATRIX(mB0, part->transform, mB0);
            m130[3][0] = part->position.x + w[0];
            m130[3][1] = part->position.y + w[1];
            m130[3][2] = part->position.z + w[2];
            VU0_MUL_MATRIX(m30, mF0, mB0);
            VU0_MUL_MATRIX(m30, m130, m30);
            VU0_MUL_MATRIX(m30, m1F0, m30);
            if (k->draw.secondMatrix != 0) {
                VU0_MUL_MATRIX(m70, mF0, mB0);
                switch (k->draw.local.mode) {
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


void func_0027BA78(PtEmitter *e, PtOwner *o)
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
            p->vel.x += e->acceleration.x;
            p->vel.y += e->acceleration.y;
            p->vel.z += e->acceleration.z;
            func_002DD020(&p->position, &p->position, &p->vel);
            p->scaleStep.x += e->scaleAccel.x;
            p->scaleStep.y += e->scaleAccel.y;
            p->scaleStep.z += e->scaleAccel.z;
            p->scale.x += p->scaleStep.x;
            p->scale.y += p->scaleStep.y;
            p->scale.z += p->scaleStep.z;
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
