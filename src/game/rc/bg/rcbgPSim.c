/* tu_154 0x197cf8-0x198860: low; rcbgPSim (config/tu_map.tsv) */
#include "common.h"
#include "ffx/r2.h"
#include "ffx/q3.h"
#include "ffx/s2.h"
#include "ffx/v2.h"
#include "ffx/t2.h"

void func_001A43F8(void *particles);

R2ObjA8 *func_00197CF8(void) {
    R2ObjA8 *p = _rcAlloc(sizeof(R2ObjA8), D_0056DA88, 0x20);

    rcbgPSimInit(p);
    return p;
}

void func_00197D38(R2ObjA8 *sim) {
    rcbgPSimCreate(sim);
    func_0018FC10(sim);
}

void rcbgPSimInit(void *p) {
    R2ObjA8 *o = p;

    func_002EF0D0(o, 0, sizeof(*o));
    o->id = 0x20004;
    o->destroy = func_00197D38;
    o->update = func_00198690;
    o->draw = func_00198730;
}

void rcbgPSimCreate(void *p) {
    R2ObjA8 *sim = p;
    S2Vt *model = sim->model;
    R2Obj1A44 *particles;

    if (model != 0) {
        rcbgModelDelete(model);
        sim->model = 0;
    }
    particles = sim->particles;
    if (particles != 0) {
        func_001A43F8(particles);
        sim->particles = 0;
    }
}

#include "vu0.h"

void *rcfxDampNew(void);
void *rcfxGravityNew(void);
void *rcfxWindNew(void);

typedef struct {
    u8 b[8];
} PSimStrideTbl;

extern const PSimStrideTbl D_0056DA98;

typedef struct {
    u8 b00;
    s8 type;
    s16 count;
} PSimPrimHdr;

typedef struct {
    s32 a;
    s32 b;
} PSimEdge;

typedef struct {
    u8 pad00[0x20];
    PSimEdge *idx;
    float *len;
} PSimSpring;

void *func_001A43B8(void);
void func_001A4508(void *o, int n);
void rcbgModelDump(void *dst, void *src, int n, float scale);
void *func_001A4A38(void);
void *rcbgModelGetPrimHeader(void *o, int n);
extern void _psim_spring_alloc(void *s, int n) __asm__("func_001A4B60");

