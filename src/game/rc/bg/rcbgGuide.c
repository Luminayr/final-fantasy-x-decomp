/* tu_152 0x195378-0x197cd8: medium; rcbgGuide (config/tu_map.tsv) */
#define func_00195750 _hdr_func_00195750
#define func_00195378 _hdr_func_00195378
#define rcbgGuideSetModelSub _hdr_rcbgGuideSetModelSub
#define func_001956B0 _hdr_func_001956B0
#include "common.h"
#include "ffx/r2.h"
#include "ffx/q3.h"
#include "ffx/s2.h"
#include "ffx/t2.h"
#include "ffx/v2.h"
#include "ffx/g2.h"
#include "vu0.h"
#undef func_001956B0
#undef rcbgGuideSetModelSub
#undef func_00195750
#undef func_00195378

void func_001950B0(void *, void *);
void func_00195378(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    s32 sp0[3];
    s32 sp10[4];

    sp0[0] = arg1;
    sp10[2] = arg3;
    sp10[0] = 1;
    sp10[3] = arg4;
    sp0[1] = arg2;
    sp10[1] = (s32)sp0;
    sp0[2] = 0;
    func_001950B0(arg0, sp10);
}

void func_001953B8(u8 *o, s32 n, float size)
{
    float fv[4];
    s32 iv[4];
    float half;
    float sc;
    float inv;
    u8 *p;
    u8 *omd;
    s16 *vtx;
    float *bbox;
    s32 y;
    s32 x;

    half = size * 0.5f;
    func_00195378(o, 6, n * n, (n + 1) * (n + 1), 0);
    p = func_001958F0((R2Obj195b *)o, 0);
    for (y = 0; y < n; y++) {
        for (x = 0; x < n; x++) {
            s32 v0 = y * (n + 1) + x;
            s32 v1 = (y + 1) * (n + 1) + x;

            p[0] = 0x80;
            p[1] = 0x80;
            p[2] = 0x80;
            p[3] = 0x80;
            p[4] = 0x80;
            p[5] = 0x80;
            p[6] = 0x80;
            p[7] = 0x80;
            p[8] = 0x80;
            p[9] = 0x80;
            p[10] = 0x80;
            p[11] = 0x80;
            p[12] = 0x80;
            p[13] = 0x80;
            p[14] = 0x80;
            p[15] = 0x80;
            *(s16 *)(p + 0x10) = v0;
            *(s16 *)(p + 0x12) = v0 + 1;
            *(s16 *)(p + 0x14) = v1;
            *(s16 *)(p + 0x16) = v1 + 1;
            *(s16 *)(p + 0x18) = 0;
            *(s16 *)(p + 0x1A) = 0;
            *(s16 *)(p + 0x1C) = 0x1000;
            *(s16 *)(p + 0x1E) = 0;
            *(s16 *)(p + 0x20) = 0;
            *(s16 *)(p + 0x22) = 0x1000;
            *(s16 *)(p + 0x24) = 0x1000;
            *(s16 *)(p + 0x26) = 0x1000;
            p += 0x28;
        }
    }

    bbox = (float *)(o + 0x90);
    bbox[0] = bbox[2] = -half;
    bbox[4] = bbox[6] = half;
    bbox[1] = bbox[5] = 0.0f;
    sc = func_0018F458((W3Obj20 *)bbox);

    inv = 1.0f / sc;
    omd = *(u8 **)(o + 0x14);
    vtx = (s16 *)(omd + *(s32 *)(omd + 8));
    fv[1] = fv[3] = 0.0f;
    for (y = 0; y <= n; y++) {
        for (x = 0; x <= n; x++) {
            float *fvp = fv;
            fv[0] = (size * (float)x / (float)n - half) * inv;
            fv[2] = -((size * (float)y / (float)n - half) * inv);
            VU0_LQC2(31, 0, fvp);
            VU0_OP("vftoi0.xyzw $vf31, $vf31");
            VU0_SQC2(31, 0, iv);
            vtx[0] = iv[0];
            vtx[1] = iv[1];
            vtx[2] = iv[2];
            vtx += 3;
        }
    }
    rcbgModelSetScale(o, sc);
}

void rcbgModelCreateFromOMD(int *p, int v) {
    p[5] = v;
}

void rcbgModelSetScale(void *p, float v) {
    R2Obj195 *o = p;

    v = v * 10.0f;
    func_0018F260(&o->fC0, v, v, v);
}

float func_00195688(void *p) {
    R2Obj195 *o = p;

    return o->fC0 / 10.0f;
}

void func_001956A8(void *p, u64 v) {
    R2Obj195 *o = p;

    op_md_tex0_reset(o->f14, v);
}

/* DEBT(CAST) */
void func_001956B0(void *arg0, s32 arg1) {
    s32 var_10;
    s32 var_9;
    s32 temp_5;
    void *temp_2;
    void *var_6;
    void *var_7;

    temp_2 = (*(void **)((u8 *)(arg0) + (0x14)));
    temp_5 = arg1 & 0xFF;
    var_10 = (*(s16 *)((u8 *)(temp_2) + (0x10)));
    var_7 = temp_2 + 0x20;
    if (var_10 > 0) {
        do {
            var_6 = var_7 + 0x10;
            for (var_9 = 0; var_9 < (*(s16 *)((u8 *)(var_7) + (2))); var_9 += 1) {
                (*(s8 *)((u8 *)(var_6) + (3))) = temp_5;
                (*(s8 *)((u8 *)(var_6) + (7))) = temp_5;
                (*(s8 *)((u8 *)(var_6) + (0xB))) = temp_5;
                if ((*(s8 *)((u8 *)(var_7) + (1))) >= 4) {
                    (*(s8 *)((u8 *)(var_6) + (0xF))) = temp_5;
                }
                var_6 += D_00313710[(s8) (u8) (*(s8 *)((u8 *)(var_7) + (1)))];
            }
            var_10 -= (s16) (u16) (*(s16 *)((u8 *)(var_7) + (2)));
            var_7 = var_6;
        } while (var_10 > 0);
    }
}

