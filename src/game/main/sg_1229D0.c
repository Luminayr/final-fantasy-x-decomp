/* tu_040 0x1229d0-0x123844: low; ~Sg (config/tu_map.tsv) */
#include "common.h"
#include "ffx/q0.h"
#include "ffx/r0.h"
#include "ffx/u0.h"

u32 func_001229D0(u32 v)
{
    if (Sg_IdExistShade()) {
        return v >> 17;
    }
    return 0x4210;
}

u32 func_00122A00(Chr *chr)
{
    u32 v = chr->w830; /* DEBT(TYPE): w830 is read unsigned here */

    if (Sg_IdExistShade()) {
        return v >> 17;
    }
    return 0x4210;
}

s8 Sg_IdExistShade(void)
{
    return D_00580C50;
}

typedef struct MapEnt16 {
    u8 pad0[0xC];
    s32 wC;
} MapEnt16;

typedef struct Map22A40 {
    s32 base;
    s16 ver;
    s16 count;
    u8 pad08[0x10];
    s32 off18;
    MapEnt16 *off1C;
} Map22A40;

void func_00122A40(s32 a)
{
    Map22A40 *m = (Map22A40 *)a;
    s32 diff;
    int i;

    if (m == 0) {
        func_00120D18(0);
        return;
    }
    D_00580C50 = (m->ver >= 0x1203);
    diff = (s32)m - m->base;
    if (diff != 0) {
        MapEnt16 *p;

        i = 0;
        p = (MapEnt16 *)((s32)m->off1C + diff);
        m->base = diff;
        m->off18 += diff;
        m->off1C = p;
        for (; i < m->count; i++) {
            m->off1C[i].wC += diff;
        }
    }
    func_00120D18((s32)m);
}

void Sg_MapSetPtr(s32 a)
{
    func_00122A40(a);
}

s32 func_00122AD8(void)
{
    D_0030890C++;
    if (D_0030890C >= 4) {
        D_0030890C = 0;
    }
    return D_0030890C;
}

void func_00122B00(void)
{
    func_00120D18(0);
}

void func_00122B08(void)
{
    u8 *value0;
    u8 *value1;
    u8 *value2;
    u8 *value3;
    u8 *value4;
    u8 *value5;

    if (ffx_debugmode == 0)
    {
        func_0011AAB8(1);
        return;
    }
    value0 = func_001042C0(5);
    if (value0 != 0)
    {
        func_002F072C((s8 *) D_00580D18, (s8 *) value0);
    }
    value1 = func_001042C0(7);
    if (value1 != 0)
    {
        func_002F072C(D_00580D58, (s8 *) value1);
    }
    value2 = func_001042C0(6);
    if (value2 != 0)
    {
        func_002F072C((s8 *) D_00580C58, (s8 *) value2);
    }
    value3 = func_001042C0(8);
    if (value3 != 0)
    {
        func_002F072C(D_00580C98, (s8 *) value3);
    }
    value4 = func_001042C0(0xC);
    if (value4 != 0)
    {
        func_002F072C(D_00580D98, (s8 *) value4);
    }
    value5 = func_001042C0(0xD);
    if (value5 != 0)
    {
        func_002F072C(D_00580CD8, (s8 *) value5);
    }
    func_0011AAB8(1 - func_001042E8(9));
}

void func_00122BF0(void)
{
    func_00104248(5, D_00580D18[0].b);
    func_00104248(7, D_00580D18[1].b);
    func_00104248(6, D_00580C58[0].b);
    func_00104248(8, D_00580C58[1].b);
    func_00104248(0xC, D_00580D18[2].b);
    func_00104248(0xD, D_00580C58[2].b);
}

void func_00122C68(s32 a)
{
    D_00308910 = a;
    func_001041C8(14, a);
}

s32 func_00122C80(void)
{
    return D_00308910;
}

Rec64 *func_00122C90(s32 which)
{
    if (which != 0) {
        return &D_00580C58[D_00308910];
    }
    return &D_00580D18[D_00308910];
}

