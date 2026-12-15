/* tu_293 0x26cce0-0x26dad8: low; unk_26CCE0 (config/tu_map.tsv) */
#include "common.h"
#include "ffx/model_draw.h"
#include "vu0.h"
#include "ffx/r6.h"
#include "ffx/w9.h"
#include "ffx/w8.h"
#include "ffx/q6.h"
#include "ffx/t6.h"
#include "ffx/u4.h"

void func_0026CCE0(void) {
}

void func_0026CCE8(char *base, int a, T6_PrEnt *ctx)
{
    WkMtx10 *w = (WkMtx10 *)base;
    float *trans = SLOT_WORK(float, base, ctx, 0);
    float *scale = SLOT_WORK(float, base, ctx, 1);

    func_002DD128(w->m);
    w->m[0][0] = scale[0];
    w->m[1][1] = scale[1];
    w->m[2][2] = scale[2];
    w->m[3][0] = trans[0];
    w->m[3][1] = trans[1];
    w->m[3][2] = trans[2];
}

void func_0026CD70(char *a0, int *a1) {
    char *v;
    char *m;

    if ((u32)a1[1] != 0xFFFFFFFF) {
        v = a0 + 0x40;
        m = *(char **)(a0 + 4) + 0x10;
        VU0_LQC2(27, 0, v);
        VU0_LQC2(28, 0, m);
        VU0_LQC2(29, 0x10, m);
        VU0_LQC2(30, 0x20, m);
        VU0_LQC2(31, 0x30, m);
        VU0_OP("vmulax.xyzw ACC, $vf28, $vf27x");
        VU0_OP("vmadday.xyzw ACC, $vf29, $vf27y");
        VU0_OP("vmaddaz.xyzw ACC, $vf30, $vf27z");
        VU0_OP("vmaddw.xyzw $vf26, $vf31, $vf0w");
        VU0_SQC2(26, 0, v);
    }
}

void func_0026CDC0(R6Mtx40 *o, void *unused, T6_PrEnt *ctx) {
    Wkf0f4f8 *w = SLOT_WORK(Wkf0f4f8, o, ctx, 0);

    func_002DD128(o->m);
    o->f40 = w->f0;
    o->f44 = w->f4;
    o->f48 = w->f8;
}

void func_0026CE18(WkMtx10 *o, float *k)
{
    float m[4][4];

    func_002DD128(m);
    m[0][0] = D_006A3BB0.x + D_006A3BB0.x * k[1];
    if (k[2] < m[0][0]) {
        m[0][0] = k[2];
    }
    m[2][2] = m[0][0];
    m[1][1] = D_006A3BB0.y + D_006A3BB0.y * k[1];
    if (k[2] < m[1][1]) {
        m[1][1] = k[2];
    }
    func_002DCE38(o->m, m, o->m);
}

void func_0026CEB8(WkMtx10 *o, float *k)
{
    float m[4][4];

    func_002DD128(m);
    m[0][0] = D_006A3BB0.x + D_006A3BB0.x * k[1];
    if (k[2] < m[0][0]) {
        m[0][0] = k[2];
    }
    m[2][2] = m[0][0];
    func_002DCE38(o->m, m, o->m);
}

extern float D_006A3BB4;

void func_0026CF30(WkMtx10 *o, float *k)
{
    float m[4][4];

    func_002DD128(m);
    m[1][1] = D_006A3BB4 + D_006A3BB4 * k[1];
    if (k[2] < m[1][1]) {
        m[1][1] = k[2];
    }
    func_002DCE38(o->m, m, o->m);
}

void func_0026CFA0(WkMtx10 *o, float *k)
{
    float m[4][4];

    func_002DD128(m);
    m[1][1] = D_006A3BB4 + D_006A3BB4 * k[1];
    if (k[2] < m[1][1]) {
        m[1][1] = k[2];
    }
    m[0][0] = m[1][1] = m[2][2];
    func_002DCE38(o->m, m, o->m);
}

void func_0026D020(WkMtx10 *o, float *k)
{
    float m[4][4];

    func_002DD128(m);
    m[0][0] = D_006A3BB0.x + D_006A3BB0.x * k[1];
    if (k[2] < m[0][0]) {
        m[0][0] = k[2];
    }
    m[1][1] = m[2][2] = m[0][0];
    func_002DCE38(o->m, m, o->m);
}