void func_00195750(void)
{
}

#include "vu0.h"
extern float func_00195688(void *);

void _rcbgModelDraw(u8 *o) __asm__("rcbgModelDraw");
void _rcbgModelDraw(u8 *o)
{
    float m[16];
    float v[4][4];
    float inv;
    int ki;

    if ((*(u32 *)(o + 0x10) & 4) == 0) {
        func_002DCE38(m, o + 0x100, o + 0xC0);
        rcbgSetWorldMatrix(m);
        func_0019A840();
    }
    if (*(u32 *)(o + 0x10) & 1) {
        register u8 *p90 __asm__("$16") = o + 0x90;
        register int ki __asm__("$4");
        register float *v0p __asm__("$5");
        register float *v1p __asm__("$3");
        register u8 *pA0 __asm__("$2");
        float sc = func_00195688(o);
        v0p = v[0];
        inv = 1.0f / sc;
        MIPS_MFC1(ki, inv);
        VU0_LQC2(31, 0, p90);
        VU0_QMTC2_NI(30, ki);
        VU0_OP("vmulx.xyz $vf31, $vf31, $vf30x");
        VU0_SQC2(31, 0, v0p);
        v1p = v[1];
        pA0 = o + 0xA0;
        __asm__("" : "+r"(v1p), "+r"(pA0));
        VU0_LQC2(31, 0, pA0);
        VU0_QMTC2_NI(30, ki);
        VU0_OP("vmulx.xyz $vf31, $vf31, $vf30x");
        VU0_SQC2(31, 0, v1p);
        v[2][0] = v[0][0];
        v[2][1] = v[0][1];
        v[2][2] = v[1][2];
        v[3][0] = v[1][0];
        v[3][1] = v[1][1];
        v[3][2] = v[0][2];
        v[3][3] = v[2][3] = v[0][3] = v[1][3] = 1.0f;
        if (func_0019A8A8(D_00313950, v0p, 4) != 0) {
            return;
        }
    }
    func_00195948((*(u32 *)(o + 0x10) & 2) ? 1 : 2);
    op1_md_draw(*(void **)(o + 0x14), o + 0x20);
    func_001927F8();
}

u8 *rcbgModelGetPrimHeader(R2Obj195b *o, int n) {
    u8 *p = (u8 *)o->f14 + o->f14->w4;
    int i;

    for (i = 0; i < n; i++) {
        p += D_00313710[(s8)p[1]] * *(s16 *)(p + 2) + 0x10;
    }
    return p;
}

u8 *func_001958F0(R2Obj195b *o, int n) {
    return rcbgModelGetPrimHeader(o, n) + 0x10;
}

u8 *func_00195910(R2Obj195b *o) {
    R2Sub195 *s = o->f14;
    int size = s->h14 * 6;

    if ((size & 0xF) != 0) {
        size = (size & ~0xF) + 0x10;
    }
    return (u8 *)s->wC + size;
}

void func_00195948(int a) {
    u64 regs[4];

    regs[1] = D_0056D948[1];
    regs[2] = D_0056D948[2];
    regs[3] = D_0056D948[3];
    regs[0] = (u64)a << 17 | 0x1000F;
    func_00192708(regs);
}

void rcbgModelFToS0(void *dst, Vec4 *src, int n, float scale)
{
    float fv[4];
    int iv[4];
    float inv;
    int ki;
    int i;

    inv = 1.0f / scale;
    MIPS_MFC1(ki, inv);
    for (i = 0; i < n; i++) {
        VU0_LQC2(31, 0, src);
        VU0_QMTC2_NI(30, ki);
        VU0_OP("vmulx.xyz $vf31, $vf31, $vf30x");
        VU0_SQC2(31, 0, fv);
        VU0_LQC2(31, 0, fv);
        VU0_OP("vftoi0.xyzw $vf31, $vf31");
        VU0_SQC2(31, 0, iv);
        ((s16 *)dst)[0] = iv[0];
        ((s16 *)dst)[1] = iv[1];
        ((s16 *)dst)[2] = iv[2];
        src++;
        dst = (s16 *)dst + 3;
    }
}

void rcbgModelDump(float *dst, s16 *src, int n, float scale)
{
    int iv[4];
    u_long128 fv;
    int i;

    for (i = 0; i < n; i++) {
        iv[0] = src[0];
        iv[1] = src[1];
        iv[2] = src[2];
        VU0_LQC2(31, 0, iv);
        VU0_OP("vitof0.xyzw $vf31, $vf31");
        VU0_SQC2(31, 0, &fv);
        VU0_LQC2(31, 0, &fv);
        VU0_QMTC2_NI(30, scale);
        VU0_OP("vmulx.xyz $vf31, $vf31, $vf30x");
        VU0_SQC2(31, 0, dst);
        src += 3;
        dst += 4;
    }
}

extern s32 _m2c_func_00195A88_D_0056D968 __asm__("D_0056D968");
/* DEBT(CAST) */
void func_00195A88(void *arg0) {
    s16 temp_18;
    s16 temp_6;
    s16 temp_7;
    s32 temp_5;
    s32 var_17;
    void *temp_2;
    void *var_16;

    var_17 = 0;
    temp_2 = (*(void **)((u8 *)(arg0) + (0x14)));
    temp_18 = (*(s16 *)((u8 *)(temp_2) + (0x12)));
    var_16 = temp_2 + (*(s32 *)((u8 *)(temp_2) + (8)));
    if (temp_18 > 0) {
        do {
            temp_6 = (*(s16 *)((u8 *)(var_16) + (0)));
            temp_5 = var_17;
            temp_7 = (*(s16 *)((u8 *)(var_16) + (4)));
            var_17 += 1;
            var_16 += 6;
            func_0018F5E8(&_m2c_func_00195A88_D_0056D968, temp_5, temp_6, temp_7);
        } while (var_17 < temp_18);
    }
}

