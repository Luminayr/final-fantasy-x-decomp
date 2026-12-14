/* tu_039 0x120cf8-0x1229d0: low; ~Ch (config/tu_map.tsv) */
#include "common.h"
#include "ffx/id_map.h"
#include "ffx/q0.h"
#include "ffx/r0.h"
#include "ffx/u0.h"
#include "ffx/v0.h"

float func_00120CF8(void)
{
    return D_00580B30;
}

GuideSrc *Sg_IdGetPtr(void)
{
    return D_00580B34;
}

extern s32 D_00580B28;
void func_00120D18(GuideSrc *map) {
    Chr *chr;

    D_00580B34 = map;
    if (map != 0) {
        GuideGrp *group = map->grp;
        D_00580B28 = group->ntri;
        D_00308900 = group->tri;
        D_00580B2C = map->vtx;
        D_00580B30 = map->scale / 10.0f;
    } else {
        D_00580B28 = 0;
        D_00308900 = 0;
        D_00580B2C = 0;
        D_00580B30 = 1.0f;
    }
    for (chr = D_00300664; chr != D_00300664 + D_00300668; chr++) {
        if (chr->active != 0) {
            chr->u828.s.h82E = -1;
        }
    }
}

void func_002DCE80(void *a, void *b, void *c);

void func_00120DE8(GuideVtx *v0, GuideVtx *v1, GuideVtx *v2, float *normal)
{
    float d1[4];
    float d2[4];
    float n[4];

    d1[0] = v1->x - v0->x;
    d1[1] = v1->y - v0->y;
    d1[2] = v1->z - v0->z;
    d2[0] = v2->x - v0->x;
    d2[1] = v2->y - v0->y;
    d2[2] = v2->z - v0->z;
    func_002DCE80(n, d2, d1);
    func_002DCEC8(normal, n);
}

int func_00120EB8(float *a, int i)
{
    GuideTri *t = D_00308900;
    GuideTri *e;
    int pad[2]; /* DEBT(PADDING): unused 16-byte frame slot in the original */

    if (t == 0) {
        return -1;
    }
    if (i == -1) {
        return -1;
    }
    e = &t[i];
    func_00120DE8(&D_00580B2C[e->v[0]], &D_00580B2C[e->v[1]], &D_00580B2C[e->v[2]], a);
    return 0;
}

float func_00120F28(float *a, int i)
{
    GuideTri *t = D_00308900;
    GuideTri *e;
    GuideVtx *p;
    float v[4];
    float n[4];

    if (t == 0) {
        return 0.0f;
    }
    if (i == -1) {
        return 0.0f;
    }
    e = &t[i];
    func_00120DE8(&D_00580B2C[e->v[0]], &D_00580B2C[e->v[1]], &D_00580B2C[e->v[2]], n);
    p = (GuideVtx *)(e->v[0] * sizeof(*p) + (u32)D_00580B2C);
    v[0] = p->x;
    v[1] = p->y;
    v[2] = p->z;
    return ((v[0] * n[0] + v[1] * n[1] + v[2] * n[2]) - (a[0] * n[0] + a[2] * n[2])) / n[1];
}

s32 func_00121038(float *pos)
{
    GuideTri *poly;
    GuideVtx *verts;
    s32 best;
    s32 last;
    s32 best_y;
    s32 i;
    GuideVtx *v[3];

    if (D_00308900 == 0) {
        return -1;
    }
    verts = D_00580B2C;
    poly = D_00308900;
    best = -1;
    last = -1;
    best_y = 0;
    for (i = 0; i < D_00580B28; i++, poly++) {
        v[0] = &verts[poly->v[0]];
        v[1] = &verts[poly->v[1]];
        v[2] = &verts[poly->v[2]];
        if ((float)(v[0]->z - v[1]->z) * pos[0] + (float)(v[1]->x - v[0]->x) * pos[2] + (float)(v[0]->x * v[1]->z) - (float)(v[1]->x * v[0]->z) > 0.0f) {
            continue;
        }
        if ((float)(v[1]->z - v[2]->z) * pos[0] + (float)(v[2]->x - v[1]->x) * pos[2] + (float)(v[1]->x * v[2]->z) - (float)(v[2]->x * v[1]->z) > 0.0f) {
            continue;
        }
        if ((float)(v[2]->z - v[0]->z) * pos[0] + (float)(v[0]->x - v[2]->x) * pos[2] + (float)(v[2]->x * v[0]->z) - (float)(v[0]->x * v[2]->z) > 0.0f) {
            continue;
        }
        last = i;
        {
            s32 y = (s32)func_00120F28(pos, last);
            if ((float)y < pos[1]) {
                continue;
            }
            if (best == -1 || y < best_y) {
                best_y = y;
                best = last;
            }
        }
    }
    if (best == -1) {
        if (last == -1) {
            return -1;
        }
        best = last;
    }
    poly = &D_00308900[best];
    v[0] = &verts[poly->v[0]];
    v[1] = &verts[poly->v[1]];
    v[2] = &verts[poly->v[2]];
    return best;
}