void func_00122CC8(const char *s, int on)
{
    if (on) {
        func_002F072C(D_00580C58[D_00308910].b, s);
    } else {
        func_002F072C(D_00580D18[D_00308910].b, s);
    }
    func_00122BF0();
}

void func_00122D30(s8 v)
{
    D_00580DE0 = v;
}

s8 func_00122D40(void)
{
    return D_00580DE0;
}

void func_00122D50(void) {
}

extern char D_00308100[];
extern s32 D_00308910;
extern char *D_00580DD8;
extern char *D_00580DDC;
extern char D_00569FD0[];
extern char D_00569FF8[];
extern char D_0056A018[];
extern char D_0056A040[];
extern char D_0056A058[];
extern char D_0056A070[];

void Sg_MapInit(void)
{
    char path0[0x40];
    char path1[0x40];
    char base[0x50];
    void *p;

    func_00122D50();
    yiReset();
    D_00308100[0] = 0;
    D_00580DD8 = (char *)D_00580D18[D_00308910].b;
    D_00580DDC = (char *)D_00580C58[D_00308910].b;
    switch (func_00122C80()) {
    case 1:
        if (D_00580DE0 != 0) {
            func_002F0008(D_00308100, D_00569FD0, D_00580DD8, D_00580DDC);
            func_002F072C(path0, D_00580DDC);
            func_002F072C(path1, D_00580DDC);
            path0[4] = 0;
            path1[6] = 0;
            func_002F0008(base, D_00569FF8, path0, path1);
        } else {
            func_002F0008(base, D_00569FD0, D_00580DD8, D_00580DDC);
        }
        break;
    case 0:
        func_002F0008(base, D_00569FF8, D_00580DD8, D_00580DDC);
        break;
    case 2:
        func_002F0008(base, D_0056A018, D_00580DD8, D_00580DDC);
        break;
    }
    func_002F0008(path0, D_0056A040, base);
    func_002F0008(path1, D_0056A058, base);
    yiMapSetup(path0, path1);
    p = 0;
    if (D_00308100[0] != 0) {
        func_002F0008(path0, D_0056A070, D_00308100);
        p = Sg_PcRead(path0);
    }
    if (p == 0) {
        func_002F0008(path0, D_0056A070, base);
        p = Sg_PcRead(path0);
    }
    func_00122A40(p);
    func_00122BF0();
}

void func_002DD900(void *out, void *a, void *b, int c);

int func_00122F78(Quad *out, void *a1, void *a2)
{
    s32 tmp[4];

    func_002DD900(tmp, a2, a1, 0);
    if (tmp[2] < 0) {
        return 1;
    }
    if (tmp[0] < 0x6600) {
        return 1;
    }
    if (tmp[0] > 0x9A00) {
        return 1;
    }
    if (tmp[1] < 0x7000) {
        return 1;
    }
    if (tmp[1] > 0x9000) {
        return 1;
    }
    tmp[3] = 0;
    *out = *(Quad *)tmp;
    return 0;
}

void func_00123010(void)
{
    D_00308914 = (D_00308914 + 1) & 1;
}

typedef struct {
    s32 r, g, b, a;
} IdRgba;

typedef union {
    u_long128 q;
    u32 w[4];
    s32 s[4];
    u64 d[2];
} PktQ;

extern s32 D_00580DE4;
extern Cmd16 *D_00580DE8;

typedef struct {
    u64 NLOOP : 15;
    u64 pad15 : 49;
    u64 regs;
} IdGifTag;

typedef struct {
    s16 idx[3];
    s16 pad6;
    s32 w8;
    u32 shade;
} IdTri;

typedef struct {
    s16 x, y, z, pad;
} IdVtx;

typedef struct {
    u8 pad0[8];
    s16 count;
    s16 padA;
    IdTri *tris;
} IdMapEnt;