void *rcbgGuideNew(void) {
    void *p = _rcAlloc(0x80, D_0056D980, 0x6F);

    func_00195B68(p);
    return p;
}

void func_00195B40(void *p) {
    func_00195BB0(p);
    func_0018FC10(p);
}

void func_00195B68(void *p) {
    Obj195B68 *o = p;

    func_002EF0D0(o, 0, 0x80);
    o->f6C = 350.0f;
    D_00313720 |= 0x100;
    rcbgGuideUpdateEx();
}

void func_00195BB0(void *p) {
    Q3Slot8 *o = p;

    if (o->buf != 0) {
        rcbgModelDelete(o->buf);
        o->buf = 0;
    }
}

void func_00195BE8(void) {
}

void rcbgGuideSetModelFromIdMap(struct W3Sub *sub, void *item) {
    GuideMap *g = (GuideMap *)sub; /* DEBT(CAST): W3Sub is the opaque view */

    if (g->model != 0) {
        rcbgModelDelete(g->model);
        g->model = 0;
    }
    if (item != 0) {
        g->id = (int)item; /* DEBT(TYPE): declared as a pointer, it is an id */
        g->src = 0;
        rcbgGuideSetModelSub(g);
    } else {
        func_00195C58(g);
    }
}

void func_00195C58(GuideMap *g) {
    GuideSrc *src;
    S2Vt *m;
    Vec4 *v;
    GuidePoly *q;
    GuideTri *tri;
    u8 *data;
    float inv;
    float f;
    int total;
    int nv;
    int i;
    int j;

    if (g->model != 0) {
        rcbgModelDelete(g->model);
        g->model = 0;
    }
    g->id = 0;
    src = (GuideSrc *)Sg_IdGetPtr(); /* DEBT(TYPE): declared returning s32 */
    g->src = src;
    if (src != 0) {
        total = 0;
        for (i = 0; i < src->ngrp; i++) {
            total += src->grp[i].ntri;
        }
        if (total >= 512) {
            func_0018F5E8(D_0056D990, total, 512);
            return;
        }
        nv = src->nvtx;
        m = rcbgModelNew();
        func_00195378(m, 0, total, nv, 0);
        v = _rcAlloc(nv * sizeof(Vec4), D_0056D980, 229);
        inv = 1.0f / src->scale;
        for (i = 0; i < nv; i++) {
            v[i].x = src->vtx[i].x * inv;
            v[i].y = 0.0f;
            v[i].z = src->vtx[i].z * inv;
        }
        rcBBoxSet(&m->v90, v, nv);
        data = (u8 *)((R2Obj195b *)m)->f14 + ((R2Obj195b *)m)->f14->w8; /* DEBT(CAST): the model is also seen as R2Obj195b */
        f = func_0018F458(&m->v90);
        rcbgModelFToS0(data, v, nv, f);
        rcbgModelSetScale(m, f);
        q = (GuidePoly *)func_001958F0((R2Obj195b *)m, 0);
        for (i = 0; i < src->ngrp; i++) {
            tri = src->grp[i].tri;
            for (j = 0; j < src->grp[i].ntri; j++) {
                q->col[0][0] = q->col[0][1] = q->col[0][2] = 0xFF;
                q->col[0][3] = 0x80;
                q->col[1][0] = q->col[1][1] = q->col[1][2] = 0xFF;
                q->col[1][3] = 0x80;
                q->col[2][0] = q->col[2][1] = q->col[2][2] = 0xFF;
                q->col[2][3] = 0x80;
                q->v[0] = tri[j].v[0];
                q->v[1] = tri[j].v[1];
                q->v[2] = tri[j].v[2];
                q->h12 = 0;
                q++;
            }
        }
        m->w10 |= 6;
        if (v != 0) {
            func_0018FC10(v);
        }
        g->model = m;
        rcbgGuideSetModelSub(g);
    }
}

void _m2c_rcbgGuideSetModelSub_func_0018F410(void *, s32) __asm__("func_0018F410");
void _m2c_rcbgGuideSetModelSub_func_001956B0(void *, s32) __asm__("func_001956B0");
void _m2c_rcbgGuideSetModelSub_func_00195FF8(void *) __asm__("func_00195FF8");
void *_m2c_rcbgGuideSetModelSub_func_00197C90() __asm__("func_00197C90");
/* DEBT(CAST) */
void rcbgGuideSetModelSub(void *arg0) {
    float temp_f0;
    float temp_f2;
    float var_f1;
    void *temp_17;
    void *temp_2;

    temp_2 = _m2c_rcbgGuideSetModelSub_func_00197C90();
    (*(s32 *)((u8 *)(temp_2) + (0x40))) = (s32) (arg0 + 0x10);
    temp_17 = temp_2 + 0x90;
    _m2c_rcbgGuideSetModelSub_func_001956B0(temp_2, 0x80);
    _m2c_rcbgGuideSetModelSub_func_0018F410(temp_17, arg0 + 0x50);
    temp_f2 = (*(float *)((u8 *)(temp_17) + (0x10))) - (*(float *)((u8 *)(temp_2) + (0x90)));
    (*(float *)((u8 *)(arg0) + (0x64))) = temp_f2;
    temp_f0 = (*(float *)((u8 *)(temp_17) + (0x18))) - (*(float *)((u8 *)(temp_17) + (8)));
    (*(float *)((u8 *)(arg0) + (0x68))) = temp_f0;
    var_f1 = temp_f0 < temp_f2 ? temp_f2 : temp_f0;
    (*(float *)((u8 *)(arg0) + (0x60))) = var_f1;
    _m2c_rcbgGuideSetModelSub_func_00195FF8(arg0);
}