void func_0026D0A0(u8 *p) {
    func_002DCE38(p + 0x50, &D_006A3AB0, p + 0x10);
}

void func_0026D0B8(U4Xform *o)
{
    T6_ColMgr *mgr = ppvMng;

    func_002DD068(o->m[0], o->axis[0], mgr->pose.scale[0]);
    func_002DD068(o->m[1], o->axis[1], mgr->pose.scale[1]);
    func_002DD068(o->m[2], o->axis[2], mgr->pose.scale[2]);
    func_002DCE08(o->m[3], D_006A39B0, o->axis[3]);
    func_002DCE38(o->m, D_006A3A70, o->m);
}

extern void func_002DD050(void *dst, void *a, void *b);

void func_0026D148(U4Xform *o)
{
    T6_ColMgr *mgr = ppvMng;

    func_002DD068(o->m[0], o->axis[0], mgr->pose.scale[0]);
    func_002DD068(o->m[1], o->axis[1], mgr->pose.scale[1]);
    func_002DD068(o->m[2], o->axis[2], mgr->pose.scale[2]);
    func_002DD050(o->m[3], o->axis[3], mgr->pose.scale);
    o->m[3][0] += D_006A39B0[3].x;
    o->m[3][1] += D_006A39B0[3].y;
    o->m[3][2] += D_006A39B0[3].z;
    func_002DCE38(o->m, D_006A3A70, o->m);
}

extern char D_006A3A00[];
extern void func_002DCE80(void *d, void *a, void *b);

void func_0026D210(void) {
    float b[4];
    float a[4];
    float c[4];
    Vec4 *base = D_006A39B0;
    u_long128 *o;
    u_long128 *q;

    a[3] = 0;
    a[0] = base[1].x;
    a[1] = base[1].y;
    a[2] = base[1].z;
    func_002DCEC8(a, a);
    o = (u_long128 *)D_006A3A00;
    *o = *(u_long128 *)a;
    b[0] = a[1];
    b[1] = -a[0];
    b[2] = 0;
    b[3] = 0;
    func_002DCEC8(b, b);
    q = o - 1;
    q[0] = *(u_long128 *)b;
    func_002DCE80(c, b, a);
    func_002DCEC8(c, c);
    q[3] = *(u_long128 *)&D_006A39B0[3];
    q[2] = *(u_long128 *)c;
    func_002DCE38(D_006A3AF0, D_006A3A70, q);
}

typedef union {
    ScriptWork script;
    u_long128 rows[sizeof(ScriptWork) / sizeof(u_long128)];
} ScriptWorkRows;

void func_0026D310(ScriptWorkRows *storage)
{
    ScriptWork *work = &storage->script;
    T6_ColMgr *manager = ppvMng;
    float (*output)[4] = work->m50;

    func_002DD068(output, &work->m10[0], manager->pose.scale[0]);
    func_002DD068(work->m50[1], &work->m10[1], manager->pose.scale[1]);
    func_002DD068(work->m50[2], &work->m10[2], manager->pose.scale[2]);
    storage->rows[offsetof(ScriptWork, m50[3]) / sizeof(u_long128)] =
        storage->rows[offsetof(ScriptWork, position) / sizeof(u_long128)];
    func_002DCE38(output, D_006A3AF0, output);
    func_002DCE08(work->m50[3], D_006A3AB0, &work->position);
}

extern Vec4 D_006A3B30[4];
extern Vec4 D_006A3B70[4];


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

void func_0026D3A8(ScriptWork *base, u8 *param, T6_PrEnt *ctx)
{
    OpMdDrawReq draw;
    u8 *mdl;

    if (*(u32 *)(param + 4) == 0xFFFF) {
        return;
    }
    PPP_MUL_COL(draw.color.channel, SLOT_WORK(u8, base, ctx, 0), (u8 *)ppvMng + 0x70);
    if (draw.color.channel[3] == 0) {
        return;
    }
    mdl = *(u8 **)(*(u8 **)((u8 *)D_006A3924 + 0x20) + (*(u32 *)(param + 4) << 5) + 0x1C);
    if (*(u32 *)mdl & 1) {
        draw.flags = 0x80;
    } else {
        draw.flags = 0xC;
    }
    if (!(*(u32 *)mdl & 2)) {
        draw.flags |= 0x10;
    }
    draw.drawId = *(u16 *)(mdl + 0x16);
    draw.x0A = 0;
    draw.x1C = *(u32 *)((u8 *)ppvMng + 0x78);
    draw.geometry.tables.points = base->pts;
    draw.geometry.tables.normals = base->normals;
    draw.workBuffer = D_00303550;
    draw.matrix = base->m50;
    draw.lightColors = D_006A3B70;
    draw.lightPositions = D_006A3B30;
    draw.localMatrix = base->m10;
    draw.packet = D_006A3BCC;
    draw.x0C.word = 0;
    draw.uv.packed = 0;
    draw.x40 = 0;
    draw.x44 = 0;
    D_006A3BCC = op1_md_draw((OmdH *)mdl, &draw);
}