float func_001212E0(float x, float y, float z)
{
    float v[3];

    v[0] = x;
    v[1] = y;
    v[2] = z;
    return func_00121038(v) / D_00580B30;
}

int func_00121328(Chr *chr, int i)
{
    u32 v = D_00308900[i].surface & 0x7F;

again:
    switch (v) {
    case 1:
        return 1;
    case 2:
        if (chr == (Chr *)Sg_GetPlayer()) {
            return 0;
        }
        return 1;
    case 14:
        return chr == (Chr *)Sg_GetPlayer();
    case 13:
        return (u32)((u64)chr->flags >> 34) & 1;
    case 0x30: case 0x31: case 0x32: case 0x33:
    case 0x34: case 0x35: case 0x36: case 0x37:
    case 0x38: case 0x39: case 0x3A: case 0x3B:
    case 0x3C: case 0x3D: case 0x3E: case 0x3F:
        v = D_00580B38[v - 0x30];
        goto again;
    default:
        return 0;
    }
}

void func_00121418(float v)
{
    D_00308904 = v;
}

typedef struct ChrColView {
    u8 pad00[2];
    s8 b02;
    u8 pad03[0xD];
    float f10;
    float f14;
    float f18;
    u8 pad1C[0x4];
    float f20;
    float f24;
    float f28;
    u8 pad2C[0x14];
    float mapPosition[4];
    float displacement[4];
    float f60;
    float f64;
    float f68;
    u8 pad6C[0x14];
    float normal[4];
    float triangle[3][4];
    u8 padC0[0xA0];
    float f160;
    u8 pad164[0x14];
    float f178;
    u8 pad17C[0x10];
    s8 b18C;
    s8 b18D;
    u8 pad18E[0x12];
    union {
        s64 raw;
        struct {
            u32 pad0 : 5;
            u32 b5 : 1;
            u32 pad6 : 1;
            u32 b7 : 1;
            u32 b8 : 1;
            u32 b9 : 1;
            u32 pad10 : 4;
            u32 b14 : 1;
            u32 b15 : 1;
            u32 pad16 : 14;
            u32 b30 : 1;
        } bf;
    } flg;
    u8 pad1A8[0x348];
    float f4F0;
    float f4F4;
    u8 pad4F8[0x14];
    float f50C;
    u8 pad510[0x18];
    float f528;
    float f52C;
    u8 pad530[0x174];
    float f6A4;
    u8 pad6A8[0xC];
    float f6B4;
    u8 pad6B8[0x176];
    s16 triangleIndex;
    s32 surface;
    u8 pad834[0xC];
} ChrColView;

extern s32 D_00580B88;
extern GuideVtx *D_00580B8C;
extern GuideVtx *D_00580B90;
extern float D_00580B94;