typedef struct {
    s16 a[5];
} GuideTbl5;

typedef struct {
    u8 pad0[0x10];
    u32 w10;
} GuideModelBits;

extern GuideTbl5 D_0056D9D0;
int _rcbgGuide_func_0013A278(void) __asm__("func_0013A278");
GuideModelBits *_rcbgGuide_func_00197C90(void *g) __asm__("func_00197C90");

void func_00195FF8(GuideMap *g) {
    GuideTbl5 tbl = D_0056D9D0;
    int idx = -1;
    int id = _rcbgGuide_func_0013A278();
    int i;
    GuideModelBits *m;

    for (i = 0; tbl.a[i] != 0; i++) {
        if (id == tbl.a[i]) {
            idx = i;
            break;
        }
    }
    if (idx >= 0) {
        m = _rcbgGuide_func_00197C90(g);
        if (m != 0) {
            m->w10 &= 0xFFFFFFFDL;
        }
        *(int *)((u8 *)g + 0x70) = func_001BE510() + (idx << 9);
    }
}

int func_001960D0(float *p0, float *p1, float *q0, float *q1, float *out)
{
    int ret = 0;
    float dx1 = p1[0] - p0[0];
    float dy1 = p1[1] - p0[1];
    float dx2 = q1[0] - q0[0];
    float dy2 = q1[1] - q0[1];
    register float det __asm__("$f2") = dx2 * dy1 - dy2 * dx1;
    float t;
    float s;

    if (det > 1e-5f || det < -1e-5f) {
        t = (dx1 * (q0[1] - p0[1]) - dy1 * (q0[0] - p0[0])) / det;
        if (t >= 0.0f && t <= 1.0f) {
            float dx3 = p0[0] - q0[0];
            float dy3 = p0[1] - q0[1];
            s = (dx2 * dy3 - dy2 * dx3) / (dy2 * dx1 - dx2 * dy1);
            if (s >= 0.0f && s <= 1.0f) {
                float u = 1.0f - s;
                ret = 1;
                out[0] = p0[0] * u + p1[0] * s;
                out[1] = p0[1] * u + p1[1] * s;
            }
        }
    }
    return ret;
}

extern float D_00313750[];
extern float func_002E93A0(float a);
extern void func_00190698(float *col, float x, float y, float size, float ang);
extern void func_00190BF0(float *col, float x, float y, float size);

void func_001961F8(void *obj, float *p0, float *p1, float *rect, float f12_unused, float alpha)
{
    float c0[4];
    float c1[4];
    float c2[4];
    float c3[4];
    float hit[4];
    float dir[4];
    float col[4];
    float ang;
    float t;
    float *base;

    c0[0] = rect[0];
    c0[1] = rect[1];
    c0[2] = 0.0f;
    c0[3] = 0.0f;
    c1[0] = rect[2];
    c1[1] = rect[1];
    c1[2] = 0.0f;
    c1[3] = 0.0f;
    c2[0] = rect[0];
    c2[1] = rect[3];
    c2[2] = 0.0f;
    c2[3] = 0.0f;
    c3[0] = rect[2];
    c3[1] = rect[3];
    c3[2] = 0.0f;
    c3[3] = 0.0f;

    {
        int r;
        if (func_001960D0(p0, p1, c0, c1, hit)) {
            r = 1;
        } else if (func_001960D0(p0, p1, c2, c3, hit)) {
            r = 1;
        } else if (func_001960D0(p0, p1, c0, c2, hit)) {
            r = 1;
        } else {
            r = (func_001960D0(p0, p1, c1, c3, hit) != 0);
        }
        if (!r) {
            VU0_LQC2(31, 0, p1);
            VU0_SQC2(31, 0, hit);
        }
    }

    dir[0] = p1[0] - p0[0];
    dir[1] = p1[1] - p0[1];
    dir[2] = dir[3] = 0.0f;
    rcVec3fNormalize((R2Vec4 *)dir);
    ang = func_002E93A0(dir[0]);
    if (dir[1] > 0.0f) {
        ang = 6.2831854820251465f - ang;
    }

    t = (float)(*(s32 *)((u8 *)obj + 0x74) & 0xF) / 15.0f;
    base = D_00313750;
    col[0] = (base[4] - 204.0f) * t + 204.0f;
    col[1] = (base[5] - 96.0f) * t + 96.0f;
    col[2] = (base[6] - 32.0f) * t + 32.0f;
    col[3] = alpha * 128.0f;
    func_00190698(col, hit[0], hit[1], 6.0f, ang);

    t *= 10.0f;
    VU0_LQC2(31, 0, (u8 *)base + 0x50);
    VU0_SQC2(31, 0, col);
    col[3] *= alpha;
    func_00190BF0(col, hit[0], hit[1], t);
}

extern s32 D_00313734;
extern s32 D_00313738;
extern s32 D_0031373C;
extern s32 D_00313740;
extern s32 D_00313744;
extern s32 D_00313748;