void func_0026D500(ScriptWork *base, u8 *param, T6_PrEnt *ctx)
{
    OpMdDrawReq draw;
    u8 *mdl;

    if (*(u32 *)(param + 4) == 0xFFFF) {
        return;
    }
    PPP_MUL_COL(draw.color.channel, SLOT_WORK(u8, base, ctx, 0), (u8 *)ppvMng + 0x70);
    if (draw.color.channel[3] == 0) {
        return;
    }
    mdl = *(u8 **)(*(u8 **)((u8 *)D_006A3924 + 0x20) + (*(u32 *)(param + 4) << 5) + 0x1C);
    draw.flags = 0x80;
    if (!(*(u32 *)mdl & 2)) {
        draw.flags |= 0x10;
    }
    draw.x0A = 0;
    draw.drawId = *(u16 *)(param + 8);
    draw.x1C = *(u32 *)((u8 *)ppvMng + 0x78);
    draw.geometry.tables.points = base->pts;
    draw.geometry.tables.normals = base->normals;
    draw.workBuffer = D_00303550;
    draw.x0C.word = 0;
    draw.uv.packed = 0;
    draw.x40 = 0;
    draw.x44 = draw.matrix = base->m50;
    draw.lightColors = D_006A3B70;
    draw.lightPositions = D_006A3B30;
    draw.localMatrix = base->m10;
    draw.packet = D_006A3BCC;
    D_006A3BCC = op1_md_draw((OmdH *)mdl, &draw);
}

void func_0026D640(char *base, T6_PrEnt *ctx)
{
    Wkf0f4f8fCf10f14 *w = SLOT_WORK(Wkf0f4f8fCf10f14, base, ctx, 2);

    w->f0 = w->f4 = w->f8 = w->fC = w->f10 = w->f14 = 0.0f;
}

typedef struct {
    float u;
    float vu;
    float au;
    float v;
    float vv;
    float av;
} WkUv6;

void func_0026D670(ScriptWork *base, u8 *param, T6_PrEnt *ctx)
{
    OpMdDrawReq draw;
    s32 *slot = ctx->slot;
    WkUv6 *w = (WkUv6 *)(base->data + slot[2]);
    u8 *mdl;

    if (D_006A3BC4 == 0) {
        w->vu += w->au;
        w->u += w->vu;
        w->vv += w->av;
        w->v += w->vv;
        if (*(s32 *)param == base->frameTime) {
            w->u += *(float *)(param + 0x8);
            w->vu += *(float *)(param + 0xC);
            w->au += *(float *)(param + 0x10);
            w->v += *(float *)(param + 0x14);
            w->vv += *(float *)(param + 0x18);
            w->av += *(float *)(param + 0x1C);
        }
    }
    if (*(u32 *)(param + 4) == 0xFFFF) {
        return;
    }
    PPP_MUL_COL(draw.color.channel, base->data + slot[0], (u8 *)ppvMng + 0x70);
    if (draw.color.channel[3] == 0) {
        return;
    }
    mdl = *(u8 **)(*(u8 **)((u8 *)D_006A3924 + 0x20) + (*(u32 *)(param + 4) << 5) + 0x1C);
    if (*(u32 *)mdl & 1) {
        draw.flags = 0x80;
    } else {
        draw.flags = 0xC;
    }
    if (!(*(u32 *)mdl & 2)) {
        draw.flags |= 0x10;
    }
    draw.drawId = *(u16 *)(mdl + 0x16);
    draw.x0A = 0;
    draw.x1C = *(u32 *)((u8 *)ppvMng + 0x78);
    draw.geometry.tables.points = base->pts;
    draw.geometry.tables.normals = base->normals;
    draw.workBuffer = D_00303550;
    draw.matrix = base->m50;
    draw.lightColors = D_006A3B70;
    draw.lightPositions = D_006A3B30;
    draw.localMatrix = base->m10;
    draw.packet = D_006A3BCC;
    draw.x0C.word = 0;
    draw.uv.offset.u = (s32)(w->u * 65536.0f);
    draw.uv.offset.v = (s32)(w->v * 65536.0f);
    draw.x40 = 0;
    draw.x44 = 0;
    D_006A3BCC = op1_md_draw((OmdH *)mdl, &draw);
}