void func_00123028(s32 a0, MapEnt16 *a1, float (*a2)[4], s32 a3, s32 a4)
{
    float v[3][4];
    s32 rgba[4];
    Cmd16 *giftag;
    IdTri *tri;
    s32 i;
    s32 count;
    Cmd16 *pkt = (Cmd16 *)a3;

    D_00580DE8 = pkt;
    D_00580DE4 = 1;
    *(u_long128 *)&D_00580DE8[D_00580DE4] = 0;
    D_00580DE8[D_00580DE4].q.raw = 0x1000000000000001ULL;
    D_00580DE8[D_00580DE4].id.d = 0x0000000000EEEEEEULL;
    D_00580DE4++;
    *(u_long128 *)&D_00580DE8[D_00580DE4] = 0;
    D_00580DE8[D_00580DE4].q.raw = 0x00000000000707FAULL;
    D_00580DE8[D_00580DE4].id.d = 0x0000000000000047ULL;
    D_00580DE4++;
    giftag = &D_00580DE8[D_00580DE4];
    D_00580DE8[D_00580DE4].q.raw = 0x6005C00000008000ULL;
    giftag->id.d = 0x0000000000414141ULL;
    D_00580DE4++;
    tri = ((IdMapEnt *)a1)->tris;
    rgba[3] = 0x80;
    v[2][3] = 1.0f;
    v[1][3] = 1.0f;
    v[0][3] = 1.0f;
    count = 0;
    for (i = 0; i < ((IdMapEnt *)a1)->count; i++, tri++) {
        {
            IdVtx *p = (IdVtx *)((tri->idx[0] << 3) + a0);
            float x = p->x;
            float y = p->y;
            float z = p->z;
            v[0][0] = x;
            v[0][1] = y;
            v[0][2] = z;
        }
        if (func_00122F78((Quad *)&D_00580DE8[D_00580DE4 + 1], v[0], a2) != 0) {
            continue;
        }
        {
            IdVtx *p = (IdVtx *)((tri->idx[1] << 3) + a0);
            float x = p->x;
            float y = p->y;
            float z = p->z;
            v[1][0] = x;
            v[1][1] = y;
            v[1][2] = z;
        }
        if (func_00122F78((Quad *)&D_00580DE8[D_00580DE4 + 3], v[1], a2) != 0) {
            continue;
        }
        {
            IdVtx *p = (IdVtx *)((tri->idx[2] << 3) + a0);
            float x = p->x;
            float y = p->y;
            float z = p->z;
            v[2][0] = x;
            v[2][1] = y;
            v[2][2] = z;
        }
        if (func_00122F78((Quad *)&D_00580DE8[D_00580DE4 + 5], v[2], a2) != 0) {
            continue;
        }
        {
            s32 col = func_001229D0(tri->shade);
            s32 idx = D_00580DE4;
            IdRgba *q = (IdRgba *)((idx << 4) + (u32)D_00580DE8);
            IdRgba *q2 = q + 2;
            IdRgba *q4 = q + 4;
            count++;
            q[0].r = q[0].g = q[0].b = (col << 3) & 0xF8;
            q[0].a = 0x80;
            q[2].r = q2->g = q2->b = (col >> 2) & 0xF8;
            q2->a = 0x80;
            q[4].r = q4->g = q4->b = (col >> 7) & 0xF8;
            q4->a = 0x80;
            D_00580DE4 = idx + 6;
        }
    }
    ((IdGifTag *)giftag)->NLOOP = count;
    ((PktQ *)D_00580DE8)[0].q = 0;
    ((PktQ *)D_00580DE8)[0].w[0] = (D_00580DE4 - 1) | 0x70000000;
}