void func_00196498(int a0)
{
    if (a0 != 0) {
        switch (D_00313734) {
        case 0:
            D_0031373C++;
            if (D_0031373C >= D_00313738) {
                D_0031373C = 0;
                D_00313734 = 1;
            }
            break;
        case 1:
            if (D_00313744 < D_00313740) {
                D_00313744++;
                if (D_00313744 < D_00313740) {
                    break;
                }
            }
            D_00313734 = 2;
            break;
        case 2:
            break;
        case 3:
            D_00313734 = 1;
            break;
        }
    } else {
        switch (D_00313734) {
        case 0:
            break;
        case 1:
            D_00313734 = 3;
            break;
        case 2:
            D_0031373C++;
            if (D_0031373C > D_00313738) {
                D_0031373C = 0;
                D_00313734 = 3;
            }
            break;
        case 3:
            if (D_00313744 > 0) {
                D_00313744--;
                if (D_00313744 > 0) {
                    break;
                }
            }
            D_00313734 = 0;
            break;
        }
    }
    D_00313748 = (D_00313744 << 7) / D_00313740;
}

extern s32 _m2c_rcbgGuideUpdateEx_D_00313734 __asm__("D_00313734");
extern s32 _m2c_rcbgGuideUpdateEx_D_0031373C __asm__("D_0031373C");
extern s32 _m2c_rcbgGuideUpdateEx_D_00313744 __asm__("D_00313744");
extern s32 _m2c_rcbgGuideUpdateEx_D_00313748 __asm__("D_00313748");
void rcbgGuideUpdateEx(void) {
    _m2c_rcbgGuideUpdateEx_D_00313734 = 0;
    _m2c_rcbgGuideUpdateEx_D_0031373C = 0;
    _m2c_rcbgGuideUpdateEx_D_00313744 = 0;
    _m2c_rcbgGuideUpdateEx_D_00313748 = 0;
}

void func_00196638(struct W3Sub *sub) {
    func_00196640(sub, 1);
}

typedef struct G640Info {
    int id;
    int flags;
    float x;
    float y;
    float z;
    float dir;
    int pad[2];
} G640Info;
typedef struct G640Model {
    u8 pad0[0x20];
    s32 w20;
} G640Model;
extern float D_00313780[];
extern s32 _g640_D_00313720 __asm__("D_00313720");
extern s32 _g640_D_00313748 __asm__("D_00313748");
float _g640_func_001496F0(int) __asm__("func_001496F0");
int _g640_func_001499A8(int, G640Info *) __asm__("func_001499A8");
void _g640_func_00197A00(void *, float *, float *) __asm__("func_00197A00");
void _g640_rcbgSetViewMatrix(float *, float *, float *, float *, float) __asm__("rcbgSetViewMatrix");
float _g640_rcbgSetProjectionMatrixSub(float *, int, float *, float, float, float) __asm__("rcbgSetProjectionMatrixSub");
void _g640_rcMat4fSetTranslate(void *, float, float, float) __asm__("rcMat4fSetTranslate");
void _g640_func_0018F250(void *, float *) __asm__("func_0018F250");
void _g640_func_001AC5E0(float *, float *, float) __asm__("func_001AC5E0");
void _g640_func_00190588(float, float, float, float, float *) __asm__("func_00190588");
void _g640_func_00190DE8(float, float, float, float, float *) __asm__("func_00190DE8");
void _g640_func_00190C98(float *, float, float, float) __asm__("func_00190C98");
void _g640_func_002DCFD8(void *, void *, float) __asm__("func_002DCFD8");
void _g640_rcbgGuideUpdateWalk(void *, void *, float *) __asm__("rcbgGuideUpdateWalk");
void _g640_rcbgModelDraw(void *) __asm__("rcbgModelDraw");
void _g640_AtelGetActorStartPos(int, float *, float *, float *) __asm__("AtelGetActorStartPos");
void _g640_AtelGetActorEndPos(int, float *, float *, float *) __asm__("AtelGetActorEndPos");
void _g640_func_00197868(void *, float, float) __asm__("func_00197868");
void _g640_func_001927F8(void) __asm__("func_001927F8");
/* GS SCISSOR_1 register value (the libgraph SCE_GS_SET_SCISSOR form). */
#define G640_SCISSOR(a, b, c, d) ((u64)(a) | ((u64)(b) << 16) | ((u64)(c) << 32) | ((u64)(d) << 48))