void func_00197E10(R2ObjA8 *o, S2Vt *model)
{
    R2Obj1A44 *part;
    V2PartData *hdr;
    PSimSpring *spring;
    PSimStrideTbl tbl;
    PSimPrimHdr *p;
    PSimEdge *edges;
    PSimEdge *dst;
    s32 *dup;
    int n_edges = 0;
    int n_unique;
    int i, j;
    register Vec4 *pos __asm__("$22"); /* DEBT(REG): retain the vertex array in s6 during spring construction */
    float *sp_len;
    Vec4 diff;

    o->model = model;
    part = func_001A43B8();
    o->particles = part;
    hdr = model->data;
    func_001A4508(part, hdr->count);
    pos = o->particles->p18;
    {
        float sc = func_00195688(model);
        V2PartData *h = model->data;
        rcbgModelDump(pos, (u8 *)h + h->off8, hdr->count, sc);
    }
    spring = (PSimSpring *)func_001A4A38();
    tbl = D_0056DA98;

    p = (PSimPrimHdr *)rcbgModelGetPrimHeader(model, 0);
    while (p->type != -1) {
        if (p->type < 4) {
            n_edges += p->count * 3;
        } else {
            n_edges += p->count * 4;
        }
        p = (PSimPrimHdr *)((u8 *)p + (tbl.b[p->type] * p->count + 0x10));
    }

    edges = (PSimEdge *)_rcAlloc(n_edges * 8, D_0056DA88, 0x7E);
    dst = edges;
    p = (PSimPrimHdr *)rcbgModelGetPrimHeader(model, 0);
    while (p->type != -1) {
        u8 *q = (u8 *)p + 0x10;
        if (p->type < 4) {
            for (i = 0; i < p->count; i++) {
                dst->a = *(u16 *)(q + 0xC);
                dst->b = *(u16 *)(q + 0xE);
                dst++;
                dst->a = *(u16 *)(q + 0xE);
                dst->b = *(u16 *)(q + 0x10);
                dst++;
                dst->a = *(u16 *)(q + 0x10);
                dst->b = *(u16 *)(q + 0xC);
                dst++;
                q += tbl.b[p->type];
            }
        } else {
            for (i = 0; i < p->count; i++) {
                dst->a = *(u16 *)(q + 0x10);
                dst->b = *(u16 *)(q + 0x12);
                dst++;
                dst->a = *(u16 *)(q + 0x12);
                dst->b = *(u16 *)(q + 0x16);
                dst++;
                dst->a = *(u16 *)(q + 0x16);
                dst->b = *(u16 *)(q + 0x14);
                dst++;
                dst->a = *(u16 *)(q + 0x14);
                dst->b = *(u16 *)(q + 0x10);
                dst++;
                q += tbl.b[p->type];
            }
        }
        p = (PSimPrimHdr *)q;
    }

    dup = (s32 *)_rcAlloc(n_edges * 4, D_0056DA88, 0xAD);
    func_002EF0D0(dup, 0, n_edges * 4);
    for (i = 0; i < n_edges - 1; i++) {
        for (j = i + 1; j < n_edges; j++) {
            if ((edges[j].a == edges[i].a || edges[j].a == edges[i].b) &&
                (edges[j].b == edges[i].a || edges[j].b == edges[i].b)) {
                dup[j] = 1;
                break;
            }
        }
    }

    n_unique = 0;
    for (i = 0; i < n_edges; i++) {
        if (dup[i] == 0) {
            n_unique++;
        }
    }

    _psim_spring_alloc(spring, n_unique);
    pos = o->particles->p18;
    dst = spring->idx;
    sp_len = spring->len;
    for (i = 0; i < n_edges; i++) {
        if (dup[i] == 0) {
            register int a __asm__("$3") = edges[i].a; /* DEBT(REG): use v1 for the first endpoint index when building the spring */
            int b = edges[i].b;
            register Vec4 *pa __asm__("$4") = &pos[a]; /* DEBT(REG): feed the first spring endpoint to VU0 through a0 */
            register Vec4 *pb __asm__("$2") = &pos[b]; /* DEBT(REG): feed the second spring endpoint to VU0 through v0 */
            dst->a = a;
            dst->b = b;
            VU0_LQC2_INPUTS(31, pa, pb, pa);
            VU0_LQC2(30, 0, pb);
            VU0_OP("vsub.xyz $vf31, $vf31, $vf30");
            VU0_SQC2(31, 0, &diff);
            *sp_len = rcVec3fLength(&diff);
            dst++;
            sp_len++;
        }
    }

    if (dup != 0) {
        func_0018FC10(dup);
    }
    if (edges != 0) {
        func_0018FC10(edges);
    }
    rcfxParticleAddForce(o->particles, spring);
    rcfxParticleResetForce(o->particles);
}

void rcbgPSimCreateFromOMD(R2ObjA8 *o, int n, float f) {
    S2Vt *t = rcbgModelNew();

    rcbgModelCreateFromOMD(t, n);
    rcbgModelSetScale(t, f);
    func_00197E10(o, t);
}

void func_00198318(void *a) {
    Q3Link *n = a;

    if (n->link14 != 0) {
        n->link14->link14 = 0;
    }
}

#include "vu0.h"

extern void _nail_set_count(void *, int) __asm__("func_001A4F20");

void rcbgPSimAddNail(R2ObjA8 *arg0, int which, s32 *indices, int count)
{
    u8 *o = (u8 *)arg0;
    u8 *nail;
    float center[4];
    u32 pos;
    register int i __asm__("$5"); /* DEBT(REG): reuse a1 for the centroid loop index */
    int j;
    float inv;
    int kinv;

    nail = (u8 *)rcfxNailNew();
    pos = *(u32 *)(*(u8 **)(o + 0x18) + 0x18);
    center[0] = center[1] = center[2] = center[3] = 0.0f;
    for (i = 0; i < count; i++) {
        u32 p = (indices[i] << 4) + pos;
        VU0_LQC2(31, 0, center);
        VU0_LQC2(30, 0, p);
        VU0_OP("vadd.xyz $vf31, $vf31, $vf30");
        VU0_SQC2(31, 0, center);
    }
    inv = 1.0f / (float)count;
    MIPS_MFC1(kinv, inv);
    VU0_LQC2(31, 0, center);
    VU0_QMTC2_NI(30, kinv);
    VU0_OP("vmulx.xyz $vf31, $vf31, $vf30x");
    VU0_SQC2(31, 0, center);

    _nail_set_count(nail, count);
    {
        R2Vec4 *dst = *(R2Vec4 **)(nail + 0x24);
        for (j = 0; j < count; j++) {
            u32 p = (indices[j] << 4) + pos;
            float *c = center;
            VU0_LQC2(31, 0, p);
            VU0_LQC2(30, 0, c);
            VU0_OP("vsub.xyz $vf31, $vf31, $vf30");
            VU0_SQC2(31, 0, p);
            {
                register u32 p2 __asm__("$3") = (indices[j] << 4) + pos; /* DEBT(REG): reload the translated vertex through v1 */
                VU0_LQC2(31, 0, p2);
                VU0_SQC2(31, 0, &dst[j]);
            }
        }
    }
    func_002EEF1C(*(void **)(nail + 0x20), indices, count * 4);
    if (which != 0) {
        *(void **)(nail + 0x34) = o + 0x60;
    } else {
        *(void **)(nail + 0x34) = o + 0x20;
    }
    func_002DD128(*(void **)(nail + 0x34));
    {
        float *m = *(float **)(nail + 0x34);
        m[12] = center[0];
        m[13] = center[1];
        m[14] = center[2];
    }
    rcfxParticleAddForce(*(void **)(o + 0x18), nail);
}