s32 func_00121428(Chr *chr, float *pos, s32 idx)
{
    GuideVtx *v[3];
    float nrm[4];
    ChrColView *cv = (ChrColView *)chr;
    GuideTri *poly;
    GuideVtx *verts;
    s32 next_idx;
    GuideVtx *e0;
    GuideVtx *e1;
    s32 hit;

    if (idx == -1) {
        return 1;
    }
    poly = &D_00308900[idx];
    verts = D_00580B2C;
    next_idx = 0;
    e0 = 0;
    e1 = 0;
    v[0] = &verts[poly->v[0]];
    v[1] = &verts[poly->v[1]];
    v[2] = &verts[poly->v[2]];
    hit = 0;
    if ((float)(v[0]->z - v[1]->z) * pos[0] + (float)(v[1]->x - v[0]->x) * pos[2] + (float)(v[0]->x * v[1]->z) - (float)(v[1]->x * v[0]->z) > 0.0f) {
        next_idx = poly->neighbor[0];
        e0 = v[0];
        e1 = v[1];
        hit = 1;
    }
    if ((float)(v[1]->z - v[2]->z) * pos[0] + (float)(v[2]->x - v[1]->x) * pos[2] + (float)(v[1]->x * v[2]->z) - (float)(v[2]->x * v[1]->z) > 0.0f) {
        if (hit != 0) {
            if ((cv->mapPosition[2] - pos[2]) * (float)v[1]->x + (pos[0] - cv->mapPosition[0]) * (float)v[1]->z + cv->mapPosition[0] * pos[2] - pos[0] * cv->mapPosition[2] < 0.0f) {
                goto check_next;
            }
        }
        next_idx = poly->neighbor[1];
        e0 = v[1];
        e1 = v[2];
        hit = 2;
    }
    if ((float)(v[2]->z - v[0]->z) * pos[0] + (float)(v[0]->x - v[2]->x) * pos[2] + (float)(v[2]->x * v[0]->z) - (float)(v[0]->x * v[2]->z) > 0.0f) {
        switch (hit) {
        case 1:
            if ((cv->mapPosition[2] - pos[2]) * (float)v[0]->x + (pos[0] - cv->mapPosition[0]) * (float)v[0]->z + cv->mapPosition[0] * pos[2] - pos[0] * cv->mapPosition[2] > 0.0f) {
                goto check_next;
            }
        case 2:
            if ((cv->mapPosition[2] - pos[2]) * (float)v[2]->x + (pos[0] - cv->mapPosition[0]) * (float)v[2]->z + cv->mapPosition[0] * pos[2] - pos[0] * cv->mapPosition[2] < 0.0f) {
                goto check_next;
            }
            break;
        }
        e0 = v[2];
        e1 = v[0];
        next_idx = poly->neighbor[2];
    } else if (hit == 0) {
        cv->triangle[0][0] = (float)v[0]->x;
        cv->triangle[0][1] = (float)v[0]->y;
        cv->triangle[0][2] = (float)v[0]->z;
        cv->triangle[1][0] = (float)v[1]->x;
        cv->triangle[1][1] = (float)v[1]->y;
        cv->triangle[1][2] = (float)v[1]->z;
        cv->triangle[2][0] = (float)v[2]->x;
        cv->triangle[2][1] = (float)v[2]->y;
        cv->triangle[2][2] = (float)v[2]->z;
        cv->triangleIndex = idx;
        return 0;
    }
check_next:
    if (next_idx != -1 && func_00121328(chr, next_idx) != 0) {
        D_00580B8C = e0;
        D_00580B90 = e1;
        return 1;
    }
    if (D_00580B88 >= 11) {
        D_00580B8C = e0;
        D_00580B90 = e1;
        return 1;
    }
    if (next_idx == -1) {
        D_00580B8C = e0;
        D_00580B90 = e1;
        return 1;
    }
    func_00120EB8(nrm, next_idx);
    if (nrm[1] != 0.0f && func_00120F28(pos, next_idx) < cv->mapPosition[1] - D_00580B94) {
        D_00580B8C = e0;
        D_00580B90 = e1;
        return 1;
    }
    D_00580B88++;
    return func_00121428(chr, pos, next_idx);
}

void func_002DCE08(void *out, void *m, void *in);
void func_002DCF48(void *dst, void *src);

void func_001218B0(float *pos, float *out)
{
    float pad00[8]; /* DEBT(PADDING): unused 32-byte frame area in the original */
    float dir[4];
    float d[4];
    float n[4];
    float v[4];
    float w[4];
    float pad70[4]; /* DEBT(PADDING): unused 16-byte frame slot in the original */
    float m[4][4];
    float inv[4][4];
    float zero = 0.0f;
    GuideVtx *e0;
    GuideVtx *e1;

    e0 = D_00580B8C;
    e1 = D_00580B90;
    dir[0] = (float)(e1->x - e0->x);
    dir[2] = (float)(e1->z - e0->z);
    dir[1] = zero;
    d[0] = out[0] - pos[0];
    d[2] = out[2] - pos[2];
    d[1] = zero;
    func_002DCEC8(n, dir);
    func_002DD128(m);
    m[1][2] = zero;
    m[2][1] = zero;
    m[0][1] = zero;
    m[1][0] = zero;
    m[1][1] = 1.0f;
    m[2][2] = n[0];
    m[0][0] = n[0];
    m[2][0] = n[2];
    m[0][2] = -n[2];
    func_002DCE08(v, m, d);
    func_002DCF48(inv, m);
    v[2] = zero;
next:
    func_002DCE08(w, inv, v);
    if (-n[2] * w[0] + n[0] * w[2] > 0.0f) {
        v[2] -= 1.0f;
        goto next; /* DEBT(GOTO): a structured loop hoists the float constants out of it */
    }
    out[0] = pos[0] + w[0];
    out[2] = pos[2] + w[2];
}