void func_00123368(s32 a0, MapEnt16 *a1, float (*a2)[4], s32 a3, s32 a4)
{
    float v[3][4];
    s32 rgba[4];
    Cmd16 *giftag;
    IdTri *tri;
    s32 i;
    s32 count;
    Cmd16 *pkt = (Cmd16 *)a3;

    D_00308914 = 0;
    switch (D_0030890C) {
    case 1:
        break;
    case 2:
        D_00308914 = 1;
        break;
    case 3:
        if (Sg_IdExistShade() != 0) {
            func_00123028(a0, a1, a2, a3, a4);
            return;
        }
        break;
    }
    D_00580DE4 = 1;
    D_00580DE8 = pkt;
    *(u_long128 *)&D_00580DE8[D_00580DE4] = 0;
    D_00580DE8[D_00580DE4].q.raw = 0x1000000000000001ULL;
    D_00580DE8[D_00580DE4].id.d = 0x0000000000EEEEEEULL;
    D_00580DE4++;
    *(u_long128 *)&D_00580DE8[D_00580DE4] = 0;
    D_00580DE8[D_00580DE4].q.raw = 0x00000000000707FAULL;
    D_00580DE8[D_00580DE4].id.d = 0x0000000000000047ULL;
    D_00580DE4++;
    giftag = &D_00580DE8[D_00580DE4];
    D_00580DE8[D_00580DE4].q.raw = 0x4001C00000008000ULL;
    giftag->id.d = 0x0000000000004441ULL;
    D_00580DE4++;
    tri = ((IdMapEnt *)a1)->tris;
    rgba[3] = 0x80;
    v[2][3] = 1.0f;
    v[1][3] = 1.0f;
    v[0][3] = 1.0f;
    count = 0;
    for (i = 0; i < ((IdMapEnt *)a1)->count; i++, tri++) {
        {
            IdVtx *p = (IdVtx *)((tri->idx[0] << 3) + a0);
            float x = p->x;
            float y = p->y;
            float z = p->z;
            v[0][0] = x;
            v[0][1] = y;
            v[0][2] = z;
        }
        if (func_00122F78((Quad *)&D_00580DE8[D_00580DE4 + 1], v[0], a2) != 0) {
            continue;
        }
        {
            IdVtx *p = (IdVtx *)((tri->idx[1] << 3) + a0);
            float x = p->x;
            float y = p->y;
            float z = p->z;
            v[1][0] = x;
            v[1][1] = y;
            v[1][2] = z;
        }
        if (func_00122F78((Quad *)&D_00580DE8[D_00580DE4 + 2], v[1], a2) != 0) {
            continue;
        }
        {
            IdVtx *p = (IdVtx *)((tri->idx[2] << 3) + a0);
            float x = p->x;
            float y = p->y;
            float z = p->z;
            v[2][0] = x;
            v[2][1] = y;
            v[2][2] = z;
        }
        if (func_00122F78((Quad *)&D_00580DE8[D_00580DE4 + 3], v[2], a2) != 0) {
            continue;
        }
        {
            u32 c = (D_00308914 != 0) ? (tri->shade & 0x3F) : (i & 0x3F);
            PktQ *q = (PktQ *)((D_00580DE4 << 4) + (u32)D_00580DE8);
            q[0].s[0] = (c & 3) << 6;
            q[0].s[1] = (c << 4) & 0xC0;
            q[0].s[2] = (c >> 4) << 6;
            q[0].s[3] = 0x80;
            D_00580DE4 += 4;
            count++;
        }
    }
    ((IdGifTag *)giftag)->NLOOP = count;
    ((PktQ *)D_00580DE8)[0].q = 0;
    ((PktQ *)D_00580DE8)[0].w[0] = (D_00580DE4 - 1) | 0x70000000;
}

void func_00123368(s32 a0, MapEnt16 *a1, float (*a2)[4], s32 a3, s32 a4);

void Sg_IdDrawMain(void)
{
    s32 pkt = Sg_PacketGetPtr();
    Map22A40 *m = (Map22A40 *)Sg_IdGetPtr();
    s32 i;
    Blk64 *b2;
    Blk64 *b1;
    float m1[4][4];
    float m2[4][4];

    if (m != 0 && D_0030890C != 0) {
        i = 0;
        b2 = func_00106420();
        b1 = func_00106430();
        func_002EF0D0(m2, 0, sizeof(m2));
        func_002DD128(m2);
        m2[0][0] = m2[1][1] = m2[2][2] = func_002EC440(func_002EBF18(1.0, func_002ED038(func_00120CF8())));
        func_002DCE38(m1, b1, b2);
        func_002DCE38(m1, m1, m2);
        for (; i < m->count; i++) {
            func_00123368(m->off18, &m->off1C[i], m1, pkt, dmaGif);
            func_002F8660(0);
            func_002DBA28((void *)dmaGif, pkt);
            func_002DA610(0, 0);
        }
    }
}