void rcbgPSimAddDamp(R2ObjA8 *o, float f) {
    R2F1C *p = rcfxDampNew();

    p->f1C = f;
    rcfxParticleAddForce(o->particles, p);
}

extern char D_0056DAA0[];
extern char D_0056DAD0[];

void rcbgPSimAddGravity(R2ObjA8 *o, float *g)
{
    void *p;
    register u8 *dst;

    func_0018F5E8(D_0056DAA0, o, (double)g[0], (double)g[1], (double)g[2]);
    g[0] = 0.0f;
    g[1] = 1.0f;
    g[2] = -0.1f;
    g[3] = 0.0f;
    func_0018F5E8(D_0056DAD0, (double)g[0], (double)g[1], (double)g[2]);
    p = rcfxGravityNew();
    dst = (u8 *)p + 0x20;
    VU0_LQC2(31, 0, g);
    VU0_SQC2(31, 0, dst);
    rcfxParticleAddForce(o->particles, p);
}

void rcbgPSimAddWind(R2ObjA8 *o, const Vec4 *direction, const Vec4 *variation, float strength) {
    void *p = rcfxWindNew();

    rcfxWindCalc(p, direction, variation, strength);
    rcfxParticleAddForce(o->particles, p);
}

void func_00198690(R2ObjA8 *o) {
    S2Vt *part;
    V2PartData *d;
    float f;

    if (o->flags & 1) {
        rcfxParticleSetTime(o->particles, o->time);
        o->time += 0.5f;
    }
    part = o->model;
    f = func_00195688(part);
    d = part->data;
    rcbgModelFToS0((u8 *)d + d->off8, o->particles->p18, d->count, f);
    if (o->model->update != 0) {
        o->model->update(o->model);
    }
}

void func_00198730(R2ObjA8 *o) {
    if (o->model->draw != 0) {
        o->model->draw(o->model);
    }
}

void func_00198760(void *p, int which, float *v) {
    R2ObjA8 *o = p;
    int done = 0;

    if (which == 0) {
        o->anchors[0][3][0] = v[0];
        o->anchors[0][3][1] = v[1];
        o->anchors[0][3][2] = v[2];
        if (o->anchorSet[0] == 0) {
            if (o->pendingAnchors != 0) {
                o->pendingAnchors--;
                done = o->pendingAnchors == 0;
            }
            o->anchorSet[0] = 1;
        }
    } else {
        o->anchors[1][3][0] = v[0];
        o->anchors[1][3][1] = v[1];
        o->anchors[1][3][2] = v[2];
        if (o->anchorSet[1] == 0) {
            if (o->pendingAnchors != 0) {
                o->pendingAnchors--;
                done = o->pendingAnchors == 0;
            }
            o->anchorSet[1] = 1;
        }
    }
    if (done) {
        func_00198828(o);
    }
}

void func_00198800(R2ObjA8 *o, int which, void *dst) {
    if (which == 0) {
        func_002DD0B0(dst, o->anchors[0][3]);
    } else {
        func_002DD0B0(dst, o->anchors[1][3]);
    }
}

void func_00198820(R2ObjA8 *o, int v) {
    o->pendingAnchors = v;
}

void func_00198828(R2ObjA8 *o) {
    rcfxParticleResetForce(o->particles);
    o->flags |= 1;
}