s32 func_00121A58(Chr *chr)
{
    return chr->surface & 0x7F;
}

s32 Ch_IdGetMap(Chr *chr)
{
    s32 v = chr->surface & 0x7F;

    if (v >= 0x30 && v < 0x40) {
        return D_00580B38[v - 0x30];
    }
    return v;
}

s32 func_00121AA0(Chr *chr)
{
    return (chr->surface >> 15) & 0x3;
}

s32 func_00121AB0(Chr *chr)
{
    return (chr->surface >> 11) & 0x3;
}

s32 Ch_IdGetEncount(Chr *chr)
{
    return (chr->surface >> 7) & 0x3;
}

s32 func_00121AD0(Chr *chr)
{
    return (chr->surface >> 13) & 0x3;
}

u32 Ch_IdGetShade0(Chr *chr)
{
    u32 v = chr->surface;
    u16 c;

    if (Sg_IdExistShade()) {
        c = v >> 17;
    } else {
        c = 0x4210;
    }
    return c & 0x1F;
}

u32 Ch_IdGetShade1(Chr *chr)
{
    u32 v = chr->surface;
    s16 c;

    if (Sg_IdExistShade()) {
        c = v >> 17;
    } else {
        c = 0x4210;
    }
    return (c >> 5) & 0x1F;
}

u32 Ch_IdGetShade2(Chr *chr)
{
    u32 v = chr->surface;
    u16 c;

    if (Sg_IdExistShade()) {
        c = v >> 17;
    } else {
        c = 0x4210;
    }
    return c >> 10;
}

void func_00121B88(s32 i, s32 v)
{
    D_00580B38[i - 0x30] = v;
}

s32 func_00121BA8(s32 i)
{
    return D_00580B38[i - 0x30];
}

void func_00121BC8(void)
{
    s32 remaining;

    remaining = 0xF;
    do
    {
        remaining -= 1;
    } while (remaining >= 0);
}

void func_00121BF8(Chr *chr)
{
    chr->surface = 0xFFFE0000;
}

s32 func_00121C08(Chr *chr)
{
    return (chr->surface >> 9) & 0x3;
}

void Sg_IdSetEffectTableIndex(s8 v)
{
    D_00580BA0 = v;
}

void func_00121C28(s32 i, int vArg)
{
    u8 v = vArg;
    D_00580B98[i + D_00580BA0 * 4] = v;
}

int Ch_IdGetEffectTable(Chr *chr)
{
    if (chr->b192 == 2) {
        return (((int)(chr->flags >> 29) & 1) == 0) ? 9 : 8;
    }
    return D_00580B98[func_00121C08(chr) + D_00580BA0 * 4];
}

void func_00121CC0(void)
{
    int i;

    for (i = 19; i >= 0; i--) {
        D_00580B38[i] = 0;
    }
    for (i = 0; i < 4; i++) {
        D_00580B98[i] = 0;
        D_00580B98[i + 4] = 0;
    }
    Sg_IdSetEffectTableIndex(0);
}