void func_00196640(struct W3Sub *sub, int a)
{
    /* GS register lists (value, register); the compiler emits both initialisers and the pooled
     * constant for (float)gh into this unit's .rodata (config/c_rodata.json). */
    u64 gs0[8] = { 0, 0x47, 0, 0x4E, 0, 0x42, 0, -1 };
    u64 gs1[4] = { 0, 0x40, 0, -1 };
    float mvp[16];
    float proj[16];
    float view[16];
    float up[4];
    float tgt[4];
    float v[4];
    float cur[4];
    float rect[4];
    float pos[4];
    float col[4];
    G640Info info;
    float mt[16];
    float ms[16];
    float mr[16];
    float sv[4];
    float ps[4];
    float pe[4];
    float scale;
    u8 *m;
    int flag;
    int idx;
    int i;
    int n;
    int flags;
    int x0, ye, y0, xe, x1, y1;
    int gx, gy;
    float alpha;
    float zoom;
    float rot;
    float w, h;
    float cx, cy, bx, fy0;
    int gw, gh, ox, oy;
    float fy1, fx1;
    float fx, fy;
    float dir;
    float blink;
    float ca;
    W3Pool *pool;
    u8 *p;

    m = (u8 *)_rcbgGuide_func_00197C90((u8 *)sub);
    if (m == 0) {
        return;
    }
    if (!(_g640_D_00313720 & 1)) {
        rcbgGuideUpdateEx();
        return;
    }
    func_00196498(a);
    if (_g640_D_00313748 == 0) {
        return;
    }
    alpha = (float)_g640_D_00313748 * (1.0f / 128.0f);
    p = m + 0x20;
    p[8] = 0x48;
    p[0x18] = 0x20;
    p[0x19] = 0x20;
    p[0x1A] = 0x40;
    p[0x1B] = (_g640_D_00313748 * 0x60) / 128;
    ((G640Model *)m)->w20 &= ~8;
    pool = (W3_CORE() != 0) ? W3_CORE()->pool : 0;
    zoom = pool->fFC;
    rot = _g640_func_001496F0(pool->curItem);
    _g640_func_00197A00((u8 *)sub, &scale, pos);
    up[0] = 0.0f;
    up[2] = 1.0f;
    up[1] = 0.0f;
    up[3] = 0.0f;
    RC_VEC4_COPY(v, (u8 *)sub + 0x50);
    RC_VEC4_COPY(tgt, (u8 *)sub + 0x50);
    v[1] -= *(float *)((u8 *)sub + 0x60) * 4.0f / scale;
    if (v[1] < -*(float *)((u8 *)sub + 0x6C)) {
        v[1] = -*(float *)((u8 *)sub + 0x6C);
        n = func_001497E0();
        for (i = 0; i < n; i++) {
            if (_g640_func_001499A8(i, &info) && (info.flags & 0x800)) {
                tgt[0] = info.x;
                tgt[2] = info.z;
                tgt[1] = 0.0f;
                tgt[3] = 1.0f;
                RC_VEC4_SCALE_VF31(tgt, 1.0f / zoom);
                VU0_SQC2_NR(31, 0, tgt);
                break;
            }
        }
    }
    _g640_rcbgSetViewMatrix(view, v, tgt, up, 0.0f);
    _g640_rcbgSetProjectionMatrixSub(proj, 0, 0, 45.0f, pos[0], pos[1]);
    RC_VEC3_SCALE(sv, tgt, 10.0f);
    gw = 32;
    gh = 34;
    func_002DD128(mt);
    _g640_rcMat4fSetTranslate(mt, -sv[0], -sv[1], -sv[2]);
    func_002DD128(ms);
    _g640_func_0018F250(ms, sv);
    func_002DD128(mr);
    _g640_func_001AC5E0(mr, mr, rot);
    func_002DCE38(m + 0x100, mr, mt);
    func_002DCE38(m + 0x100, ms, m + 0x100);
    func_002DCE38((u8 *)sub + 0x10, m + 0x100, m + 0xC0);
    func_002DCE38((u8 *)sub + 0x10, view, (u8 *)sub + 0x10);
    func_002DCE38((u8 *)sub + 0x10, proj, (u8 *)sub + 0x10);
    func_002DCE38(mvp, view, m + 0x100);
    func_002DCE38(mvp, proj, mvp);
    gs0[0] = 0x30000;
    gs0[2] = 0x131000108;
    gs0[4] = 0x44;
    func_00192708(gs0);

    w = scale * 256.0f;
    cx = pos[0];
    cy = pos[1];
    bx = cx + 2048.0f;
    h = w * 0.8125f;
    x0 = (int)(cx - w * 0.5f + 256.0f);
    y0 = (int)(cy - h * 0.5f + 208.0f);
    cy += 2048.0f;
    x1 = x0 + (int)w;
    y1 = y0 + (int)h;
    xe = x1 - 1;
    ye = y1 - 1;
    fy0 = (float)(y0 + 0x730);
    rect[0] = (float)(x0 + 0x700);
    rect[1] = fy0;
    rect[2] = (float)(xe + 0x700);
    rect[3] = (float)(ye + 0x730);
    gs1[0] = G640_SCISSOR(x0, xe, y0, ye);
    func_00192708(gs1);
    col[0] = 0.0f;
    col[1] = 30.0f;
    col[2] = 20.0f;
    ca = alpha * 80.0f;
    col[3] = ca;
    _g640_func_00190588(bx, cy, w, h, col);
    {
        /* The result is unused; the compiler deleted the division and kept its divide-by-zero trap. */
        int dead = x0 / 0x600;
    }
    col[0] = 60.0f;
    col[1] = 100.0f;
    col[2] = 80.0f;
    ca = alpha * 48.0f;
    col[3] = ca;
    v[0] = 0.0f;
    v[1] = 0.0f;
    v[2] = 1.0f;
    v[3] = 1.0f;
    func_002DCE08(v, mvp, v);
    _g640_func_002DCFD8(v, v, v[3]);
    ox = x0 - 256;
    oy = y0 - 208;
    fy1 = (float)(y1 + 0x730);
    gx = ((int)(v[0] + 0.5f - 2048.0f) - ox) % gw;
    gy = ((int)(v[1] + 0.5f - 2048.0f) - oy) % gh;
    n = (int)(w / (float)gw + 1.0f);
    fx = (float)(x0 + gx + 0x700);
    for (i = 0; i < n; i++) {
        _g640_func_00190DE8(fx, fy0, fx, fy1, col);
        fx += (float)gw;
    }
    n = (int)(h / (float)gh + 1.0f);
    fx = (float)(x0 + 0x700);
    fy = (float)(y0 + gy + 0x730);
    fx1 = (float)(x1 + 0x700);
    for (i = 0; i < n; i++) {
        _g640_func_00190DE8(fx, fy, fx1, fy, col);
        fy += (float)gh;
    }
    if (*(int *)((u8 *)sub + 0x70) != 0) {
        gs0[4] = 0x48;
        func_00192708(&gs0[4]);
        _g640_rcbgGuideUpdateWalk((u8 *)sub, mvp, rect);
        gs0[4] = 0x44;
    }
    if (_g640_D_00313720 & 0x100) {
        _g640_rcbgModelDraw(m);
    }
    idx = -1;
    func_00192708(gs0);
    flag = 0;
    n = *(int *)((u8 *)sub + 0x74) % 30;
    if (n >= 16) {
        n = 30 - n;
    }
    blink = (float)n * 128.0f / 15.0f * alpha;
    n = func_001497E0();
    for (i = 0; i < n; i++) {
        int kind;
        int k2;
        if (!_g640_func_001499A8(i, &info)) {
            continue;
        }
        flags = info.flags;
        if (flags == 0) {
            continue;
        }
        if (flags & 0x2000) {
            flag = 1;
            continue;
        }
        k2 = (flags & 0xF0) >> 4;
        dir = info.dir + rot;
        v[0] = info.x;
        kind = flags & 0xF;
        v[2] = info.z;
        v[3] = 1.0f;
        v[1] = 0.0f;
        func_002DCE08(v, mvp, v);
        _g640_func_002DCFD8(v, v, v[3]);
        if (flags & 0x800) {
            idx = i;
            RC_VEC4_COPY(cur, v);
            continue;
        }
        RC_VEC4_COPY(col, &D_00313750[kind * 4]);
        if (flags & 0x1000) {
            col[3] = blink;
        } else {
            col[3] = col[3] * alpha;
        }
        switch (flags & 0xF0300) {
        case 0x100:
            _g640_func_00190588(v[0], v[1], 6.0f, 7.0f, col);
            break;
        case 0x200:
            func_00190698(col, v[0], v[1], 6.0f, dir);
            break;
        case 0x10000: {
            int type = AtelGetActorType(info.id);
            if (type == 2 || type == 5) {
                _g640_AtelGetActorStartPos(info.id, &ps[0], &ps[1], &ps[2]);
                _g640_AtelGetActorEndPos(info.id, &pe[0], &pe[1], &pe[2]);
                pe[3] = 1.0f;
                ps[3] = 1.0f;
                func_002DCE08(ps, mvp, ps);
                _g640_func_002DCFD8(ps, ps, ps[3]);
                func_002DCE08(pe, mvp, pe);
                _g640_func_002DCFD8(pe, pe, pe[3]);
                _g640_func_00190DE8(ps[0], ps[1], pe[0], pe[1], col);
            }
            break;
        }
        case 0x20000:
            _g640_func_00190C98(col, v[0], v[1], 8.0f);
            break;
        }
        if (flags & 0x400) {
            func_00190BF0(&D_00313750[k2 * 4], v[0], v[1], 10.0f);
        }
    }
    if (flag) {
        gs1[0] = G640_SCISSOR(0, 511, 0, 415);
        func_00192708(gs1);
        for (i = 0; i < n; i++) {
            if (_g640_func_001499A8(i, &info) && (info.flags & 0x2000)) {
                v[0] = info.x;
                v[2] = info.z;
                v[3] = 1.0f;
                v[1] = 0.0f;
                func_002DCE08(v, mvp, v);
                _g640_func_002DCFD8(v, v, v[3]);
                func_001961F8((u8 *)sub, cur, v, rect, rot, alpha);
            }
        }
        gs1[0] = G640_SCISSOR(x0, xe, y0, ye);
        func_00192708(gs1);
    }
    if (idx != -1 && _g640_func_001499A8(idx, &info)) {
        float *c = D_00313780;
        dir = info.dir + rot;
        RC_VEC4_COPY(col, c);
        col[3] *= alpha;
        func_00190698(col, cur[0], cur[1], 6.0f, dir);
        RC_VEC4_COPY(col, c + 8);
        col[3] *= alpha;
        func_00190BF0(col, cur[0], cur[1], 10.0f);
        if (*(int *)((u8 *)sub + 0x70) != 0) {
            _g640_func_00197868((u8 *)sub, info.x, info.z);
        }
    }
    gs1[0] = G640_SCISSOR(0, 511, 0, 415);
    func_00192708(gs1);
    _g640_func_001927F8();
    (*(int *)((u8 *)sub + 0x74))++;
}