void func_0026D890(char *base, T6_PrEnt *ctx) {
    Wkh0h2 *w = SLOT_WORK(Wkh0h2, base, ctx, 0);

    w->h0 = w->h2 = 0;
}

typedef struct {
    /* 0x00 */ u16 h0;
    /* 0x02 */ u16 h2;
} Work26D8B0;

void func_0026D8B0(u8 *base, u8 *k, T6_PrEnt *ctx)
{
    ShapeDrawWork shapeWork;
    u8 *col_src;
    Work26D8B0 *w;
    ShapeAnimation **entry;
    ShapeAnimation *data;
    ShapeFrame *frame;
    s32 ofs;

    w = SLOT_WORK(Work26D8B0, base, ctx, 0);
    col_src = SLOT_WORK(u8, base, ctx, 1);
    if (*(u32 *)(k + 4) == 0xFFFF) {
        return;
    }
    entry = D_006A3924->tbl + *(u32 *)(k + 4);
    shapeWork.draw.secondMatrix = base + 0x50;
    shapeWork.draw.matrix = base + 0x50;
    shapeWork.draw.flags = 0x80;
    __builtin_memset(shapeWork.draw.params, 0, sizeof(shapeWork.draw.params));
    shapeWork.draw.field18 = 0;
    MMI_MUL_COLOR(shapeWork.draw.color.channel, col_src, (u8 *)ppvMng + 0x70);
    data = *entry;
    frame = &data->frames[w->h2];
    ofs = frame->offset;
    shapeWork.draw.packet = D_006A3BCC;
    D_006A3BCC = func_002CD590((u8 *)data + ofs, &shapeWork.draw);
    if (D_006A3BC4 == 0) {
        w->h0 += *(u16 *)(k + 8);
        if (w->h0 >= frame->duration) {
            u16 old = w->h2;
            w->h0 -= (u16)frame->duration;
            w->h2 = old + 1;
            if (w->h2 >= data->packetCount) {
                if (frame->flags & 0x80) {
                    w->h0 = 0;
                    __asm__("" : : : "memory"); /* DEBT(ORDER): reset elapsed time before wrapping the frame index. */
                    w->h2 = 0;
                } else {
                    w->h2 = old;
                    w->h0 = 0;
                }
            }
        }
    }
}


typedef struct P26Node {
    struct P26Node *next;
    u8 pad4[8];
    int wC;
} P26Node;

typedef struct P26List {
    u8 pad0[4];
    P26Node *head;
    u8 pad8[4];
    u16 count;
} P26List;

typedef struct P26Arg1 {
    u8 pad0[0xC];
    int b0 : 1;
    u8 pad10[0x10];
    int ofs20;
} P26Arg1;

typedef struct P26Arg2 {
    u8 pad0[4];
    u16 step4;
} P26Arg2;


void func_0026DA30(P26List *a0, P26Arg1 *a1, P26Arg2 *a2, int a3)
{
    P26Node *s0;
    int s1;
    int **slot;
    int *p;
    int *next;

    s0 = a0->head;
    switch (a1->b0) {
    case 0:
        s1 = a0->count;
        do {
            slot = (int **)((char *)s0 + a1->ofs20 + a3 * 4);
            p = *slot;
            next = (int *)((char *)p + a2->step4);
            if (*next == s0->wC) {
                p = next;
                *slot = p;
            }
            func_0026D8B0((u8 *)s0, (u8 *)p, (T6_PrEnt *)a2);
            s1--;
            s0 = s0->next;
        } while (s1 != 0);
        break;
    }
}