void func_00121D20(Chr *chr)
{
    ChrColView *cv = (ChrColView *)chr;
    float pos[4];
    float scale;
    s32 flag;
    s16 saved_idx;
    s32 i;

    if (D_00308900 == 0) {
        cv->f10 += cv->displacement[0];
        cv->f18 += cv->displacement[2];
        cv->surface = 0xFFFE0000;
        cv->normal[0] = 0.0f;
        cv->normal[1] = -1.0f;
        cv->normal[2] = 0.0f;
        cv->f178 = 0.0f;
        return;
    }
    scale = D_00580B30;
    flag = 0;
    {
        float x = cv->f10 * scale;
        register float y __asm__("$f2") = cv->f14 * scale; /* DEBT(REG): keep scaled Y in f2 through the position stores */
        pos[0] = x;
        pos[1] = y;
        pos[2] = cv->f18 * scale;
        D_00580B94 = D_00308904 * scale;
        cv->mapPosition[0] = x;
        cv->mapPosition[1] = y;
        /* DEBT(ORDER): keep the three scaled coordinates live before storing Z. */
        __asm__ volatile("" : : "f"(x), "f"(y), "f"(pos[2]));
        cv->mapPosition[2] = pos[2];
    }
    if (func_001160B0() != 0 && cv->flg.bf.b9 != 0) {
        flag = 1;
        cv->triangleIndex = -1;
    }
    if (cv->triangleIndex == -1) {
        cv->triangleIndex = func_00121038(pos);
    }
    saved_idx = cv->triangleIndex;
    pos[0] += cv->displacement[0] * scale;
    pos[1] = 0.0f;
    pos[2] += cv->displacement[2] * scale;
    if (saved_idx == -1) {
        if (flag != 0) {
            cv->f10 += cv->displacement[0];
            cv->f18 += cv->displacement[2];
        } else {
            cv->f10 += cv->displacement[0] * 10.0f;
            cv->f18 += cv->displacement[2] * 10.0f;
        }
        return;
    }
    if (flag == 0) {
        for (i = 0; ; i++) {
            if (i >= 4) {
                return;
            }
            D_00580B88 = 0;
            if (func_00121428(chr, pos, cv->triangleIndex) == 0) {
                goto done;
            }
            if (func_001160B0() != 0 && cv->flg.bf.b9 != 0) {
                goto done;
            }
            if (cv->triangleIndex != -1) {
                func_001218B0(cv->mapPosition, pos);
            }
            cv->triangleIndex = saved_idx;
        }
    }
done:
    if (cv->triangleIndex != -1 && D_00308900 != 0) {
        cv->surface = D_00308900[cv->triangleIndex].surface;
    } else {
        cv->surface = 0xFFFE0000;
    }
    func_00120EB8(cv->normal, cv->triangleIndex);
    cv->f178 = func_00120F28(pos, cv->triangleIndex) / scale;
    cv->f10 = pos[0] / scale;
    cv->f18 = pos[2] / scale;
}

float func_00121FE8(float *a, float *b)
{
    float d[3];

    d[0] = b[0] - a[0];
    d[2] = b[2] - a[2];
    return sqrtf(d[0] * d[0] + d[2] * d[2]);
}

s32 func_00122050(Chr *chrA, Chr *chrB, float r, float d)
{
    ChrColView *a = (ChrColView *)chrA;
    ChrColView *b = (ChrColView *)chrB;
    s32 mode = 0;
    float w1 = 1.0f;
    float w0 = 1.0f;
    float pad00[4]; /* DEBT(PADDING): unused 16-byte frame slot in the original */
    float diff[4];
    register float p1 __asm__("$f12"); /* DEBT(REG): normalize both collision weights against the maximum in f12 */

    if (b->f50C < 0.0f) {
        w0 = 0.0f;
        if (a->f50C < 0.0f) {
            w0 = func_00121FE8(&a->f20, &a->f10);
            mode = 1;
            w1 = func_00121FE8(&b->f20, &b->f10);
            if (w0 == w1) {
                return 0;
            }
            p1 = (w0 < w1) ? w1 : w0;
            w0 /= p1;
            w1 /= p1;
        }
    } else {
        if (a->f50C < 0.0f) {
            w1 = 0.0f;
        } else {
            w0 = a->f50C;
            w1 = b->f50C;
            if (w0 == 0.0f && w1 == 0.0f) {
                w1 = 1.0f;
                w0 = 1.0f;
            }
        }
    }
    r -= d;
    diff[0] = a->f10 - b->f10;
    diff[1] = 0.0f;
    diff[2] = a->f18 - b->f18;
    func_002DCEC8(diff, diff);
    d = (w0 * r) / (w0 + w1);
    if (d < 0.0f) {
        return 0;
    }
    p1 = r - d;
    if (mode != 0) {
        if (d != 0.0f) {
            a->displacement[0] += diff[0] * d;
            a->displacement[2] += diff[2] * d;
            if (a->displacement[0] != 0.0f || a->displacement[2] != 0.0f) {
                a->flg.raw |= 0x20;
            }
        }
        if (p1 != 0.0f) {
            b->displacement[0] -= diff[0] * p1;
            b->displacement[2] -= diff[2] * p1;
            if (b->displacement[0] != 0.0f || b->displacement[2] != 0.0f) {
                b->flg.raw |= 0x20;
            }
        }
    } else {
        if (p1 != 0.0f) {
            a->displacement[0] += diff[0] * p1;
            a->displacement[2] += diff[2] * p1;
            if (a->displacement[0] != 0.0f || a->displacement[2] != 0.0f) {
                a->flg.raw |= 0x20;
            }
        }
        if (d != 0.0f) {
            b->displacement[0] -= diff[0] * d;
            b->displacement[2] -= diff[2] * d;
            if (b->displacement[0] != 0.0f || b->displacement[2] != 0.0f) {
                b->flg.raw |= 0x20;
            }
        }
    }
    return a->flg.bf.b5 | b->flg.bf.b5;
}