void func_002DCFD8(void *, void *, float);

void rcbgGuideUpdateWalk(void *arg0, void *mtx, float *pos)
{
    R2Pkt pkt;
    float va[4];
    float vb[4];
    float vc[4];
    float vd[4];
    int vi[4];
    float *m;
    R2Qw *q;
    R2Qw *next;
    float hi;
    float lo;
    int i;
    int j;
    int in;
    u8 *bits;
    int mask;
    int byte;
    u32 col;
    float neg = -40.0f;
    float step = 40.0f;

    m = (float *)func_00197C90(arg0);
    va[0] = (m[0x24] - 2.0f) * 10.0f;
    va[1] = 0.0f;
    va[2] = (m[0x2A] + 2.0f) * 10.0f;
    va[3] = 1.0f;
    func_0018FCE0(&pkt);
    func_0018FD88(&pkt, (void *)D_00303550);
    q = pkt.cur;
    q->d.lo = 3 | ((u64)1 << 60);
    q->d.hi = 0xE;
    q++;
    q->d.lo = 0x30000;
    q->d.hi = 0x47;
    q++;
    q->d.hi = 1;
    q->d.lo = 0;
    q++;
    q->d.lo = 0x31000108;
    q->d.hi = 0x4E;
    q++;
    next = q + 1;
    lo = pos[1] + neg;
    hi = pos[3] - neg;
    for (i = 0; i < 0x40; i++) {
        RC_VEC4_COPY(vb, va);
        RC_VEC4_COPY(vc, va);
        vb[2] = vb[2] + neg * (float)i;
        vc[2] = vb[2] + neg;
        func_002DCE08(vd, mtx, vc);
        func_002DCFD8(vd, vd, vd[3]);
        if (hi < vd[1]) {
            continue;
        }
        func_002DCE08(vd, mtx, vb);
        func_002DCFD8(vd, vd, vd[3]);
        if (vd[1] < lo) {
            continue;
        }
        bits = *(u8 **)((u8 *)arg0 + 0x70) + i * 8;
        mask = 1;
        byte = *bits++;
        q->d.lo = 0x40 | ((u64)0x40224000 << 32);
        q->d.hi = 0x5555;
        q = next;
        for (j = 0; j < 0x40; j++) {
            col = (byte & mask) ? 0 : 0xFFFFFFFF;
            func_002DCE08(vd, mtx, vb);
            func_002DCFD8(vd, vd, vd[3]);
            RC_VEC4_FTOI4(vi, vd);
            q->w[0] = vi[0];
            q->w[1] = vi[1];
            q->w[2] = col;
            q->w[3] = 0;
            q++;
            func_002DCE08(vd, mtx, vc);
            func_002DCFD8(vd, vd, vd[3]);
            RC_VEC4_FTOI4(vi, vd);
            q->w[0] = vi[0];
            q->w[1] = vi[1];
            q->w[2] = col;
            q->w[3] = 0;
            q++;
            vb[0] += step;
            vc[0] += step;
            func_002DCE08(vd, mtx, vb);
            func_002DCFD8(vd, vd, vd[3]);
            RC_VEC4_FTOI4(vi, vd);
            q->w[0] = vi[0];
            q->w[1] = vi[1];
            q->w[2] = col;
            q->w[3] = 0;
            q++;
            func_002DCE08(vd, mtx, vc);
            func_002DCFD8(vd, vd, vd[3]);
            RC_VEC4_FTOI4(vi, vd);
            q->w[0] = vi[0];
            q->w[1] = vi[1];
            q->w[2] = col;
            q->w[3] = 0;
            q++;
            mask <<= 1;
            if (mask == 0x100) {
                byte = *bits++;
                mask = 1;
            }
        }
        next = q + 1;
    }
    q->d.lo = 2 | ((u64)1 << 60);
    q->d.hi = 0xE;
    q = next;
    q->d.lo = 0x50000;
    q->d.hi = 0x47;
    q++;
    q->d.lo = 0x31000108 | ((u64)1 << 32);
    q->d.hi = 0x4E;
    q++;
    pkt.cur = q;
    func_0018FDD0(&pkt);
    func_0018FE28(&pkt);
}