extern ChrColView *D_00580BA8[];

void func_00122380(s32 n)
{
    s32 i, j, k;
    ChrColView *tmp;

    for (i = 0; i < n; i++) {
        k = i;
        for (j = i; j < n; j++) {
            if (D_00580BA8[k]->f18 >= D_00580BA8[j]->f18) {
                k = j;
            }
        }
        tmp = D_00580BA8[i];
        D_00580BA8[i] = D_00580BA8[k];
        D_00580BA8[k] = tmp;
    }
}

void func_00122430(s32 a, s32 b)
{
    if (a == 0x1113) {
        D_00308908 = b;
    } else {
        func_002EA328(0);
    }
}

extern s32 D_00580C48;
s32 func_0014B838(s32 arg0, s32 arg1);

void func_00122450(void)
{
    ChrColView *c;
    s32 iter;
    s32 moved;
    s32 i;
    s32 j;

    for (c = (ChrColView *)D_00300664; c != (ChrColView *)D_00300664 + D_00300668; c++) {
        if (c->b02 != 0 && (c->b18C == 0 || c->b18D != 0)) {
            c->flg.raw &= ~0x4000ULL;
        }
    }
    iter = 0;
    do {
        D_00580C48 = 0;
        for (c = (ChrColView *)D_00300664; c != (ChrColView *)D_00300664 + D_00300668; c++) {
            if (c->b02 != 0 && (c->b18C == 0 || c->b18D != 0)) {
                if (c->flg.bf.b8 == 0) {
                    D_00580BA8[D_00580C48++] = c;
                }
                if (c->flg.bf.b7 != 0) {
                    c->f10 += c->displacement[0];
                    c->f14 += c->displacement[1];
                    c->f18 += c->displacement[2];
                } else {
                    func_00121D20((Chr *)c);
                    c->f14 += c->displacement[1];
                }
                {
                    float *v = c->displacement;
                    v[0] = v[1] = v[2] = 0.0f;
                }
                c->f4F4 = c->f4F0 * ((c->f60 + c->f68) * 0.5f);
                if (c->f528 != 0.0f) {
                    c->f52C = c->f14 - c->f528;
                } else {
                    c->f52C = c->f6B4;
                }
            }
        }
        func_00122380(D_00580C48);
        moved = 0;
        for (i = 0; i < D_00580C48; i++) {
            ChrColView *b;
            c = D_00580BA8[i];
            for (j = i + 1; j < D_00580C48 && (b = D_00580BA8[j], !(c->f18 + c->f4F4 * 2.0f < b->f18 - b->f4F4 * 2.0f)); j++) {
                float rsum;
                float dist;
                if (c->f10 + c->f4F4 * 2.0f < b->f10 - b->f4F4 * 2.0f) {
                    continue;
                }
                if (c->f10 - c->f4F4 * 2.0f > b->f10 + b->f4F4 * 2.0f) {
                    continue;
                }
                if (c->flg.bf.b30 != 0 && b->flg.bf.b30 != 0) {
                    if (c->f52C > b->f6A4 || c->f6A4 < b->f52C) {
                        continue;
                    }
                }
                rsum = c->f4F4 + b->f4F4;
                dist = func_00121FE8(&c->f10, &b->f10);
                if (rsum <= dist) {
                    continue;
                }
                moved += func_00122050((Chr *)c, (Chr *)b, rsum, dist);
                if (c->flg.bf.b9 != 0 && c->f160 != 0.0f) {
                    b->flg.raw |= 0x4000;
                }
                if (b->flg.bf.b9 != 0 && b->f160 != 0.0f) {
                    c->flg.raw |= 0x4000;
                }
            }
        }
        iter++;
    } while (moved != 0 && iter < 2);
    for (c = (ChrColView *)D_00300664; c != (ChrColView *)D_00300664 + D_00300668; c++) {
        if (c->b02 != 0 && (c->b18C == 0 || c->b18D != 0)) {
            if ((c->flg.raw & 0xC000) == 0x4000) {
                func_0014B838((s32)(Chr *)c, 2);
            }
            c->flg.bf.b15 = c->flg.bf.b14;
        }
    }
}