typedef struct GuideOff13 {
    s8 b[13];
} GuideOff13;

extern GuideOff13 D_0056DA48;
extern GuideOff13 D_0056DA58;

void func_00197868(void *arg0, float fx, float fz) {
    GuideOff13 ox = D_0056DA48;
    GuideOff13 oz = D_0056DA58;
    float v[4];
    float *m = (float *)func_00197C90(arg0);
    int gx, gz, i;

    v[0] = m[0x24] * 10.0f;
    v[1] = 0.0f;
    v[2] = m[0x2A] * 10.0f;
    v[3] = 1.0f;
    gx = (int)((fx - v[0]) / 40.0f);
    gz = (int)((v[2] - fz) / 40.0f);
    for (i = 0; i < 13; i++) {
        int x = gx + ox.b[i];
        int z;
        int idx;
        x = (x < 0) ? 0 : (x > 63 ? 63 : x);
        z = gz + oz.b[i];
        z = (z < 0) ? 0 : (z > 63 ? 63 : z);
        idx = x + (z << 6);
        (*(u8 **)((u8 *)arg0 + 0x70))[idx >> 3] |= 1 << (idx & 7);
    }
}

void func_00197A00(void *unused, float *scale, float *pos) {
    *scale = D_00313728 * (1.0f / 256.0f);
    pos[0] = D_0031372C - 256.0f;
    pos[1] = D_00313730 - 208.0f;
}

void func_00197A58(struct W3Sub *sub, int a) {
    D_00313724 = a;
    switch (a) {
    case 0:
        func_00197B70(sub, 0x80);
        func_00197B80(sub, 0x50, 0x40);
        break;
    case 1:
        func_00197B70(sub, 0x80);
        func_00197B80(sub, 0x1B0, 0x40);
        break;
    case 2:
        func_00197B70(sub, 0x80);
        func_00197B80(sub, 0x50, 0x160);
        break;
    case 3:
        func_00197B70(sub, 0x80);
        func_00197B80(sub, 0x1B0, 0x160);
        break;
    case 4:
        func_00197B70(sub, 0x100);
        func_00197B80(sub, 0x100, 0xD0);
        break;
    }
}

void func_00197B70(struct W3Sub *sub, int a) {
    D_00313728 = a;
}

void func_00197B80(struct W3Sub *sub, int a, int b) {
    D_0031372C = a;
    D_00313730 = b;
}

void func_00197B98(struct W3Sub *sub, int a) {
    if (a != 0) {
        D_00313720 |= 8;
    } else {
        D_00313720 &= ~8U;
    }
}

void func_00197BD0(struct W3Sub *sub, int a) {
    if (a != 0) {
        D_00313720 |= 1;
    } else {
        D_00313720 &= ~1U;
    }
}

void func_00197C08(struct W3Sub *sub, int a) {
    if (a != 0) {
        D_00313720 |= 0x100;
    } else {
        D_00313720 &= ~0x100U;
    }
}

void func_00197C40(struct W3Sub *sub, int a) {
    D_00313720 |= a;
}

void func_00197C58(struct W3Sub *sub, int a) {
    D_00313720 &= ~a;
}

int func_00197C70(struct W3Sub *sub) {
    return func_00197C90(sub) != 0;
}

int func_00197C90(struct W3Sub *sub) {
    int v = sub->w00;

    if (v == 0) {
        v = sub->w08;
    }
    return v;
}

void func_00197CA8(struct W3Sub *sub, float f) {
    sub->f6C = f;
}

float func_00197CB0(struct W3Sub *sub) {
    return sub->f6C;
}

int func_00197CB8(void) {
    return D_00313720;
}

int func_00197CC8(void) {
    return D_00313724;
}
