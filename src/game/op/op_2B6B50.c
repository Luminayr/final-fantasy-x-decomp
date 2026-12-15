/* tu_331 0x2b6b50-0x2cec08: medium; ~op (config/tu_map.tsv) */
/* DEBT(NAME): module and names guessed: misc wrappers (see w10.h). */
#include "common.h"
#include "ffx/dma_channel.h"
#include "ffx/gs_env.h"
#include "ffx/model_draw.h"
#include "ffx/oef2.h"
#include "vu0.h"
#include "ffx/q7.h"
#include "ffx/w10.h"
#include "ffx/r7.h"

extern s32 D_004F4140[];

/* Resolve the two optional table overrides independently. The point
 * pointer is read before the packet cursor is aligned. */
#define OP_MD_RESOLVE_GEOMETRY(req, model, pointsArg) { \
    void *vp; \
    void *np; \
    if ((pointsArg) == 0) { \
        s32 offset = (model)->va; \
        vp = (u8 *)(model) + offset; \
    } else { \
        vp = (pointsArg); \
    } \
    np = (req)->geometry.tables.normals; \
    if (np == 0) { \
        np = (u8 *)(model) + (model)->na; \
    } \
    (req)->geometry.tables.points = vp; \
    (req)->geometry.tables.normals = np; \
}

s32 op_md_size_get(void *model)
{
    OmdH *hdr = model;
    OmdPrimH *group = hdr->prim;

    while (1) {
        s32 size;
        s32 type;
        s32 count;
        s32 bytes;

        switch (group->ptype & 0xF0) {
        case 0x10:
        case 0x20:
            return 0;
        case 0xF0:
            group++;
            size = (u8 *)group - (u8 *)hdr;
            size += hdr->vc * 6;
            size += hdr->nc * 6;
            return (size + 0xF) & 0x7FFFFFF0;
        }
        type = (u8)group->ptype & 7;
        count = group->pc;
        type = D_004F4140[type];
        bytes = type * count;
        group = (OmdPrimH *)(bytes + (u8 *)group);
        group++;
    }
}

extern char D_00575CC8[];
extern void func_00120108(char *fmt, ...);
extern void func_002EA328(s32 status) __attribute__((noreturn));

void op_md_copy(u_long128 *src, u_long128 *dst)
{
    s32 n = op_md_size_get(src);
    u_long128 *s;
    u_long128 *d;

    if (n == 0)
    {
        func_00120108(D_00575CC8);
        func_002EA328(1);
    }
    s = src;
    d = dst;
    n /= 16;
    while (n > 0)
    {
        *d++ = *s++;
        n--;
    }
}

/* DEBT(FAKE): tex0 split via a real-instruction asm. Every C form of the TBP/CBP
 * extraction either truncates the u64 (dsll32/dsra32 or andi 0xffff) before the
 * s16 subtraction or ties tbp to a1; the target does andi/dsrl32/andi straight on a1. */
void op_md_tex0_change_limit(OmdH *a, u64 tex0, s32 c, s32 e)
{
    u16 lo = c;
    u16 hi = e;
    OmdPrimH *p;
    OmdPrimH *start;
    int tbp;
    int cbp;
    s16 d;
    s16 tmin;
    s16 cmin;
    u8 flag;
    u8 flag2;
    s32 k;
    s32 n;

    __asm__ volatile("andi %0,%2,0x3fff\n\tdsrl32 %1,%2,5\n\tandi %1,%1,0x3fff"
                     : "=&r"(tbp), "=&r"(cbp) : "r"(tex0));
    p = a->prim;
    start = p;
    cmin = 0x3FFF;
    tmin = 0x3FFF;
    while (1) {
        flag = (u8)p->ptype;
        switch (p->ptype) {
        case -1:
            goto done1;
        }
        if (flag & 2) {
            d = p->tex0.halves[0] & 0x3FFF;
            d -= tbp;
            if (d < tmin) {
                tmin = d;
            }
            d = (p->tex0.words[1] >> 5) & 0x3FFF;
            d -= cbp;
            if (d < cmin) {
                cmin = d;
            }
        }
        k = D_004F4140[flag & 7];
        n = p->pc;
        p = (OmdPrimH *)(k * n + (u8 *)p);
        p++;
    }

done1:
    p = start;
    while (1) {
        flag2 = (u8)p->ptype;
        switch (p->ptype) {
        case -1:
            return;
        }
        if (flag2 & 2) {
            d = p->tex0.halves[0] & 0x3FFF;
            if (d >= lo && d <= hi) {
                d = d - tmin;
                if (d < 0) {
                    d = 0;
                }
                p->tex0.words[0] = (p->tex0.words[0] & 0xFFFFC000) | d;
                d = (p->tex0.words[1] >> 5) & 0x3FFF;
                d = d - cmin;
                if (d < 0) {
                    d = 0;
                }
                p->tex0.words[1] = (p->tex0.words[1] & 0xFFF8001F) | (d << 5);
            }
        }
        k = D_004F4140[flag2 & 7];
        n = p->pc;
        p = (OmdPrimH *)(k * n + (u8 *)p);
        p++;
    }
}

void op_md_tex0_change(OmdH *a, u64 b) {
    op_md_tex0_change_limit(a, b, 0, 0x4000);
}

/* DEBT(FAKE): preserve both u16 extensions before masking the two TEX0 addresses. */
void func_002B6E20(OmdH *a0, u16 a1, u16 a2) {
    register u32 _a1 __asm__("$5") = a1; /* DEBT(REG): keep the extended texture base in a1 */
    register u32 _a2 __asm__("$6") = a2; /* DEBT(REG): keep the extended palette base in a2 */
    register u64 t0 __asm__("$2"); /* DEBT(REG): mask TBP into v0 before the palette shift */
    register u64 t1 __asm__("$3"); /* DEBT(REG): shift CBP in v1 without clobbering a2 */
    register u64 res __asm__("$7"); /* DEBT(REG): stage TEX0 in a3 before moving it to a1 */
    t0 = _a1 & 0x3FFF;
    __asm__ volatile("" : "+r"(_a1), "+r"(_a2), "+r"(t0)); /* DEBT(ORDER): prevent folding the halfword extensions into the address masks */
    t1 = _a2 & 0x3FFF;
    res = t0 | (t1 << 37);
    __asm__ volatile("" : "+r"(res)); /* DEBT(ORDER): finish packing before the tail call argument moves */
    op_md_tex0_change(a0, res);
}

/* DEBT(FAKE): preserve both u16 extensions before masking the two TEX0 addresses. */
void func_002B6E40(OmdH *a0, u16 a1, u16 a2, u16 a3, u16 a4) {
    register u32 _a1 __asm__("$5") = a1; /* DEBT(REG): keep the extended texture base in a1 */
    register u32 _a2 __asm__("$6") = a2; /* DEBT(REG): keep the extended palette base in a2 */
    register u64 t0 __asm__("$2"); /* DEBT(REG): mask TBP into v0 before the palette shift */
    register u64 t1 __asm__("$3"); /* DEBT(REG): shift CBP in v1 without clobbering a2 */
    register u64 res __asm__("$9"); /* DEBT(REG): stage TEX0 in t1 before moving it to a1 */
    __asm__ volatile("" : "+r"(_a1), "+r"(_a2)); /* DEBT(ORDER): prevent folding the halfword extensions into the address masks */
    t0 = _a1 & 0x3FFF;
    __asm__ volatile("" : "+r"(_a2), "+r"(t0)); /* DEBT(ORDER): mask the texture base before the palette base */
    t1 = _a2 & 0x3FFF;
    res = t0 | (t1 << 37);
    __asm__ volatile("" : "+r"(res)); /* DEBT(ORDER): finish packing before the tail call argument moves */
    op_md_tex0_change_limit(a0, res, a3, a4);
}

void op_md_tex0_reset(void *p, u64 v)
{
    OmdPrimH *q = ((OmdH *)p)->prim;

    while (1) {
        register u8 flags __asm__("$4"); /* DEBT(REG): keep the type in a0 across the TEX0 stores */
        u32 hi;
        if (q->ptype == -1) {
            return;
        }
        flags = (u8)q->ptype;
        /* DEBT(FAKE): reproduce the in-loop split and stores. EE GCC hoists both halves in C. */
        __asm__ volatile("dsrl32 %0, %1, 0\n\tsw %1, 0x8(%2)\n\tsw %0, 0xC(%2)"
                         : "=&r"(hi) : "r"(v), "r"(q) : "memory");
        q = (OmdPrimH *)(D_004F4140[flags & 7] * q->pc + (u8 *)q) + 1;
    }
}

void func_002B6EC8(void *arg0, u16 arg1, u16 arg2, u16 arg3, u16 arg4)
{
    register u32 word __asm__("$2"); /* DEBT(REG): reuse v0 for both TEX0 loads and masked stores */
    u32 type;
    OmdPrimH *group;
    u32 s2 = arg2 << 5;
    u32 s4 = arg4 << 5;

    group = ((OmdH *)arg0)->prim;
    while (1) {
        if (group->ptype == -1) {
            return;
        }
        type = (u8)group->ptype & 7;
        if (type & 2) {
            word = group->tex0.words[0];
            if ((word & 0x3FFF) == arg1) {
                group->tex0.words[0] = (word & 0xFFFFC000) | arg3;
            }
            word = group->tex0.words[1];
            if ((word & 0x7FFE0) == s2) {
                group->tex0.words[1] = (word & 0xFFF8001F) | s4;
            }
        }
        group = (OmdPrimH *)((u8 *)group + D_004F4140[type] * group->pc) + 1;
    }
}

s32 op_md_packet_size_check(OmdH *model, u8 *packet, int count) {
    return 0;
}

void func_002B7128(MdcTriangle *triangle, MdcVertexNormals *work);

s32 op_md_vn_index(OmdH *model, MdcNormalIndex *out, MdcVertexNormals *work)
{
    int i;
    MdcTriangleGroup *group;
    MdcTriangle *triangle;
    u16 *dst;
    u16 *src;
    s16 n;

    model->vna = (u8 *)out - (u8 *)model;
    model->flag |= 8;
    src = (u16 *)work;
    for (i = 0; i < model->vc; i++, src += sizeof(*work) / sizeof(*src)) {
        *src = 0;
    }
    group = mdcTriangleGroups(model);
    while (group->type != -1) {
        triangle = group->triangles;
        for (i = 0; i < group->count; i++, triangle++) {
            func_002B7128(triangle, work);
        }
        group = (MdcTriangleGroup *)triangle;
    }
    dst = &out->normalCount;
    *dst = model->nc;
    dst = out->lists;
    for (i = 0; i < model->vc; i++) {
        src = (u16 *)(i * (int)sizeof(*work) + (u32)work);
        n = *src++;
        *dst++ = n;
        for (; n > 0; n--) {
            *dst++ = *src++;
        }
    }
    return ((s32)dst + 0xF) & 0xFFFFFF0;
}

void func_002B7128(MdcTriangle *triangle, MdcVertexNormals *work)
{
    MdcVertexNormals *list;
    s16 n;
    s16 *p;
    int i;

    /* Keep the first occurrence of each normal for this vertex. Unrolling
     * the three corners keeps their vertex and normal offsets constant. */
#define ADD_NORMAL(corner) \
    i = 0; \
    list = &work[(u16)triangle->vertex[corner]]; \
    n = list->count; \
    p = list->indices; \
    for (; i < n; i++, p++) { \
        if (*p == triangle->normal[corner]) goto next##corner; \
    } \
    *p = triangle->normal[corner]; \
    list->count = n + 1; \
next##corner:
    ADD_NORMAL(0);
    ADD_NORMAL(1);
    ADD_NORMAL(2);
#undef ADD_NORMAL
}

void func_002B7208(u8 *a0, u8 *a1, u32 *a2)
{
    float col[4] __attribute__((aligned(16)));
    register u32 one;
    u32 t;
    u32 k;
    u32 res;

    Sg_LightGetDir(0, a1);
    Sg_LightGetDir(1, a1 + 0x10);
    Sg_LightGetDir(2, a1 + 0x20);
    MMI_SQ_ZERO(0x30, a1);
    one = 0x3F800000;
    VU0_LQC2(28, 0x0, a1);
    VU0_LQC2(29, 0x10, a1);
    VU0_LQC2(30, 0x20, a1);
    VU0_OP("vsub.xyzw $vf28, $vf0, $vf28");
    VU0_OP("vsub.xyzw $vf29, $vf0, $vf29");
    VU0_OP("vsub.xyzw $vf30, $vf0, $vf30");
    VU0_OP("vmove.w $vf28, $vf0");
    VU0_OP("vmove.w $vf29, $vf0");
    VU0_OP("vmove.w $vf30, $vf0");
    VU0_SQC2(28, 0x0, a1);
    VU0_SQC2(29, 0x10, a1);
    VU0_SQC2(30, 0x20, a1);
    *(u32 *)(a1 + 0x0C) = one;
    *(u32 *)(a1 + 0x1C) = one;
    __asm__ volatile("" : : : "memory");
    *(u32 *)(a1 + 0x2C) = one;
    Sg_LightGetColor(0, a0);
    Sg_LightGetColor(1, a0 + 0x10);
    Sg_LightGetColor(2, a0 + 0x20);
    MMI_SQ_ZERO(0x30, a0);
    Sg_LightGetColor(3, col);
    __asm__ volatile("" : : "r"(0x70003F00));
    t = 0xFFFFFFFF;
    MMI_OP2Z("pextlb", t, t);
    MMI_OP2Z("pextlh", t, t);
    VU0_QMTC2_NI(30, t);
    VU0_OP("vitof0.xyzw $vf30, $vf30");
    k = 0x43800000;
    VU0_QMTC2_NI(29, k);
    VU0_LQC2(31, 0, col);
    VU0_OP("vmulx.xyzw $vf31, $vf31, $vf29x");
    VU0_OP("vmini.xyzw $vf31, $vf31, $vf30");
    VU0_OP("vftoi0.xyzw $vf31, $vf31");
    VU0_QMFC2_NI(t, 31);
    MMI_OP2Z("ppach", t, t);
    MMI_OP2Z("ppacb", res, t);
    *a2 = res;
}

/* ambient light colour packed to RGBA8 */
u32 func_002B7320(void)
{
    float col[4] __attribute__((aligned(16)));
    u32 t;
    u32 k;
    u32 res;

    Sg_LightGetColor(3, col);
    __asm__ volatile("" : : "r"(0x70003F00)); /* DEBT(FAKE): the original loads the scratchpad base here and never uses it */
    t = 0xFFFFFFFF;
    MMI_OP2Z("pextlb", t, t);
    MMI_OP2Z("pextlh", t, t);
    VU0_QMTC2_NI(30, t);
    VU0_OP("vitof0.xyzw $vf30, $vf30");
    k = 0x43800000;
    VU0_QMTC2_NI(29, k);
    VU0_LQC2(31, 0, col);
    VU0_OP("vsub.w $vf31, $vf0, $vf0");
    VU0_OP("vmulx.xyzw $vf31, $vf31, $vf29x");
    VU0_OP("vmini.xyzw $vf31, $vf31, $vf30");
    VU0_OP("vftoi0.xyzw $vf31, $vf31");
    VU0_QMFC2_NI(t, 31);
    MMI_OP2Z("ppach", t, t);
    MMI_OP2Z("ppacb", res, t);
    return res;
}

void *func_002B7388(W10PackedResource *resource, int index)
{
    u32 entryAddress;
    s32 value;

    entryAddress = resource->entries;
    if (entryAddress > 0xFFFFF)
    {
        entryAddress += index * sizeof(W10PackedResourceEntry);
        /* DEBT(CAST): packed resources store target addresses as 32-bit words. */
        value = ((W10PackedResourceEntry *)entryAddress)->value;
        if (value == (s32)resource)
        {
            value = 0;
        }
        return (void *)value;
    }

    entryAddress += index * sizeof(W10PackedResourceEntry);
    /* DEBT(CAST): unresolved table and target words are relative to this resource. */
    entryAddress += (u32)resource;
    value = ((W10PackedResourceEntry *)entryAddress)->value;
    if (value == 0)
    {
        return 0;
    }
    return (void *)(value + (s32)resource);
}

INCLUDE_HASM("game/op/op_2B6B50", func_002B73D8);

extern float D_004F4304;
extern float D_004F4310[4];
extern float D_004F4324;
extern float D_004F4330[4];
extern float D_004F4344;
extern float D_004F4350[4];
extern float D_004F4364;
extern float D_004F4370[4];
extern float D_007641B0[16];
extern u8 D_00764230[];
extern u_long128 D_004F4250[];
extern u8 D_004F4210[];
double _b7590_cos(double) __asm__("func_002E8278");
double _b7590_sin(double) __asm__("func_002E7B28");
void func_002DD900(void *, void *, void *, int);
void _b7590_func_002B2A80(void *, int, int, int) __asm__("func_002B2A80");
void _b7590_func_002DCF48(volatile u_long128 *dst, const volatile u_long128 *src) __asm__("func_002DCF48");

#define B7590_RAD(a) ((a) * 3.1415920257568359375f * 0.00048828125f)

void func_002B7590(void *model, void *matrix, void *local, void *transform, void *packet)
{
    u8 pad[0x80]; /* DEBT(FAKE): unused 0x80 bytes of frame below the request block */
    OpMdDrawBlock block;
    float *m;
    u8 *q;
    u_long128 *src;
    int i;
    float r;
    /* m is deliberately reused for the matrix and then the packet, as the original does (one register, $s2) */
    float *v0 = D_004F4310;
    float *v1 = D_004F4330;
    float *v3;
    float *v2;

    v2 = D_004F4350;
    v3 = D_004F4370;
    m = D_007641B0;

    v0[0] = _b7590_cos(B7590_RAD(D_004F4304)) * 40.0;
    v0[1] = 0.0f;
    v0[2] = _b7590_sin(B7590_RAD(D_004F4304)) * 40.0;
    v1[0] = 0.0f;
    v1[1] = _b7590_cos(B7590_RAD(D_004F4324)) * 40.0;
    v1[2] = _b7590_sin(B7590_RAD(D_004F4324)) * 40.0;
    v2[0] = _b7590_cos(B7590_RAD(D_004F4344)) * 0.0;
    v2[1] = _b7590_cos(B7590_RAD(D_004F4344)) * 40.0;
    r = _b7590_sin(B7590_RAD(D_004F4344)) * 40.0;
    v2[2] = r;
    v3[0] = _b7590_cos(B7590_RAD(D_004F4364)) * 50.0;
    v3[1] = _b7590_sin(B7590_RAD(D_004F4364)) * 80.0;
    r = _b7590_sin(B7590_RAD(D_004F4364)) * 80.0;
    v3[2] = r;

    m[0] = -v0[0];
    m[1] = -v0[1];
    m[2] = -v0[2];
    m[3] = 1.0f;
    m[4] = -v1[0];
    m[5] = -v1[1];
    m[6] = -v1[2];
    m[7] = 1.0f;
    m[8] = -v2[0];
    m[9] = -v2[1];
    m[10] = -v2[2];
    m[11] = 1.0f;
    m[12] = -v3[0];
    m[13] = -v3[1];
    m[14] = -v3[2];
    m[15] = 1.0f;
    m = (float *)D_00764230;
    *(u64 *)((u8 *)m + 0x10) = 0x3003400000008004ULL;
    *(u64 *)((u8 *)m + 0x18) = 0x441;
    q = (u8 *)m + 0x20;
    func_002DD900((u8 *)m + 0x30, transform, v0, 0);
    func_002DD900((u8 *)m + 0x60, transform, v1, 0);
    func_002DD900((u8 *)m + 0x90, transform, v2, 0);
    func_002DD900((u8 *)m + 0xC0, transform, v3, 0);
    src = D_004F4250;
    for (i = 3; i >= 0; i--) {
        *(u_long128 *)(q + 0x20) = *(u_long128 *)(q + 0x10);
        __asm__("" : : "r"(q)); /* DEBT(ORDER): keeps the copy ahead of the loads */
        *(s32 *)(q + 0x10) -= 0x100;
        *(s32 *)(q + 0x14) -= 0x80;
        *(s32 *)(q + 0x20) += 0x100;
        *(s32 *)(q + 0x24) += 0x80;
        *(u_long128 *)q = *src++;
        q += 0x30;
    }
    _b7590_func_002B2A80((u8 *)m, (q - (u8 *)m) / 16, 0, 0);
    _b7590_func_002DCF48((volatile u_long128 *)local, (const volatile u_long128 *)local);
    block.request.flags = 0x41C;
    block.request.workBuffer = packet;
    block.request.drawId = 0x88;
    block.request.textureOffsets.packed = 0;
    block.request.color.packed = 0x80808080;
    block.request.specular = 0x40404040;
    block.request.secondMatrix = matrix;
    block.request.matrix = matrix;
    block.request.lightColors = (Vec4 *)D_004F4210;
    block.request.lightPositions = (Vec4 *)D_007641B0;
    block.request.localMatrix = local;
    block.request.packet = (u8 *)0x6C00000;
    block.request.geometry.packed = 0;
    block.request.x40 = 0;
    func_002C9B78(model, &block.request);
}


void op_md_draw_map_test(OmdH *model, void *matrix, void *packet)
{
    OpMdDrawReq req;

    req.matrix = matrix;
    req.workBuffer = packet;
    req.drawId = 0x88;
    req.color.packed = 0x80808080;
    req.flags = 0x41C;
    req.textureOffsets.packed = 0;
    req.uv.packed = 0;
    req.specular = 0;
    req.secondMatrix = 0;
    req.packet = 0;
    req.geometry.packed = 0;
    req.x40 = 0;
    func_002BCB60(model, &req);
}


extern s32 D_004F4380;
extern u8 D_004F3FD0[];
extern u8 D_004F4010[];
void func_002B56D8(void *a, void *b, void *c);
u8 *func_002C19A0(OmdH *a, OpMdDrawReq *req);
u8 *func_002C0068(OmdH *a, OpMdDrawReq *req);
u8 *func_002BAF68(OmdH *a, OpMdDrawReq *req);
u8 *func_002B7FB0(OmdH *a, OpMdDrawReq *req);
u8 *op_md_one8_fog(OmdH *a, OpMdDrawReq *req);
u8 *op_md_one8(OmdH *a, OpMdDrawReq *req);

u8 *op1_md_draw(OmdH *a, OpMdDrawReq *req)
{
    u32 flags;

    MIPS_STORE_RA(&D_004F4380);
    flags = (u32)req->flags;
    if (flags & 0x2000) {
        return func_002C19A0(a, req);
    } else if (flags & 4) {
        if (flags & 0x300) {
            return func_002C0068(a, req);
        } else {
            return func_002BCB60(a, req);
        }
    } else if (flags & 0x80) {
        if (flags & 0x300) {
            return func_002BAF68(a, req);
        } else {
            return func_002B7FB0(a, req);
        }
    } else {
        if (flags & 0x300) {
            return op_md_one8_fog(a, req);
        } else {
            return op_md_one8(a, req);
        }
    }
}


u8 *op1_mdc_draw(MdcHdr *mdc, OpMdDrawReq *req, void *m2, void *m3, void *m4)
{
    u8 m0[0x40];
    u8 m40[0x40];
    u8 m80[0x40];
    u8 pad[0x80]; /* DEBT(PADDING): unused stack space */
    void *saved_20;
    void *saved_2C;
    MdcModelEntry *e;
    int i;
    u8 *ret;

    saved_20 = req->matrix;
    req->matrix = m40;
    req->localMatrix = m80;
    if (m3 == 0) {
        m3 = D_004F3FD0;
    }
    if (m4 == 0) {
        m4 = D_004F4010;
    }
    func_002B56D8(m0, m4, m3);
    e = mdc->entries;
    i = mdc->count;
    ret = req->packet;
    for (; i > 0; i--, e++) {
        func_002B56D8(m80, m2, e->mat);
        func_002B56D8(m40, m0, m80);
        func_002C9B78(mdcModel(e), req);
    }
    req->matrix = saved_20;
    req->localMatrix = saved_2C;
    return ret;
}

int func_002B7CE8(MdcHdr *mdc, OpMdDrawReq *req, void *m2, void *m3, void *m4, const Oef2Texture *envTex, float f, void *m6)
{
    u8 m0[0x40];
    u8 m40[0x40];
    u8 m80[0x40];
    u8 pad[0x80]; /* DEBT(PADDING): unused stack space */
    void *saved_20;
    void *saved_2C;
    MdcModelEntry *e;
    int i;

    saved_20 = req->matrix;
    req->matrix = m40;
    req->localMatrix = m80;
    if (m3 == 0) {
        m3 = D_004F3FD0;
    }
    if (m4 == 0) {
        m4 = D_004F4010;
    }
    func_002B56D8(m0, m4, m3);
    e = mdc->entries;
    for (i = mdc->count; i > 0; i--, e++) {
        func_002B56D8(m80, m2, e->mat);
        func_002B56D8(m40, m0, m80);
        func_002B56D8(m80, m6, e->mat);
        func_002CA930(mdcModel(e), req, envTex, f);
    }
    req->matrix = saved_20;
    req->localMatrix = saved_2C;
    return (int)req->packet;
}

int func_002B7E18(MdcHdr *mdc)
{
    register int n __asm__("$2") = mdc->count; /* DEBT(REG): read the model count in v0 */
    int i = 0;
    MdcModelEntry *e = mdc->entries;
    register int total __asm__("$6") = 0; /* DEBT(REG): accumulate triangle counts in a2 */

    if (n != 0) {
        int count = n;
        int triangleType = MDC_TRIANGLE_GROUP;
        int stride = sizeof(MdcTriangle);

        do {
            MdcTriangleGroup *p = mdcTriangleGroups(mdcModel(e));
            register int tag __asm__("$3"); /* DEBT(REG): test the primitive type through v1 */

            e++;
            tag = p->type;
            if (tag == triangleType) {
                int next_i = i + 1;

                do {
                    int k = p->count;

                    total += k;
                    p = (MdcTriangleGroup *)((u8 *)p + k * stride);
                    p++;
                } while (p->type == triangleType);
                i = next_i;
            } else {
                register int next_i __asm__("$3") = i + 1; /* DEBT(REG): reuse v1 for the next model index */
                __asm__ volatile("" : "+r"(next_i)); /* DEBT(ORDER): finish the index increment on the skipped group path */
                i = next_i;
            }
        } while (i < count);
    }
    return total;
}

/* Transforms every vertex of every mesh of model and grows the box [min, max] (xyz) around them. */
void func_002B7EA0(MdcHdr *model, void *view, float *min, float *max)
{
    float m[4][4];
    register OmdH *mesh __asm__("$16"); /* DEBT(REG): hold the OMD base while resolving the vertex table. */
    register Vec4 *v __asm__("$17"); /* DEBT(REG): preserve the vertex cursor across the matrix call. */
    register int k __asm__("$18"); /* DEBT(REG): count down vertices in the VU loop delay slot. */
    register MdcModelEntry *part __asm__("$19"); /* DEBT(REG): retain the entry across matrix calls. */
    int n;

    min[2] = 16777216.0f;
    min[1] = 16777216.0f;
    min[0] = 16777216.0f;
    max[2] = -16777216.0f;
    max[1] = -16777216.0f;
    max[0] = -16777216.0f;
    VU0_LQC2(16, 0, min);
    VU0_LQC2(17, 0, max);
    n = model->count;
    part = model->entries;
    if (n <= 0)
        goto end;
next:
    mesh = (OmdH *)part->pkt;
    v = (Vec4 *)(mesh->va + (int)mesh);
    k = mesh->vc;
    func_002B56D8(m, view, part->mat);
    VU0_LQC2(28, 0x0, m);
    VU0_LQC2(29, 0x10, m);
    VU0_LQC2(30, 0x20, m);
    VU0_LQC2(31, 0x30, m);
loop:
    /* DEBT(FAKE): directives only. The original loop test was assembled in noreorder mode with the trapping
     * decrement in the delay slot of the blez; gcc never puts an asm statement in a delay slot. */
    __asm__ volatile(".set noreorder");
    if (k <= 0)
        goto done;
    __asm__ volatile("addi %0, %0, -1" : "+r"(k));
    __asm__ volatile(".set reorder");
    VU0_LQC2(24, 0, v);
    VU0_OP("vmulax.xyzw ACC, $vf28, $vf24x");
    VU0_OP("vmadday.xyzw ACC, $vf29, $vf24y");
    VU0_OP("vmaddaz.xyzw ACC, $vf30, $vf24z");
    VU0_OP("vmaddw.xyzw $vf24, $vf31, $vf0w");
    VU0_OP("vmini.xyz $vf16, $vf16, $vf24");
    VU0_OP("vmax.xyz $vf17, $vf17, $vf24");
    v++;
    goto loop;
    /* DEBT(FAKE): an empty loop; its loop note gives the label below the 8-byte loop alignment (the nop before it). */
    do {
    } while (0);
done:
    __asm__ volatile("" : "+r"(n)); /* DEBT(ORDER): count down after the inner loop, not in its exit delay slot. */
    n--;
    part++;
    if (n > 0)
        goto next;
end:
    VU0_SQC2(16, 0, min);
    VU0_SQC2(17, 0, max);
}

extern u8 D_006F3B20[];
extern u8 D_00703FA0[];
extern u32 D_003F3900[];
extern char D_00575E00[];
extern char D_00575E70[];
extern char D_00575EC0[];
extern char D_00575EF0[];
extern void func_002D0AF0(void *, void *, void *);
extern void func_002D0F10(void *, void *, void *);
extern void func_002D14D8(void *, void *, void *);
extern void func_002D17F0(void *, void *, void *);
extern void op_unit_m(void *);
extern void func_002B3778(void);
extern OpMdDrawReq *func_002B73D8(OmdH *omd, OpMdDrawReq *req, void *spr);
extern void func_002B37A0(void);
extern void func_002D1AB8(void *omd, void *req, void *spr, void *envBuf, int param, int w, int h);
void func_002D0F58(void *omd, void *req, void *spr);
void func_002D10D8(void *omd, void *req, void *spr);
void func_002EA328(int code);

/* DEBT(ORDER): scalar pointers keep the texture and UV reads ahead of
 * packet stores on EE GCC. Direct union reads change the schedule. */
static inline u16 opTextureBase(const u16 *base) { return *base; }
static inline u32 opUvOffset(const s32 *offset) { return *offset; }

/* DEBT(CAST): direct union loads change the scheduling of TEX0 and the DMA tag. */
#define MODEL_TEX0_WORDS(prim) ((const u32 *)((const u8 *)(prim) + offsetof(OmdPrimH, tex0)))

/* The draw request overrides both ALPHA bytes together. */
#define MODEL_ALPHA(req) (((const u8 *)&(req)->drawId)[0])
#define MODEL_ALPHA_FIX(req) (((const u8 *)&(req)->drawId)[1])

/* The model renderers build their DMA chain at scratchpad offset 0x100.
 * Four-register draws omit TEST. The extra texture pass replaces the
 * last two entries with primitive data and a second TEX0. */
typedef struct {
    u8 reserved[0x100];
    u64 dma[2];
    u64 gif[2];
    struct {
        u32 words[2];
        u64 reg;
    } tex0;
    struct {
        u32 alpha, fix;
        u64 reg;
    } blend;
} ModelDrawScratch;

/* Separate packed and split TEX0 views keep the word loads independent
 * of the doubleword writes in the environment mapping pass. */
typedef struct {
    u8 reserved[0x120];
    GsAdPacket tex0;
} ModelPackedTex;

typedef struct {
    ModelDrawScratch head;
    u_long128 test, zbuf;
    GsAdPacket clamp;
} ModelFullDraw;

typedef struct {
    ModelDrawScratch head;
    u_long128 zbuf;
    GsAdPacket clamp;
} ModelCompactDraw;

typedef struct {
    ModelDrawScratch head;
    u8 reserved[0x10];
    GsAdPacket primitive, tex0;
} ModelExtraDraw;

#define MODEL_DRAW(spr) ((ModelDrawScratch *)(spr))
#define MODEL_FULL(spr) ((ModelFullDraw *)(spr))
#define MODEL_COMPACT(spr) ((ModelCompactDraw *)(spr))
#define MODEL_EXTRA(spr) ((ModelExtraDraw *)(spr))

typedef struct {
    u64 control, registers;
} ModelGifTag;

typedef union {
    float values[16];
    u_long128 row[4];
} ModelScratchMatrix;

/* Shared with the OP_MD_DRAW VU blocks. The counters occupy a single
 * quadword cleared before dispatch. The following GIF tag is read with lq. */
typedef struct {
    u8 reserved[0x180];
    u8 *orderingTable;
    u8 pad184[0x5C];
    s32 triangles, quads;
    u8 pad1E8[8];
    ModelGifTag primitiveTag;
    ModelScratchMatrix clipMatrix;
    ModelScratchMatrix modelMatrix;
    ModelGifTag clipTag;
    ModelGifTag *activeTag;
    u8 pad294[0x2C];
    u16 packetBytes, packetQwords;
    u8 pad2C4[0x0C];
    /* The one8 path clears the three pointers together with sq. */
    u8 *dmaStart;
    u8 *primitiveStart;
    u8 *bucket;
    u8 pad2DC[4];
    ModelGifTag adTag;
    u8 pad2F0[0x10];
    /* Only the first five quadwords of the request are copied. The VU
     * loops reuse the tail for normalized color, UV scroll and specular. */
    union {
        OpMdDrawReq request;
        struct {
            u8 requestPrefix[0x50];
            Vec4 color;
            s32 uvScroll[4];
            Vec4 specular;
        } shading;
    } state;
    u8 pad380[0x10];
    u8 *normals; /* the clipping path uses this slot for screen coordinates */
    u8 *vertices;
    u8 *clip;
    u8 *fog;
    u8 pad3A0[0x30];
    /* VU0 draw loops borrow the full 128-bit EE registers in reverse slot order. */
    u_long128 savedS2, savedS1, savedS0;
} ModelRenderScratch;

/* The draw macros use consecutive quadword displacements from each base. */
typedef char ModelRenderSlotCheck[
    (offsetof(ModelRenderScratch, state.shading.uvScroll) == offsetof(ModelRenderScratch, state.shading.color) + 16 &&
     offsetof(ModelRenderScratch, state.shading.specular) == offsetof(ModelRenderScratch, state.shading.color) + 32 &&
     offsetof(ModelRenderScratch, savedS1) == offsetof(ModelRenderScratch, savedS2) + 16 &&
     offsetof(ModelRenderScratch, savedS0) == offsetof(ModelRenderScratch, savedS2) + 32) ? 1 : -1];

#include "op_md_vu0.h"

#define MODEL_RENDER(spr) ((ModelRenderScratch *)(spr))

/* DEBT(CAST): The quad paths save a raw packet word on the stack.
 * Direct pointer loads change scheduling around the draw counters. */
static inline u32 modelPacketWord(const u8 *scratch)
{
    return *(const u32 *)(scratch + offsetof(ModelRenderScratch, state.request.packet));
}

/* Types 0x10, 0x20 and 0x22 skip two quadwords before the records.
 * Only the 0x22 path reads the extra TEX0 and primitive data here. */
typedef struct {
    OmdPrimH header;
    u64 tex0;
    u64 primitive;
} OmdExtendedGroup;

u8 *func_002B7FB0(OmdH *omdArg, OpMdDrawReq *reqArg)
{
    volatile u32 stackPad[8]; /* DEBT(PADDING): 0x0..0x1F($sp) — preserve original 0x150 stack frame */
    u8 mtxBuf[0x80]; /* 0x20..0x9F($sp) */
    volatile u32 savedPacket; /* 0xA0($sp) — used by OP_MD_DRAW_OT_QUAD_TEX* */
    u8 *reqPtr = (u8 *)reqArg;
    register u32 keepS1 __asm__("$17");
    register OmdH *omd __asm__("$18");
    register u8 *spr2 __asm__("$19");
    u8 *vtxBuf;
    register u8 *spr __asm__("$21");
    register OpMdDrawReq *reqBuf __asm__("$22");
    register u8 *normBuf __asm__("$23"); /* DEBT(REG): keep the normal buffer in s7 so vertices use s4. */
    s32 count;
    OmdPrimH *prim;
    register u32 keepS0 __asm__("$16");
    int spIdx;

    (void)stackPad;
    __asm__("" : "=r"(omd) : "0"(omdArg)); /* DEBT(REG): pin $s2 */

    if (op_md_packet_size_check(omdArg, reqArg->packet, 1) != 0) {
        return reqArg->packet;
    }
    __asm__ volatile("" : "=r"(keepS1) : : "memory"); /* DEBT(REG): save $s1 and keep beqz delay slot nop */

    spIdx = D_004F3F80;
    {
        register u8 **spTab __asm__("$5") = D_00703F20.cursor; /* DEBT(REG): Keep the scratch stack base live through the cursor update. */
        register u8 *nextSpr __asm__("$3"); /* DEBT(REG): Reuse v1 for the next scratch cursor before publishing it. */
        spr = spTab[spIdx];
        spIdx++;
        D_004F3F80 = spIdx;
        nextSpr = spr + 0x2800;
        spr2 = spr;
        reqBuf = &MODEL_RENDER(spr)->state.request;
        __asm__("" : "+r"(nextSpr), "+r"(spr2), "+r"(reqBuf) : "r"(spTab)); /* DEBT(ORDER): addiu $v1 before move $s3 */
        spTab[spIdx] = nextSpr;
    }

    OP_MD_COPY_QW(reqBuf, reqPtr);
    OP_MD_COPY_QW(&MODEL_RENDER(spr)->state.request.uv, reqPtr + 0x10);
    OP_MD_COPY_QW(&MODEL_RENDER(spr)->state.request.matrix, reqPtr + 0x20);
    OP_MD_COPY_QW(&MODEL_RENDER(spr)->state.request.viewMatrix, reqPtr + 0x30);
    {
        register u8 *src4 __asm__("$5") = reqPtr + 0x40;
        OP_MD_COPY_QW(&MODEL_RENDER(spr)->state.request.x40, src4);
    }
    reqPtr = (u8 *)reqBuf;
    __asm__("" : "+r"(reqBuf)); /* DEBT(CSE): keep reqBuf in $s6 */
    MMI_SQ_ZERO(0x1E0, spr2);
    {
        register u32 p34 __asm__("$2") = (u32)reqBuf->packet;
        register u32 mask __asm__("$3") = 0x0FFFFFC0;
        void *points = reqBuf->geometry.tables.points;
        p34 = (p34 + 0x3F) & mask;
        reqBuf->packet = (u8 *)p34;
        OP_MD_RESOLVE_GEOMETRY(reqBuf, omd, points);
    }

    {
        register u32 col __asm__("$6") = reqBuf->color.packed; /* DEBT(REG): feed the VU0 color unpack from the original register. */
        OP_MD_UNPACK_COLOR(col);
    }
    OP_MD_STORE_COLOR(spr2);
    {
        register u32 *specPtr __asm__("$7") = &reqBuf->specular; /* DEBT(REG): unpack the specular word through the original argument register. */
        OP_MD_UNPACK_SPECULAR(specPtr, spr2);
    }

    {
        register s32 vc __asm__("$4") = omd->vc;
        register u8 *vb __asm__("$2") = reqBuf->workBuffer;
        register u8 *nb __asm__("$4") = vb + (vc << 4);
        register u32 flags __asm__("$11");
        register u8 *nbOut __asm__("$12");
        register u8 *vbOut __asm__("$11");
        s32 primOfs;
        register u32 blendVal __asm__("$5");
        MODEL_RENDER(spr)->vertices = vb;
        MODEL_RENDER(spr)->normals = nb;
        __asm__ volatile("" : : "r"(vb), "r"(nb) : "memory"); /* DEBT(ORDER): store 0x394/0x390 before loading flags */
        flags = reqBuf->flags;
        if (!(flags & 0x40)) {
            {
                register u32 omd0 __asm__("$2") = omd->flag;
                if ((flags | omd0) & 0x400) {
                    OP_MD_TRANSFORM_VERTS_DUAL(omd, reqPtr, spr2);
                } else {
                    OP_MD_TRANSFORM_VERTS_ONE8(omd, reqPtr, spr2);
                }
            }
            if (omd->nc != 0) {
                register u32 f20 __asm__("$2") = flags & 0x20;
                if (f20 == 0) {
                    register u8 *nbDst __asm__("$17") = MODEL_RENDER(spr)->normals; /* DEBT(REG): keep the normal destination in $17 across the adjacent packet operations. */
                    func_002D0AF0(mtxBuf, reqBuf->lightPositions, reqBuf->localMatrix);
                    OP_MD_LOAD_LIGHT_MATRICES(mtxBuf, reqBuf);
                    {
                        register s32 ncnt __asm__("$24") = omd->nc;
                        u8 *nsrc = reqBuf->geometry.tables.normals;
                        if (ncnt > 0) {
                            nbOut = MODEL_RENDER(spr)->normals;
                            vbOut = MODEL_RENDER(spr)->vertices;
                            primOfs = omd->pa;
                            blendVal = reqBuf->drawId;
                            do {
                                OP_MD_LIGHT_NORMAL_S16(nsrc, nbDst);
                                nbDst += 0x10;
                                nsrc += 6;
                                ncnt--;
                            } while (ncnt > 0);
                            goto gs_setup;
                        }
                    }
                }
            }
            nbOut = MODEL_RENDER(spr)->normals;
            vbOut = MODEL_RENDER(spr)->vertices;
            primOfs = omd->pa;
            blendVal = reqBuf->drawId;
            goto gs_setup;
        } else {
            func_002D14D8(omd, reqBuf, spr);
        }

        nbOut = MODEL_RENDER(spr)->normals;
        vbOut = MODEL_RENDER(spr)->vertices;
        primOfs = omd->pa;
        blendVal = reqBuf->drawId;

    gs_setup:
        {
            GsEnvPacket *env0;
            GsEnvPacket *env1;
            register u64 g0 __asm__("$2") = 0x5000000000008001ULL; /* DEBT(REG): form the GIF control word in v0 through packet setup. */
            register u64 e5 __asm__("$3") = 0xEEEEEULL; /* DEBT(REG): stage the five A+D selectors in v1 through packet setup. */
            u64 c6 = 6ULL;

            __asm__("" : "+r"(g0), "+r"(e5), "+r"(c6), "+r"(primOfs)); /* DEBT(ORDER): build 3 constants before moves */
            vtxBuf = vbOut;
            normBuf = nbOut;
            prim = (OmdPrimH *)((u8 *)omd + primOfs);
            env0 = &D_006F2CE0;
            env1 = &D_006F2D90;
            __asm__("" : "+r"(vtxBuf), "+r"(normBuf), "+r"(prim), "+r"(env0), "+r"(env1)); /* DEBT(ORDER): moves/addu before env0/env1 lo */
            MODEL_DRAW(spr)->gif[0] = g0;
            MODEL_DRAW(spr)->gif[1] = e5;
            __asm__ volatile("" : "+r"(c6) : : "memory"); /* DEBT(ORDER): keep sd 0x128 in beqz delay slot */
            MODEL_DRAW(spr)->tex0.reg = c6;

            if (blendVal != 0) {
                MODEL_DRAW(spr)->blend.alpha = MODEL_ALPHA(reqBuf);
                MODEL_DRAW(spr)->blend.fix = MODEL_ALPHA_FIX(reqBuf);
            } else {
                MODEL_DRAW(spr)->blend.alpha = omd->blend.bytes.alpha;
                MODEL_DRAW(spr)->blend.fix = omd->blend.bytes.alphafix;
            }
            MODEL_DRAW(spr)->blend.reg = 0x42ULL;
            MODEL_FULL(spr)->test = gsEnvQuad(&env1->test);
            MODEL_FULL(spr)->zbuf = gsEnvQuad(&env0->zbuf);
            if (omd->flag & 4) {
                MODEL_FULL(spr)->clamp.data = 0ULL;
            } else {
                MODEL_FULL(spr)->clamp.data = 5ULL;
            }
            {
                u64 c8 = 8ULL;
                register ModelClipData *clipTab __asm__("$3") = &D_004F43A0; /* DEBT(REG): Pass the shared bounds address in the VU setup register. */
                MODEL_FULL(spr)->clamp.reg = c8;
                OP_MD_LOAD_CLIP_BOUNDS(clipTab);
                MODEL_RENDER(spr)->orderingTable = D_006F3B20;
            }
        }
    }
    __asm__("" : "=r"(keepS0)); /* DEBT(REG): occupy $s0 across switch so D_006F2E60 stays local */

    {
        u32 ptByte = (u8)prim->ptype;
        OP_MD_WAIT_SPR_DMA(ptByte);
    next_prim:
        switch ((s8)ptByte) {
            case OMD_G3:
            case OMD_G3L:
                {
                    register u64 dmaTag __asm__("$2") = 0x20000009ULL;
                    u64 tag0 = 0x8025C00000008001ULL;
                    register u64 reglist __asm__("$4"); /* DEBT(REG): stage the GIF register list in $4 before the packet store. */
                    MODEL_DRAW(spr)->dma[0] = dmaTag;
                    reglist = 0x414141EEULL;
                    __asm__ volatile("" : "+r"(dmaTag), "+r"(tag0), "+r"(reglist) :  : "memory"); /* DEBT(ORDER): build dmaTag and tag0 before sd 0x100 */
                    MODEL_RENDER(spr)->primitiveTag.control = tag0;
                    MODEL_RENDER(spr)->primitiveTag.registers = reglist;
                }
                {
                    register OpDrawStats *st __asm__("$5") = &D_006F2E60; /* DEBT(REG): retain the counter base in $5 during primitive setup. */
                    s32 c = st->submittedTriangles;
                    register s32 litVal __asm__("$6") = OMD_G3L; /* DEBT(REG): stage the lit type before updating counters in $6. */
                    s32 pt;
                    count = prim->pc;
                    st->submittedTriangles = c + count;
                    pt = prim->ptype;
                    prim++;
                    if (pt == litVal) {
                        goto lit_tri_untex;
                    }
                }
                OP_MD_DRAW_OT_TRI_UNTEX(prim, count, spr2, vtxBuf, normBuf);
                __asm__ volatile("" : : "m"(D_004F3F80)); /* DEBT(ORDER): Weight the scratch index over the draw counters so its address stays in fp. */
                ptByte = (u8)prim->ptype;
                goto tail_0;

        case OMD_GT3:
        case OMD_GT3L:
            MODEL_DRAW(spr)->dma[0] = 0x2000000DULL;
            MODEL_RENDER(spr)->primitiveTag.control = 0xC02DC00000008001ULL;
            MODEL_RENDER(spr)->primitiveTag.registers = 0x412412412EEEULL;
            MODEL_DRAW(spr)->tex0.words[0] = MODEL_TEX0_WORDS(prim)[0] + opTextureBase(&reqBuf->textureOffsets.base.texture);
            MODEL_DRAW(spr)->tex0.words[1] = MODEL_TEX0_WORDS(prim)[1] + (opTextureBase(&reqBuf->textureOffsets.base.palette) << 5);
            MODEL_DRAW(spr)->tex0.reg = 6ULL;
            {
                u32 *texTab = D_003F3900;
                u32 scrollU = opUvOffset(&reqBuf->uv.offset.u);
                u32 scrollV = opUvOffset(&reqBuf->uv.offset.v);
                OP_MD_OT_UV_SCROLL(spr2, texTab, scrollU, scrollV);
            }
            count = prim->pc;
            {
                register OpDrawStats *st __asm__("$9") = &D_006F2E60; /* DEBT(REG): retain the counter base in $9 during primitive setup. */
                st->submittedTriangles += count;
            }
            {
                s32 pt = prim->ptype;
                prim++;
                if (pt == OMD_GT3L) {
                    goto lit_tri_tex;
                }
            }
            OP_MD_DRAW_OT_TRI_TEX(prim, count, spr2, vtxBuf, normBuf);
            ptByte = (u8)prim->ptype;
            goto tail_2;

        case OMD_G4:
        case OMD_G4L:
            MODEL_DRAW(spr)->dma[0] = 0x2000000BULL;
            MODEL_RENDER(spr)->primitiveTag.control = 0xA026400000008001ULL;
            MODEL_RENDER(spr)->primitiveTag.registers = 0x41414141EEULL;
            count = prim->pc;
            D_006F2E60.submittedQuads += count;
            {
                s32 pt = prim->ptype;
                prim++;
                if (pt == OMD_G4L) {
                    goto lit_quad_untex;
                }
            }
            OP_MD_DRAW_OT_QUAD_UNTEX(prim, count, spr2, vtxBuf, normBuf);
            ptByte = (u8)prim->ptype;
            goto tail_4;

        case OMD_GT4:
        case OMD_GT4L:
            MODEL_DRAW(spr)->dma[0] = 0x20000010ULL;
            MODEL_RENDER(spr)->primitiveTag.control = 0xF02E400000008001ULL;
            MODEL_RENDER(spr)->primitiveTag.registers = 0x412412412412EEEULL;
            MODEL_DRAW(spr)->tex0.words[0] = MODEL_TEX0_WORDS(prim)[0] + opTextureBase(&reqBuf->textureOffsets.base.texture);
            MODEL_DRAW(spr)->tex0.words[1] = MODEL_TEX0_WORDS(prim)[1] + (opTextureBase(&reqBuf->textureOffsets.base.palette) << 5);
            MODEL_DRAW(spr)->tex0.reg = 6ULL;
            {
                u32 *texTab = D_003F3900;
                u32 scrollU = opUvOffset(&reqBuf->uv.offset.u);
                u32 scrollV = opUvOffset(&reqBuf->uv.offset.v);
                OP_MD_OT_UV_SCROLL(spr2, texTab, scrollU, scrollV);
            }
            count = prim->pc;
            {
                register s32 c __asm__("$3") = D_006F2E60.submittedQuads; /* DEBT(REG): keep the submitted count in $3 across the adjacent packet operations. */
                register volatile u32 *savePtr __asm__("$4") = &savedPacket; /* DEBT(REG): Keep the saved packet address in a0. */
                register u32 packetWord __asm__("$2"); /* DEBT(REG): Save the packet word through v0 before the textured quad. */
                s32 pt;
                register s32 litVal __asm__("$2"); /* DEBT(REG): stage the lit type before updating counters in $2. */
                __asm__("" : "+r"(savePtr) : "r"(c)); /* DEBT(ORDER): compute &savedPacket before addu */
                D_006F2E60.submittedQuads = c + count;
                packetWord = modelPacketWord(spr2);
                *savePtr = packetWord;
                pt = prim->ptype;
                __asm__ volatile("" : "+r"(pt) : : "memory"); /* DEBT(ORDER): lb pt before li 7 */
                litVal = OMD_GT4L;
                prim++;
                if (pt == litVal) {
                    goto lit_quad_tex;
                }
            }
            OP_MD_DRAW_OT_QUAD_TEX(prim, count, spr2, vtxBuf, normBuf);
            ptByte = (u8)prim->ptype;
            goto tail_6;

        tail_0:
            if (*(volatile u32 *)0x1000D000 & 0x100) {
                goto tail_0;
            }
            OP_MD_RESTORE_S012(spr2);
            __asm__ volatile("" : "+r"(ptByte)); /* DEBT(ORDER): keep sll in b next_prim delay slot */
            goto next_prim;

        lit_tri_untex:
            OP_MD_DRAW_OT_TRI_UNTEX_LIT(prim, count, spr2, vtxBuf, normBuf);
            ptByte = (u8)prim->ptype;
            OP_MD_WAIT_SPR_DMA(ptByte);
            OP_MD_RESTORE_S012(spr2);
            goto next_prim;

        tail_2:
            if (*(volatile u32 *)0x1000D000 & 0x100) {
                goto tail_2;
            }
            OP_MD_RESTORE_S012(spr2);
            __asm__ volatile("" : "+r"(ptByte)); /* DEBT(ORDER): keep sll in b next_prim delay slot */
            goto next_prim;

        lit_tri_tex:
            OP_MD_DRAW_OT_TRI_TEX_LIT(prim, count, spr2, vtxBuf, normBuf);
            ptByte = (u8)prim->ptype;
            OP_MD_WAIT_SPR_DMA(ptByte);
            OP_MD_RESTORE_S012(spr2);
            goto next_prim;

        tail_4:
            if (*(volatile u32 *)0x1000D000 & 0x100) {
                goto tail_4;
            }
            OP_MD_RESTORE_S012(spr2);
            __asm__ volatile("" : "+r"(ptByte)); /* DEBT(ORDER): keep sll in b next_prim delay slot */
            goto next_prim;

        lit_quad_untex:
            OP_MD_DRAW_OT_QUAD_UNTEX_LIT(prim, count, spr2, vtxBuf, normBuf);
            ptByte = (u8)prim->ptype;
            OP_MD_WAIT_SPR_DMA(ptByte);
            OP_MD_RESTORE_S012(spr2);
            goto next_prim;

        tail_6:
            if (*(volatile u32 *)0x1000D000 & 0x100) {
                goto tail_6;
            }
            OP_MD_RESTORE_S012(spr2);
            __asm__ volatile("" : "+r"(ptByte)); /* DEBT(ORDER): keep sll in b next_prim delay slot */
            goto next_prim;

        lit_quad_tex:
            OP_MD_DRAW_OT_QUAD_TEX_LIT(prim, count, spr2, vtxBuf, normBuf);
            ptByte = (u8)prim->ptype;
            OP_MD_WAIT_SPR_DMA(ptByte);
            OP_MD_RESTORE_S012(spr2);
            goto next_prim;

        default:
            break;
        }
    }

    {
        register s32 s1e0 __asm__("$6") = MODEL_RENDER(spr)->triangles; /* DEBT(REG): keep the triangle count in $6 across the adjacent packet operations. */
        register OpDrawStats *st __asm__("$5") = &D_006F2E60; /* DEBT(REG): retain the counter base in $5 during primitive setup. */
        s32 c4 = st->drawnTriangles;
        register s32 idx __asm__("$3") = D_004F3F80;
        __asm__ volatile("" : "+r"(c4), "+r"(idx) :  : "memory"); /* DEBT(TYPE): keep lb instead of lbu & order before addu */
        c4 += s1e0;
        {
            s32 c3 = st->drawnQuads;
            __asm__ volatile("" : "+r"(c3), "+r"(idx) :  : "memory"); /* DEBT(ORDER): lw st->drawnQuads before sw st->drawnTriangles */
            st->drawnTriangles = c4;
            idx--;
            {
                s32 s1e4 = MODEL_RENDER(spr)->quads;
                __asm__ volatile("" : "+r"(idx), "+r"(s1e4) : : "memory"); /* DEBT(ORDER): lw s1e4 before sb */
                D_004F3F80 = idx;
                c3 += s1e4;
                st->drawnQuads = c3;
            }
        }
    }
    __asm__("" : : "r"(omd), "r"(keepS1), "r"(keepS0)); /* DEBT(REG): keep $s2, $s1, $s0 live */
    return MODEL_RENDER(spr)->state.request.packet;
}

u8 *func_002BAF68(OmdH *omdArg, OpMdDrawReq *reqArg)
{
    volatile u32 savedPacket; /* 0x0($sp) — used by OP_MD_DRAW_OT_FOG_QUAD_TEX */
    u8 *reqPtr = (u8 *)reqArg;
    register OmdH *omd __asm__("$17");
    register u32 keepS2 __asm__("$18");
    register u8 *spr2 __asm__("$19");
    register u8 *spr __asm__("$20");
    register u8 *vtxBuf __asm__("$21");
    register OpMdDrawReq *reqBuf __asm__("$22");
    register u8 *fogBuf __asm__("$23");
    s32 count;
    OmdPrimH *prim;
    int spIdx;
    register u8 *vbTmp __asm__("$13");
    register u8 *fbTmp __asm__("$11");

    __asm__("" : "=r"(omd) : "0"(omdArg)); /* DEBT(REG): pin $s1 */

    if (op_md_packet_size_check(omdArg, reqArg->packet, 1) != 0) {
        return reqArg->packet;
    }
    __asm__ volatile("" : "=r"(keepS2) : : "memory"); /* DEBT(REG): save $s2 and keep beqz delay slot nop */

    spIdx = D_004F3F80;
    {
        register u8 **spTab __asm__("$5") = D_00703F20.cursor; /* DEBT(REG): Keep the scratch stack base live through the cursor update. */
        register u8 *nextSpr __asm__("$3"); /* DEBT(REG): Reuse v1 for the next scratch cursor before publishing it. */
        spr = spTab[spIdx];
        spIdx++;
        D_004F3F80 = spIdx;
        nextSpr = spr + 0x2800;
        spr2 = spr;
        reqBuf = &MODEL_RENDER(spr)->state.request;
        __asm__("" : "+r"(nextSpr), "+r"(spr2), "+r"(reqBuf) : "r"(spTab)); /* DEBT(ORDER): addiu $v1 before move $s3, keep $a1 live */
        spTab[spIdx] = nextSpr;
    }

    OP_MD_COPY_QW(reqBuf, reqPtr);
    OP_MD_COPY_QW(&MODEL_RENDER(spr)->state.request.uv, reqPtr + 0x10);
    OP_MD_COPY_QW(&MODEL_RENDER(spr)->state.request.matrix, reqPtr + 0x20);
    OP_MD_COPY_QW(&MODEL_RENDER(spr)->state.request.viewMatrix, reqPtr + 0x30);
    {
        register u8 *src4 __asm__("$5") = reqPtr + 0x40;
        OP_MD_COPY_QW(&MODEL_RENDER(spr)->state.request.x40, src4);
    }
    reqPtr = (u8 *)reqBuf;
    __asm__("" : "+r"(reqBuf)); /* DEBT(CSE): keep reqBuf in $s6 for 0x34/0x38 accesses */
    MMI_SQ_ZERO(0x1E0, spr2);
    {
        register u32 p34 __asm__("$2") = (u32)reqBuf->packet;
        register u32 mask __asm__("$3") = 0x0FFFFFC0;
        void *points = reqBuf->geometry.tables.points;
        p34 = (p34 + 0x3F) & mask;
        reqBuf->packet = (u8 *)p34;
        OP_MD_RESOLVE_GEOMETRY(reqBuf, omd, points);
    }

    {
        register u32 col __asm__("$6") = reqBuf->color.packed; /* DEBT(REG): feed the VU0 color unpack from the original register. */
        OP_MD_UNPACK_COLOR(col);
    }
    OP_MD_STORE_COLOR(spr2);
    {
        register u32 *specPtr __asm__("$7") = &reqBuf->specular; /* DEBT(REG): unpack the specular word through the original argument register. */
        OP_MD_UNPACK_SPECULAR(specPtr, spr2);
    }

    {
        register u8 *vb __asm__("$13") = reqBuf->workBuffer;
        register u8 *fogTab __asm__("$12") = D_00703FA0;
        register s32 vc __asm__("$11");
        register u8 *fb __asm__("$11");
        MODEL_RENDER(spr)->vertices = vb;
        vc = omd->vc;
        fb = vb + (vc << 4);
        MODEL_RENDER(spr)->fog = fb;
        vbTmp = vb;
        fbTmp = fb;
        OP_MD_TRANSFORM_VERTS_S16_FOG(omd, reqPtr, spr2, fogTab);
    }

    {
        GsEnvPacket *env0 = &D_006F2CE0;
        GsEnvPacket *env1 = &D_006F2D90;

        MODEL_DRAW(spr)->gif[0] = 0x5000000000008001ULL;
        MODEL_DRAW(spr)->gif[1] = 0xEEEEEULL;
        MODEL_DRAW(spr)->tex0.reg = 6ULL;
        {
            register s32 primOfs __asm__("$4") = omd->pa; /* DEBT(REG): keep the header offset live until the buffers are ready in $4. */
            prim = (OmdPrimH *)((u8 *)omd + primOfs);
            vtxBuf = vbTmp;
            fogBuf = fbTmp;
            if ((s16)reqBuf->drawId != 0) {
                MODEL_DRAW(spr)->blend.alpha = MODEL_ALPHA(reqBuf);
                MODEL_DRAW(spr)->blend.fix = MODEL_ALPHA_FIX(reqBuf);
            } else {
                MODEL_DRAW(spr)->blend.alpha = omd->blend.bytes.alpha;
                MODEL_DRAW(spr)->blend.fix = omd->blend.bytes.alphafix;
            }
        }
        MODEL_DRAW(spr)->blend.reg = 0x42ULL;
        MODEL_FULL(spr)->test = gsEnvQuad(&env1->test);
        MODEL_FULL(spr)->zbuf = gsEnvQuad(&env0->zbuf);
        if (omd->flag & 4) {
            MODEL_FULL(spr)->clamp.data = 0ULL;
        } else {
            MODEL_FULL(spr)->clamp.data = 5ULL;
        }
        {
            u64 c8 = 8ULL;
            MODEL_FULL(spr)->clamp.reg = c8;
        }
    }

    {
        register ModelClipData *clipTab __asm__("$2") = &D_004F43A0; /* DEBT(REG): Pass the shared bounds address in the VU setup register. */
        OP_MD_LOAD_CLIP_BOUNDS(clipTab);
    }
    MODEL_RENDER(spr)->orderingTable = D_006F3B20;
    {
        register u32 ptByte __asm__("$4") = (u8)prim->ptype; /* DEBT(REG): keep the type byte live through the DMA wait in $4. */
        register s32 ptShift __asm__("$2"); /* DEBT(REG): sign-extend the type across the dispatch branch in $2. */
        OP_MD_WAIT_SPR_DMA(ptByte);
        ptShift = (s32)ptByte << 24;
    next_prim:
        {
            register s32 two __asm__("$3") = 2;
            register s32 ptype __asm__("$4");
            __asm__("" : "+r"(two), "+r"(ptShift)); /* DEBT(ORDER): li $v1, 2 before sra $a0, $v0, 24 */
            ptype = ptShift >> 24;
            if (ptype == two) {
                goto case_2;
            }
            if (ptype < 3) {
                if (ptype == OMD_G3) {
                    goto case_0;
                }
                goto done_prim;
            }
            if (ptype == OMD_G4) {
                goto case_4;
            }
            if (ptype == OMD_GT4) {
                goto case_6;
            }
            goto done_prim;
        }
        case_0:
            MODEL_DRAW(spr)->dma[0] = 0x20000009ULL;
            MODEL_RENDER(spr)->primitiveTag.control = 0x8035C00000008001ULL;
            MODEL_RENDER(spr)->primitiveTag.registers = 0x414141EEULL;
            count = prim->pc;
            {
                register OpDrawStats *st __asm__("$5") = &D_006F2E60; /* DEBT(REG): retain the counter base in $5 during primitive setup. */
                register s32 c __asm__("$2") = st->submittedTriangles; /* DEBT(REG): keep the submitted count in $2 across the adjacent packet operations. */
                st->submittedTriangles = c + count;
            }
            prim++;
            OP_MD_DRAW_OT_FOG_TRI_UNTEX(prim, count, spr2, vtxBuf, fogBuf);
            ptByte = (u8)prim->ptype;
            goto tail_0;

        case_2:
            MODEL_DRAW(spr)->dma[0] = 0x2000000DULL;
            MODEL_RENDER(spr)->primitiveTag.control = 0xC03DC00000008001ULL;
            MODEL_RENDER(spr)->primitiveTag.registers = 0x412412412EEEULL;
            MODEL_DRAW(spr)->tex0.words[0] = MODEL_TEX0_WORDS(prim)[0] + opTextureBase(&reqBuf->textureOffsets.base.texture);
            MODEL_DRAW(spr)->tex0.words[1] = MODEL_TEX0_WORDS(prim)[1] + (opTextureBase(&reqBuf->textureOffsets.base.palette) << 5);
            MODEL_DRAW(spr)->tex0.reg = 6ULL;
            {
                u32 *texTab = D_003F3900;
                u32 scrollU = opUvOffset(&reqBuf->uv.offset.u);
                u32 scrollV = opUvOffset(&reqBuf->uv.offset.v);
                OP_MD_OT_UV_SCROLL(spr2, texTab, scrollU, scrollV);
            }
            count = prim->pc;
            {
                register OpDrawStats *st __asm__("$9") = &D_006F2E60; /* DEBT(REG): retain the counter base in $9 during primitive setup. */
                register s32 c __asm__("$2") = st->submittedTriangles; /* DEBT(REG): keep the submitted count in $2 across the adjacent packet operations. */
                st->submittedTriangles = c + count;
            }
            prim++;
            OP_MD_DRAW_OT_FOG_TRI_TEX(prim, count, spr2, vtxBuf, fogBuf);
            ptByte = (u8)prim->ptype;
            goto tail_2;

        case_4:
            MODEL_DRAW(spr)->dma[0] = 0x2000000BULL;
            MODEL_RENDER(spr)->primitiveTag.control = 0xA036400000008001ULL;
            MODEL_RENDER(spr)->primitiveTag.registers = 0x41414141EEULL;
            count = prim->pc;
            {
                register s32 c __asm__("$2") = D_006F2E60.submittedQuads; /* DEBT(REG): keep the submitted count in $2 across the adjacent packet operations. */
                prim++;
                D_006F2E60.submittedQuads = c + count;
            }
            OP_MD_DRAW_OT_FOG_QUAD_UNTEX(prim, count, spr2, vtxBuf, fogBuf);
            ptByte = (u8)prim->ptype;
            goto tail_4;

        case_6:
            MODEL_DRAW(spr)->dma[0] = 0x20000010ULL;
            MODEL_RENDER(spr)->primitiveTag.control = 0xF03E400000008001ULL;
            MODEL_RENDER(spr)->primitiveTag.registers = 0x412412412412EEEULL;
            MODEL_DRAW(spr)->tex0.words[0] = MODEL_TEX0_WORDS(prim)[0] + opTextureBase(&reqBuf->textureOffsets.base.texture);
            MODEL_DRAW(spr)->tex0.words[1] = MODEL_TEX0_WORDS(prim)[1] + (opTextureBase(&reqBuf->textureOffsets.base.palette) << 5);
            MODEL_DRAW(spr)->tex0.reg = 6ULL;
            {
                u32 *texTab = D_003F3900;
                u32 scrollU = opUvOffset(&reqBuf->uv.offset.u);
                u32 scrollV = opUvOffset(&reqBuf->uv.offset.v);
                OP_MD_OT_UV_SCROLL(spr2, texTab, scrollU, scrollV);
            }
            count = prim->pc;
            {
                register s32 c __asm__("$3") = D_006F2E60.submittedQuads; /* DEBT(REG): keep the submitted count in $3 across the adjacent packet operations. */
                D_006F2E60.submittedQuads = c + count;
            }
            {
                register u32 packetWord __asm__("$2") = modelPacketWord(spr2); /* DEBT(REG): Save the packet word through v0 before the fog draw. */
                savedPacket = packetWord;
                __asm__("" : "+r"(prim) : "r"(packetWord)); /* DEBT(ORDER): sw $v0, 0($sp) before addiu prim */
            }
            prim++;
            OP_MD_DRAW_OT_FOG_QUAD_TEX(prim, count, spr2, vtxBuf, fogBuf);
            ptByte = (u8)prim->ptype;
            goto tail_6;

        tail_0:
            do {
            } while (*(volatile u32 *)0x1000D000 & 0x100);
            OP_MD_RESTORE_S012(spr2);
            __asm__("" : "+r"(ptByte)); /* DEBT(ORDER): keep sll in b next_prim delay slot */
            ptShift = (s32)ptByte << 24;
            goto next_prim;

        tail_2:
            do {
            } while (*(volatile u32 *)0x1000D000 & 0x100);
            OP_MD_RESTORE_S012(spr2);
            __asm__("" : "+r"(ptByte)); /* DEBT(ORDER): keep sll in b next_prim delay slot */
            ptShift = (s32)ptByte << 24;
            goto next_prim;

        tail_4:
            do {
            } while (*(volatile u32 *)0x1000D000 & 0x100);
            OP_MD_RESTORE_S012(spr2);
            __asm__("" : "+r"(ptByte)); /* DEBT(ORDER): keep sll in b next_prim delay slot */
            ptShift = (s32)ptByte << 24;
            goto next_prim;

        tail_6:
            do {
            } while (*(volatile u32 *)0x1000D000 & 0x100);
            OP_MD_RESTORE_S012(spr2);
            __asm__("" : "+r"(ptByte)); /* DEBT(ORDER): keep sll in b next_prim delay slot */
            ptShift = (s32)ptByte << 24;
            goto next_prim;

        done_prim:;
    }
    {
        register s32 s1e0 __asm__("$6") = MODEL_RENDER(spr)->triangles; /* DEBT(REG): keep the triangle count in $6 across the adjacent packet operations. */
        D_006F2E60.drawnTriangles += s1e0;
    }
    D_006F2E60.drawnQuads += MODEL_RENDER(spr)->quads;
    {
        register s32 idx __asm__("$3") = D_004F3F80;
        __asm__("" : "+r"(idx)); /* DEBT(TYPE): keep lb instead of lbu */
        D_004F3F80 = idx - 1;
    }
    __asm__("" : : "r"(omd), "r"(reqPtr), "r"(keepS2)); /* DEBT(REG): keep $s1, $s0, $s2 live */
    return MODEL_RENDER(spr)->state.request.packet + 0x40;
}

u8 *func_002BCB60(OmdH *model, OpMdDrawReq *req)
{
    volatile u32 stackPad[8]; /* DEBT(PADDING): 0x0..0x1F($sp) — preserve original 0x150 stack frame */
    u8 mtxBuf[0x80]; /* 0x20..0x9F($sp) */
    volatile u_long128 savedT9; /* 0xA0..0xAF($sp) — spilled $t9 across func_002B37A0 */
    register u32 keepS0 __asm__("$16");
    register u32 keepS1 __asm__("$17");
    register OmdH *omd __asm__("$18");
    s32 count;
    OmdPrimH *prim;
    register u8 *spr2 __asm__("$21");
    register u8 *vtxBuf __asm__("$22");
    register u8 *spr __asm__("$23");
    register u8 *normBuf __asm__("$25");
    OpMdDrawReq *reqBuf;
    int spIdx;

    (void)stackPad;
    __asm__("" : "=r"(reqBuf), "=r"(omd) : "0"(req), "1"(model)); /* DEBT(REG): pin $s2, keep $fp first */
    __asm__ volatile("" : "+r"(reqBuf)); /* DEBT(ORDER): keep prologue saves before body */

    spIdx = D_004F3F80;
    {
        u8 **spTab = D_00703F20.cursor;
        spr = spTab[spIdx];
        spIdx++;
        D_004F3F80 = spIdx;
        spr2 = spr;
        spTab[spIdx] = spr + 0x1800;
    }
    reqBuf = func_002B73D8(omd, reqBuf, spr);
    MMI_SQ_ZERO(0x1E0, spr2);

    {
        register u32 col __asm__("$6") = reqBuf->color.packed; /* DEBT(REG): feed the VU0 color unpack from the original register. */
        OP_MD_UNPACK_COLOR(col);
    }
    OP_MD_STORE_COLOR(spr2);
    {
        register u32 *specPtr __asm__("$7") = &reqBuf->specular; /* DEBT(REG): unpack the specular word through the original argument register. */
        OP_MD_UNPACK_SPECULAR(specPtr, spr2);
    }

    {
        register s32 vc __asm__("$2") = omd->vc;
        register u8 *vb __asm__("$14") = reqBuf->workBuffer;
        register u32 vcnt __asm__("$16");
        register u8 *nb __asm__("$3");
        register u32 flags __asm__("$11");
        register u8 *nbOut __asm__("$5");
        register u8 *vbOut __asm__("$4");
        register s32 primOfs __asm__("$2"); /* DEBT(REG): keep the header offset live until the buffers are ready in $2. */
        vcnt = (u16)omd->vc;
        nb = vb + (vc << 4);
        MODEL_RENDER(spr)->vertices = vb;
        MODEL_RENDER(spr)->normals = nb;
        __asm__ volatile("" : "+r"(vb), "+r"(vcnt), "+r"(nb) : : "memory"); /* DEBT(ORDER): keep buffer stores before flag check */
        flags = reqBuf->flags;
        if (!(flags & 0x40)) {
            {
                register u32 omd0 __asm__("$2") = omd->flag;
                if ((flags | omd0) & 0x400) {
                    OP_MD_TRANSFORM_VERTS_DUAL(omd, reqBuf, spr2);
                } else {
                    OP_MD_TRANSFORM_VERTS_ONE8(omd, reqBuf, spr2);
                }
            }
            if (omd->nc != 0) {
                register u32 f20 __asm__("$2") = flags & 0x20;
                if (f20 == 0) {
                    register u8 *nbDst __asm__("$17") = MODEL_RENDER(spr)->normals; /* DEBT(REG): keep the normal destination in $17 across the adjacent packet operations. */
                    register u8 *mtxPtr __asm__("$16") = mtxBuf;
                    func_002D0AF0(mtxPtr, reqBuf->lightPositions, reqBuf->localMatrix);
                    OP_MD_LOAD_LIGHT_MATRICES(mtxPtr, reqBuf);
                    {
                        register s32 ncnt __asm__("$19") = omd->nc;
                        u8 *nsrc = reqBuf->geometry.tables.normals;
                        if (ncnt > 0) {
                            nbOut = MODEL_RENDER(spr)->normals;
                            __asm__("" : "+r"(spr), "+r"(omd) : "r"(nbOut), "r"(vbOut)); /* DEBT(ORDER): lw nbOut before lui $t2 and lw vbOut */
                            vbOut = MODEL_RENDER(spr)->vertices;
                            primOfs = omd->pa;
                            do {
                                OP_MD_LIGHT_NORMAL_S16(nsrc, nbDst);
                                nbDst += 0x10;
                                nsrc += 6;
                                ncnt--;
                            } while (ncnt > 0);
                            __asm__("" : "+r"(primOfs)); /* DEBT(ORDER): addu prim after loop */
                            prim = (OmdPrimH *)((u8 *)omd + primOfs);
                            goto after_prim;
                        }
                    }
                } else {
                    func_002D0F10(omd, reqBuf, spr);
                }
            }
        } else {
            register u32 omd0 __asm__("$4") = omd->flag;
            register u8 *nbS1 __asm__("$17") = nb;
            register u8 *vbT7 __asm__("$15") = vb;
            register u32 chk400 __asm__("$2") = (flags | omd0) & 0x400;
            if (chk400 == 0) {
                goto call_14d8;
            }
            {
                register u32 chk8 __asm__("$2") = omd0 & 8;
                if (chk8 == 0) {
                    goto call_17f0;
                }
                OP_MD_SKIN_TRANSFORM_AND_LIGHT(reqBuf, omd, vcnt, nbS1, vbT7);
                nbOut = nbS1;
                __asm__("" : "+r"(omd) : "r"(nbOut)); /* DEBT(ORDER): move a1 first, lw primOfs ready at cycle 1 */
                vbOut = vb;
                __asm__("" : "+r"(vbOut) : "r"(nbOut)); /* DEBT(ORDER): move a0 second */
                primOfs = omd->pa;
                prim = (OmdPrimH *)((u8 *)omd + primOfs);
                goto after_prim;
            call_17f0:
                func_002D17F0(omd, reqBuf, spr);
                goto load_clip;
            }
        call_14d8:
            func_002D14D8(omd, reqBuf, spr);
        }

    load_clip:
        nbOut = MODEL_RENDER(spr)->normals;
        vbOut = MODEL_RENDER(spr)->vertices;
        __asm__("" : "+r"(spr), "+r"(omd) : "r"(nbOut), "r"(vbOut)); /* DEBT(ORDER): lw nbOut before lui $t2 and lw vbOut */
        primOfs = omd->pa;
        prim = (OmdPrimH *)((u8 *)omd + primOfs);

    after_prim:
        vtxBuf = vbOut;
        normBuf = nbOut;
        OP_MD_LOAD_CLIP_BOUNDS(&D_004F43A0);
    }

next_prim:
    switch (prim->ptype) {
    case OMD_G3:
    case OMD_G3L:
        {
            u64 tag0 = 0x6025C00000008001ULL;
            register u64 reglist __asm__("$8") = 0x414141ULL; /* DEBT(REG): stage the GIF register list in $8 before the packet store. */
            MODEL_RENDER(spr)->primitiveTag.control = tag0;
            MODEL_RENDER(spr)->primitiveTag.registers = reglist;
        }
        OP_MD_KICK_STATE(spr2);
        {
            register OpDrawStats *st __asm__("$8"); /* DEBT(REG): retain the counter base in $8 during primitive setup. */
            s32 litVal;
            register s32 c __asm__("$2");
            register s32 pt __asm__("$3"); /* DEBT(REG): hold the signed type for the lighting branch in $3. */
            count = prim->pc;
            st = &D_006F2E60;
            litVal = OMD_G3L;
            __asm__ volatile("" : "+r"(litVal)); /* DEBT(ORDER): li $a0, 1 before lw st->submittedTriangles */
            c = st->submittedTriangles;
            st->submittedTriangles = c + count;
            pt = prim->ptype;
            prim++;
            if (pt == litVal) {
                goto lit_tri_untex;
            }
        }
        OP_MD_DRAW_DIRECT_TRI_UNTEX(prim, count, spr2, vtxBuf, normBuf);
        goto next_prim;

    case OMD_GT3:
    case OMD_GT3L:
        {
            u32 p120 = MODEL_TEX0_WORDS(prim)[0];
            register u64 tag0 __asm__("$5"); /* DEBT(REG): stage the GIF control word in $5 before the packet store. */
            u32 textureBase;
            u64 reglist;
            u32 paletteBase;
            register u32 *texTab __asm__("$19");
            __asm__("" : "+r"(p120)); /* DEBT(ORDER): load p120 first */
            tag0 = 0x902DC00000008001ULL;
            __asm__("" : "+r"(tag0) : "r"(p120)); /* DEBT(ORDER): build tag0 before textureBase */
            textureBase = opTextureBase(&reqBuf->textureOffsets.base.texture);
            __asm__("" : "+r"(textureBase) : "r"(tag0)); /* DEBT(ORDER): load textureBase before reglist */
            reglist = 0x412412412ULL;
            __asm__("" : "+r"(reglist) : "r"(textureBase)); /* DEBT(ORDER): build reglist before paletteBase */
            paletteBase = opTextureBase(&reqBuf->textureOffsets.base.palette);
            __asm__("" : "+r"(paletteBase) : "r"(reglist)); /* DEBT(ORDER): load paletteBase after reglist */
            __asm__("" : "+r"(p120) : "r"(reglist)); /* DEBT(ORDER): p120 += textureBase after reglist without stalling on paletteBase */
            p120 += textureBase;
            __asm__("" : "+r"(tag0) : "r"(paletteBase)); /* DEBT(ORDER): sd 0x1F0 ready right after lhu paletteBase + addu p120 */
            ((volatile ModelRenderScratch *)spr)->primitiveTag.control = tag0; /* DEBT(ORDER): keep sd 0x1F0, sw 0x120, sd 0x1F8 in order */
            ((volatile ModelDrawScratch *)spr)->tex0.words[0] = p120;
            __asm__("" : "+r"(paletteBase) : "r"(p120)); /* DEBT(ORDER): sll paletteBase after sw 0x120 */
            paletteBase <<= 5;
            ((volatile ModelRenderScratch *)spr)->primitiveTag.registers = reglist;
            texTab = D_003F3900;
            MODEL_DRAW(spr)->tex0.words[1] = *(volatile u32 *)((u8 *)prim + offsetof(OmdPrimH, tex0.words[1])) + paletteBase; /* DEBT(ORDER): keep lw 0xC after sd 0x1F8 */
            {
                register u32 scrollU __asm__("$9") = opUvOffset(&reqBuf->uv.offset.u); /* DEBT(REG): preserve the UV input register across packet stores. */
                register u32 scrollV __asm__("$8") = opUvOffset(&reqBuf->uv.offset.v); /* DEBT(REG): preserve the UV input register across packet stores. */
                OP_MD_ENV_UV_SCROLL_AND_KICK(spr2, texTab, scrollU, scrollV);
            }
        }
        {
            register OpDrawStats *st __asm__("$8"); /* DEBT(REG): retain the counter base in $8 during primitive setup. */
            s32 litVal;
            register s32 c __asm__("$2");
            register s32 pt __asm__("$3"); /* DEBT(REG): hold the signed type for the lighting branch in $3. */
            count = prim->pc;
            st = &D_006F2E60;
            litVal = OMD_GT3L;
            __asm__ volatile("" : "+r"(litVal)); /* DEBT(ORDER): li $a0, 3 before lw st->submittedTriangles */
            c = st->submittedTriangles;
            st->submittedTriangles = c + count;
            pt = prim->ptype;
            prim++;
            if (pt == litVal) {
                goto lit_tri_tex;
            }
        }
        OP_MD_DRAW_DIRECT_TRI_TEX(prim, count, spr2, vtxBuf, normBuf);
        goto next_prim;

    case OMD_G4:
    case OMD_G4L:
        {
            u64 tag0 = 0x8026400000008001ULL;
            register u64 reglist __asm__("$8") = 0x41414141ULL; /* DEBT(REG): stage the GIF register list in $8 before the packet store. */
            MODEL_RENDER(spr)->primitiveTag.control = tag0;
            MODEL_RENDER(spr)->primitiveTag.registers = reglist;
        }
        OP_MD_KICK_STATE(spr2);
        {
            register s32 c __asm__("$2");
            s32 litVal;
            register s32 pt __asm__("$3"); /* DEBT(REG): hold the signed type for the lighting branch in $3. */
            count = prim->pc;
            c = D_006F2E60.submittedQuads;
            litVal = OMD_G4L;
            c += count;
            D_006F2E60.submittedQuads = c;
            pt = prim->ptype;
            prim++;
            if (pt == litVal) {
                goto lit_quad_untex;
            }
        }
        OP_MD_DRAW_DIRECT_QUAD_UNTEX(prim, count, spr2, vtxBuf, normBuf);
        goto next_prim;

    case OMD_GT4:
    case OMD_GT4L:
        {
            u32 p120 = MODEL_TEX0_WORDS(prim)[0];
            register u64 tag0 __asm__("$5"); /* DEBT(REG): stage the GIF control word in $5 before the packet store. */
            u32 textureBase;
            u64 reglist;
            u32 paletteBase;
            register u32 *texTab __asm__("$19");
            __asm__("" : "+r"(p120)); /* DEBT(ORDER): load p120 first */
            tag0 = 0xC02E400000008001ULL;
            __asm__("" : "+r"(tag0) : "r"(p120)); /* DEBT(ORDER): build tag0 before textureBase */
            textureBase = opTextureBase(&reqBuf->textureOffsets.base.texture);
            __asm__("" : "+r"(textureBase) : "r"(tag0)); /* DEBT(ORDER): load textureBase before reglist */
            reglist = 0x412412412412ULL;
            __asm__("" : "+r"(reglist) : "r"(textureBase)); /* DEBT(ORDER): build reglist before paletteBase */
            paletteBase = opTextureBase(&reqBuf->textureOffsets.base.palette);
            __asm__("" : "+r"(paletteBase) : "r"(reglist)); /* DEBT(ORDER): load paletteBase after reglist */
            __asm__("" : "+r"(p120) : "r"(reglist)); /* DEBT(ORDER): p120 += textureBase after reglist without stalling on paletteBase */
            p120 += textureBase;
            __asm__("" : "+r"(tag0) : "r"(paletteBase)); /* DEBT(ORDER): sd 0x1F0 ready right after lhu paletteBase + addu p120 */
            ((volatile ModelRenderScratch *)spr)->primitiveTag.control = tag0; /* DEBT(ORDER): keep sd 0x1F0, sw 0x120, sd 0x1F8 in order */
            ((volatile ModelDrawScratch *)spr)->tex0.words[0] = p120;
            __asm__("" : "+r"(paletteBase) : "r"(p120)); /* DEBT(ORDER): sll paletteBase after sw 0x120 */
            paletteBase <<= 5;
            ((volatile ModelRenderScratch *)spr)->primitiveTag.registers = reglist;
            texTab = D_003F3900;
            MODEL_DRAW(spr)->tex0.words[1] = *(volatile u32 *)((u8 *)prim + offsetof(OmdPrimH, tex0.words[1])) + paletteBase; /* DEBT(ORDER): keep lw 0xC after sd 0x1F8 */
            {
                register u32 scrollU __asm__("$9") = opUvOffset(&reqBuf->uv.offset.u); /* DEBT(REG): preserve the UV input register across packet stores. */
                register u32 scrollV __asm__("$8") = opUvOffset(&reqBuf->uv.offset.v); /* DEBT(REG): preserve the UV input register across packet stores. */
                OP_MD_ENV_UV_SCROLL_AND_KICK(spr2, texTab, scrollU, scrollV);
            }
        }
        {
            register s32 c __asm__("$2");
            s32 litVal;
            register s32 pt __asm__("$3"); /* DEBT(REG): hold the signed type for the lighting branch in $3. */
            count = prim->pc;
            c = D_006F2E60.submittedQuads;
            litVal = OMD_GT4L;
            c += count;
            D_006F2E60.submittedQuads = c;
            pt = prim->ptype;
            prim++;
            if (pt == litVal) {
                goto lit_quad_tex;
            }
        }
        OP_MD_DRAW_DIRECT_QUAD_TEX(prim, count, spr2, vtxBuf, normBuf);
        goto next_prim;

    case 0x20:
        {
            register s32 cnt20 __asm__("$9") = prim->pc; /* DEBT(REG): carry the extended group count over the empty-group branch in $9. */
            if (cnt20 == 0) {
                prim += sizeof(OmdExtendedGroup) / sizeof(*prim);
                goto next_prim;
            }
            {
                u64 tag0 = 0x6025C00000008001ULL;
                register u64 reglist __asm__("$8") = 0x414141ULL; /* DEBT(REG): stage the GIF register list in $8 before the packet store. */
                MODEL_RENDER(spr)->primitiveTag.control = tag0;
                MODEL_RENDER(spr)->primitiveTag.registers = reglist;
            }
            OP_MD_KICK_STATE(spr2);
            {
                register OpDrawStats *st __asm__("$8"); /* DEBT(REG): retain the counter base in $8 during primitive setup. */
                register s32 c __asm__("$2");
                count = cnt20;
                st = &D_006F2E60;
                prim += sizeof(OmdExtendedGroup) / sizeof(*prim);
                __asm__ volatile("" : "+r"(st) : "r"(prim)); /* DEBT(ORDER): skip the extended header before updating the triangle count */
                c = st->submittedTriangles;
                st->submittedTriangles = c + count;
            }
        }
        OP_MD_DRAW_DIRECT_TRI_UNTEX_20(prim, count, spr2, vtxBuf, normBuf);
        goto next_prim;

    case 0x22:
        if (prim->pc == 0) {
            prim += sizeof(OmdExtendedGroup) / sizeof(*prim);
            goto next_prim;
        }
        {
            u64 reglist = 0x412412412ULL;
            register u64 tag0 __asm__("$5") = 0x902DC00000008001ULL; /* DEBT(REG): stage the GIF control word in $5 before the packet store. */
            MODEL_RENDER(spr)->primitiveTag.registers = reglist;
            MODEL_DRAW(spr)->tex0.words[0] = MODEL_TEX0_WORDS(prim)[0] + opTextureBase(&reqBuf->textureOffsets.base.texture);
            MODEL_RENDER(spr)->primitiveTag.control = tag0;
            MODEL_DRAW(spr)->tex0.words[1] = MODEL_TEX0_WORDS(prim)[1] + (opTextureBase(&reqBuf->textureOffsets.base.palette) << 5);
        }
        {
            register u32 *texTab __asm__("$9") = D_003F3900;
            u32 scrollU = opUvOffset(&reqBuf->uv.offset.u);
            u32 scrollV = opUvOffset(&reqBuf->uv.offset.v);
            OP_MD_OT_UV_SCROLL(spr2, texTab, scrollU, scrollV);
        }
        {
            register u64 g50 __asm__("$3") = 0x5000000000008001ULL;
            register u64 dma76 __asm__("$8") = 0x70000006ULL; /* DEBT(REG): stage the six-quadword DMA tag in t0 through packet setup. */
            register u64 p10 __asm__("$3");
            u64 six;
            MODEL_DRAW(spr)->dma[0] = dma76;
            MODEL_DRAW(spr)->gif[0] = g50;
            MODEL_EXTRA(spr)->primitive.data = ((OmdExtendedGroup *)prim)->primitive;
            p10 = ((OmdExtendedGroup *)prim)->tex0;
            if (p10 == 0) {
                p10 = ((ModelPackedTex *)spr)->tex0.data;
            }
            six = 6ULL;
            MODEL_EXTRA(spr)->tex0.data = p10;
            MODEL_EXTRA(spr)->tex0.reg = six;
        }
        {
            register u_long128 t9 __asm__("$25");
            __asm__("" : "=r"(t9) : "0"(normBuf)); /* DEBT(REG): spill $t9 across func_002B37A0 */
            savedT9 = t9;
        }
        func_002B37A0();
        OP_MD_KICK_STATE(spr2);
        {
            register OpDrawStats *st __asm__("$8"); /* DEBT(REG): retain the counter base in $8 during primitive setup. */
            register s32 c __asm__("$2");
            st = &D_006F2E60;
            count = prim->pc;
            prim += sizeof(OmdExtendedGroup) / sizeof(*prim);
            c = st->submittedTriangles;
            st->submittedTriangles = c + count;
        }
        OP_MD_DRAW_DIRECT_TRI_TEX_22(prim, count, spr2, vtxBuf);
        goto next_prim;

    lit_tri_untex:
        OP_MD_DRAW_DIRECT_TRI_UNTEX_LIT(prim, count, spr2, vtxBuf, normBuf);
        goto next_prim;

    lit_tri_tex:
        OP_MD_DRAW_DIRECT_TRI_TEX_LIT(prim, count, spr2, vtxBuf, normBuf);
        goto next_prim;

    lit_quad_untex:
        OP_MD_DRAW_DIRECT_QUAD_UNTEX_LIT(prim, count, spr2, vtxBuf, normBuf);
        goto next_prim;

    lit_quad_tex:
        OP_MD_DRAW_DIRECT_QUAD_TEX_LIT(prim, count, spr2, vtxBuf, normBuf);
        goto next_prim;

    default:
        break;
    }

    D_006F2E60.drawnTriangles += MODEL_RENDER(spr)->triangles;
    D_006F2E60.drawnQuads += MODEL_RENDER(spr)->quads;
    OP_MD_WAIT_GIF_DMA();
    __asm__("" : : "r"(omd), "r"(keepS0), "r"(keepS1), "r"(reqBuf)); /* DEBT(REG): keep $s2, $s0, $s1, $fp live */
    {
        register s32 idx __asm__("$2") = D_004F3F80;
        __asm__("" : "+r"(idx)); /* DEBT(TYPE): keep lb instead of lbu */
        D_004F3F80 = idx - 1;
    }
    return MODEL_RENDER(spr)->state.request.packet;
}

u8 *func_002C0068(OmdH *omdArg, OpMdDrawReq *reqArg)
{
    volatile u32 stackPad[40]; /* DEBT(PADDING): preserve original 0x130 leaf stack frame */
    register u8 *reqPtr __asm__("$14");
    register OmdH *omd __asm__("$15");
    register u32 keepS0 __asm__("$16");
    register u32 keepS1 __asm__("$17");
    register u32 keepS2 __asm__("$18");
    register s32 count __asm__("$19"); /* DEBT(REG): pass the primitive count to the VU loop in $19. */
    register u8 *vtxBuf __asm__("$20");
    register u8 *spr __asm__("$21");
    register OpMdDrawReq *reqBuf __asm__("$22");
    register u8 *fogBuf __asm__("$23");
    register OmdPrimH *prim __asm__("$24"); /* DEBT(REG): retain the advancing primitive cursor through the VU draw loop in $24. */
    register u8 *spr2 __asm__("$25");
    int spIdx;
    u8 *vbTmp;
    u8 *fbTmp;

    (void)stackPad;
    __asm__ volatile("" : "=r"(reqPtr), "=r"(omd), "=r"(keepS0), "=r"(keepS1), "=r"(keepS2)
                     : "0"(reqArg), "1"(omdArg));

    spIdx = D_004F3F80;
    {
        register u8 **spTab __asm__("$5") = D_00703F20.cursor; /* DEBT(REG): Keep the scratch stack base live through the cursor update. */
        u8 *nextSpr;
        spr = spTab[spIdx];
        spIdx++;
        D_004F3F80 = spIdx;
        spr2 = spr;
        nextSpr = spr + 0x1800;
        reqBuf = &MODEL_RENDER(spr)->state.request;
        __asm__("" : "+r"(spr2), "+r"(nextSpr), "+r"(reqBuf)); /* DEBT(ORDER): move $t9, addiu $v1 before addiu $s6 */
        spTab[spIdx] = nextSpr;
    }

    OP_MD_COPY_QW(reqBuf, reqPtr);
    OP_MD_COPY_QW(&MODEL_RENDER(spr)->state.request.uv, reqPtr + 0x10);
    OP_MD_COPY_QW(&MODEL_RENDER(spr)->state.request.matrix, reqPtr + 0x20);
    OP_MD_COPY_QW(&MODEL_RENDER(spr)->state.request.viewMatrix, reqPtr + 0x30);
    {
        register u8 *src4 __asm__("$5") = reqPtr + 0x40;
        OP_MD_COPY_QW(&MODEL_RENDER(spr)->state.request.x40, src4);
    }
    reqPtr = (u8 *)reqBuf;
    __asm__("" : "+r"(reqBuf)); /* DEBT(CSE): keep reqBuf in $s6 for 0x34/0x38 accesses */
    MMI_SQ_ZERO(0x1E0, spr2);

    {
        void *vp0 = (void *)reqBuf->geometry.tables.points;
        register void *vp __asm__("$3") = vp0; /* DEBT(REG): preserve the point override in v1 across the null test. */
        void *np;
        if (vp0 == 0) {
            register s32 vofs __asm__("$2") = omd->va; /* DEBT(REG): form the fallback address from the offset in v0. */
            vp = (u8 *)omd + vofs;
        }
        np = reqBuf->geometry.tables.normals;
        if (np == 0) {
            np = (u8 *)omd + omd->na;
        }
        reqBuf->geometry.tables.points = vp;
        reqBuf->geometry.tables.normals = np;
    }

    {
        register u32 col __asm__("$6") = reqBuf->color.packed; /* DEBT(REG): feed the VU0 color unpack from the original register. */
        OP_MD_UNPACK_COLOR(col);
    }
    OP_MD_STORE_COLOR(spr2);
    {
        register u32 *specPtr __asm__("$7") = &reqBuf->specular; /* DEBT(REG): unpack the specular word through the original argument register. */
        OP_MD_UNPACK_SPECULAR(specPtr, spr2);
    }

    {
        register u8 *vb __asm__("$13") = reqBuf->workBuffer;
        register u8 *fogTab __asm__("$12") = D_00703FA0;
        register s32 vc __asm__("$11");
        register u8 *fb __asm__("$11");
        GsEnvPacket *env0;
        GsEnvPacket *env1;
        register u64 g0 __asm__("$4"); /* DEBT(REG): form the GIF control word in a0 through packet setup. */
        register u64 d0 __asm__("$3");
        register u64 r118 __asm__("$5");
        register u64 r128 __asm__("$6"); /* DEBT(REG): hold the TEX0 register ID in a2 through packet setup. */

        MODEL_RENDER(spr)->vertices = vb;
        vc = omd->vc;
        fb = vb + (vc << 4);
        MODEL_RENDER(spr)->fog = fb;
        vbTmp = vb;
        OP_MD_TRANSFORM_VERTS_S16_FOG(omd, reqPtr, spr2, fogTab);
        __asm__ volatile("" : "+r"(fb), "+r"(g0) :  : "memory"); /* DEBT(REG): keep fb in $t3 across transform */
        fbTmp = fb;

        env0 = &D_006F2CE0;
        g0 = 0x4000000000008001ULL;
        d0 = 0x70000005ULL;
        MODEL_DRAW(spr)->gif[0] = g0;
        __asm__ volatile("" : "+r"(d0) : "r"(g0) : "memory"); /* DEBT(ORDER): build d0 before sd 0x110 */
        env1 = &D_006F2D90;
        r118 = 0xEEEEULL;
        r128 = 6ULL;
        MODEL_DRAW(spr)->dma[0] = d0;
        __asm__ volatile("" : "+r"(vtxBuf), "+r"(fogBuf) : "r"(env1) : "memory"); /* DEBT(ORDER): env1 lo after sd 0x100, before sd 0x118 */
        MODEL_DRAW(spr)->gif[1] = r118;
        vtxBuf = vbTmp;
        MODEL_DRAW(spr)->tex0.reg = r128;
        fogBuf = fbTmp;
        MODEL_DRAW(spr)->dma[1] = 0ULL;
        prim = (OmdPrimH *)((u8 *)omd + omd->pa);

        if ((s16)reqBuf->drawId != 0) {
            MODEL_DRAW(spr)->blend.alpha = MODEL_ALPHA(reqBuf);
            MODEL_DRAW(spr)->blend.fix = MODEL_ALPHA_FIX(reqBuf);
        } else {
            MODEL_DRAW(spr)->blend.alpha = omd->blend.bytes.alpha;
            MODEL_DRAW(spr)->blend.fix = omd->blend.bytes.alphafix;
        }
        MODEL_DRAW(spr)->blend.reg = 0x42ULL;
        if (reqBuf->flags & 8) {
            MODEL_COMPACT(spr)->zbuf = gsEnvQuad(&env1->zbuf);
        } else {
            MODEL_COMPACT(spr)->zbuf = gsEnvQuad(&env0->zbuf);
        }
        if (omd->flag & 4) {
            MODEL_COMPACT(spr)->clamp.data = 0ULL;
        } else {
            MODEL_COMPACT(spr)->clamp.data = 5ULL;
        }
        MODEL_COMPACT(spr)->clamp.reg = 8ULL;
    }

    OP_MD_LOAD_CLIP_BOUNDS(&D_004F43A0);

next_prim:
    switch (prim->ptype) {
    case OMD_G3:
        {
            u64 tag0 = 0x6035C00000008001ULL;
            register u64 reglist __asm__("$8"); /* DEBT(REG): stage the GIF register list in $8 before the packet store. */
            __asm__("" : "+r"(tag0), "+r"(reglist)); /* DEBT(ORDER): build tag0 before reglist */
            reglist = 0x414141ULL;
            MODEL_RENDER(spr)->primitiveTag.control = tag0;
            MODEL_RENDER(spr)->primitiveTag.registers = reglist;
        }
        OP_MD_KICK_STATE(spr2);
        count = prim->pc;
        {
            register OpDrawStats *st __asm__("$8") = &D_006F2E60; /* DEBT(REG): retain the counter base in $8 during primitive setup. */
            s32 c = st->submittedTriangles;
            st->submittedTriangles = c + count;
        }
        prim++;
        OP_MD_DRAW_FOG_TRI_UNTEX(prim, count, spr2, vtxBuf, fogBuf);
        goto next_prim;

    case OMD_GT3:
        MODEL_RENDER(spr)->primitiveTag.control = 0x903DC00000008001ULL;
        MODEL_DRAW(spr)->tex0.words[0] = MODEL_TEX0_WORDS(prim)[0] + opTextureBase(&reqBuf->textureOffsets.base.texture);
        MODEL_RENDER(spr)->primitiveTag.registers = 0x412412412ULL;
        MODEL_DRAW(spr)->tex0.words[1] = MODEL_TEX0_WORDS(prim)[1] + (opTextureBase(&reqBuf->textureOffsets.base.palette) << 5);
        {
            register u32 *texTab __asm__("$19") = D_003F3900;
            register u32 scrollU __asm__("$9") = opUvOffset(&reqBuf->uv.offset.u); /* DEBT(REG): preserve the UV input register across packet stores. */
            register u32 scrollV __asm__("$8") = opUvOffset(&reqBuf->uv.offset.v); /* DEBT(REG): preserve the UV input register across packet stores. */
            OP_MD_ENV_UV_SCROLL_AND_KICK(spr2, texTab, scrollU, scrollV);
        }
        count = prim->pc;
        {
            register OpDrawStats *st __asm__("$8") = &D_006F2E60; /* DEBT(REG): retain the counter base in $8 during primitive setup. */
            s32 c = st->submittedTriangles;
            st->submittedTriangles = c + count;
        }
        prim++;
        OP_MD_DRAW_FOG_TRI_TEX(prim, count, spr2, vtxBuf, fogBuf);
        goto next_prim;

    case OMD_G4:
        {
            u64 tag0 = 0x8036400000008001ULL;
            register u64 reglist __asm__("$8"); /* DEBT(REG): stage the GIF register list in $8 before the packet store. */
            __asm__("" : "+r"(tag0), "+r"(reglist)); /* DEBT(ORDER): build tag0 before reglist */
            reglist = 0x41414141ULL;
            MODEL_RENDER(spr)->primitiveTag.control = tag0;
            MODEL_RENDER(spr)->primitiveTag.registers = reglist;
        }
        OP_MD_KICK_STATE(spr2);
        count = prim->pc;
        {
            s32 c = D_006F2E60.submittedQuads;
            prim++;
            D_006F2E60.submittedQuads = c + count;
        }
        OP_MD_DRAW_FOG_QUAD_UNTEX(prim, count, spr2, vtxBuf, fogBuf);
        goto next_prim;

    case OMD_GT4:
        MODEL_RENDER(spr)->primitiveTag.control = 0xC03E400000008001ULL;
        MODEL_DRAW(spr)->tex0.words[0] = MODEL_TEX0_WORDS(prim)[0] + opTextureBase(&reqBuf->textureOffsets.base.texture);
        MODEL_RENDER(spr)->primitiveTag.registers = 0x412412412412ULL;
        MODEL_DRAW(spr)->tex0.words[1] = MODEL_TEX0_WORDS(prim)[1] + (opTextureBase(&reqBuf->textureOffsets.base.palette) << 5);
        {
            register u32 *texTab __asm__("$19") = D_003F3900;
            register u32 scrollU __asm__("$9") = opUvOffset(&reqBuf->uv.offset.u); /* DEBT(REG): preserve the UV input register across packet stores. */
            register u32 scrollV __asm__("$8") = opUvOffset(&reqBuf->uv.offset.v); /* DEBT(REG): preserve the UV input register across packet stores. */
            OP_MD_ENV_UV_SCROLL_AND_KICK(spr2, texTab, scrollU, scrollV);
        }
        count = prim->pc;
        {
            s32 c = D_006F2E60.submittedQuads;
            prim++;
            D_006F2E60.submittedQuads = c + count;
        }
        OP_MD_DRAW_FOG_QUAD_TEX(prim, count, spr2, vtxBuf, fogBuf);
        goto next_prim;

    default:
        break;
    }

    D_006F2E60.drawnTriangles += MODEL_RENDER(spr)->triangles;
    D_006F2E60.drawnQuads += MODEL_RENDER(spr)->quads;
    OP_MD_WAIT_GIF_DMA();
    __asm__("" : : "r"(keepS0), "r"(keepS1), "r"(keepS2)); /* DEBT(REG): keep $s0..$s2 live */
    {
        register s32 idx __asm__("$2") = D_004F3F80;
        __asm__("" : "+r"(idx)); /* DEBT(TYPE): keep lb instead of lbu */
        D_004F3F80 = idx - 1;
    }
    return MODEL_RENDER(spr)->state.request.packet;
}

u8 *func_002C19A0(OmdH *omdArg, OpMdDrawReq *reqArg)
{
    register float *mtx __asm__("$16"); /* DEBT(REG): Keep the clip matrix in s0 through the view transform. */
    OmdH *omd = omdArg;
    register u8 *vertSrc __asm__("$18");
    register s32 count __asm__("$19"); /* DEBT(REG): pass the primitive count to the VU loop in $19. */
    register u8 *spr2 __asm__("$20");
    register u8 *spr __asm__("$21");
    register OpMdDrawReq *reqBuf __asm__("$22");
    register u32 keepS7 __asm__("$23");
    register OmdPrimH *prim __asm__("$24"); /* DEBT(REG): retain the advancing primitive cursor through the VU draw loop in $24. */
    register u8 *rawVtxBuf __asm__("$25");
    register u32 keepS0 __asm__("$16");
    register u32 keepS1 __asm__("$17");
    register u32 keepS2 __asm__("$18");
    int spIdx;

    __asm__ volatile("" : : : "memory"); /* DEBT(ORDER): keep prologue saves before body */

    spIdx = D_004F3F80;
    {
        register u8 **spTab __asm__("$6") = D_00703F20.cursor; /* DEBT(REG): Keep the scratch stack base live through the cursor update. */
        u8 *nextSpr;
        spr = spTab[spIdx];
        spIdx++;
        D_004F3F80 = spIdx;
        spr2 = spr;
        nextSpr = spr + 0x1800;
        reqBuf = &MODEL_RENDER(spr)->state.request;
        __asm__("" : "+r"(spr2), "+r"(nextSpr), "+r"(reqBuf)); /* DEBT(ORDER): move $s4, addiu $v1 before addiu $s6 */
        spTab[spIdx] = nextSpr;
    }

    {
        u8 *reqPtr = (u8 *)reqArg;
        OP_MD_COPY_QW(reqBuf, reqPtr);
        OP_MD_COPY_QW(&MODEL_RENDER(spr)->state.request.uv, reqPtr + 0x10);
        OP_MD_COPY_QW(&MODEL_RENDER(spr)->state.request.matrix, reqPtr + 0x20);
        OP_MD_COPY_QW(&MODEL_RENDER(spr)->state.request.viewMatrix, reqPtr + 0x30);
        {
            u8 *src4 = reqPtr + 0x40;
            OP_MD_COPY_QW(&MODEL_RENDER(spr)->state.request.x40, src4);
        }
    }
    MMI_SQ_ZERO(0x1E0, spr2);

    {
        u8 *vs = (void *)reqBuf->geometry.tables.points;
        vertSrc = vs;
        if (vs == 0) {
            register s32 vofs __asm__("$2") = omd->va; /* DEBT(REG): load the relative offset in v0 before forming the vertex source. */
            vertSrc = (u8 *)omd + vofs;
        }
    }
    {
        u8 *normSrc = reqBuf->geometry.tables.normals;
        if (normSrc == 0) {
            normSrc = (u8 *)omd + omd->na;
        }
        reqBuf->geometry.tables.normals = normSrc;
    }
    reqBuf->geometry.tables.points = (T6_LtPt *)vertSrc;

    {
        register u32 col __asm__("$15") = reqBuf->color.packed; /* DEBT(REG): feed the VU0 color unpack from the original register. */
        OP_MD_UNPACK_COLOR(col);
    }
    OP_MD_STORE_COLOR(spr2);
    {
        register u32 *specPtr __asm__("$6") = &reqBuf->specular; /* DEBT(REG): unpack the specular word through the original argument register. */
        OP_MD_UNPACK_SPECULAR(specPtr, spr2);
    }

    mtx = MODEL_RENDER(spr)->clipMatrix.values;
    __asm__("" : "+r"(mtx)); /* DEBT(REG): keep mtx in $s0 */
    {
        float one = 1.0f;
        op_unit_m(mtx);
        MODEL_RENDER(spr)->clipMatrix.values[0] = one;
        mtx[5] = one;
        mtx[11] = one;
        mtx[15] = 0.0f;
        {
            float f1 = 1.000030517578125f;
            register float f0 __asm__("$f0") = -2.000030517578125f; /* DEBT(REG): Stage the clip transform Z translation in f0. */
            mtx[10] = f1;
            mtx[14] = f0;
        }
        func_002B56D8(mtx, mtx, reqBuf->viewMatrix);
    }

    {
        register u8 *scrBuf __asm__("$7") = reqBuf->workBuffer;
        register u32 zBias __asm__("$15") = 0;
        register u8 *mvp __asm__("$8") = reqBuf->matrix;
        register s32 vcnt __asm__("$14");
        register u8 *rawBuf __asm__("$6");
        register u8 *clipBuf __asm__("$9");
        register s32 primOfs __asm__("$16"); /* DEBT(REG): keep the header offset live until the buffers are ready in $16. */
        register u8 *rawOut __asm__("$14");
        u32 gsFlag;

        MODEL_RENDER(spr)->normals = scrBuf;
        {
            u_long128 q0;
            u_long128 q1;
            register s32 sh4 __asm__("$3");
            register s32 sh5 __asm__("$4");
            q0 = *(u_long128 *)(mvp + 0x00);
            vcnt = omd->vc;
            __asm__ volatile("" : "+r"(q0) : "r"(vcnt)); /* DEBT(ORDER): lh vcnt before sq 0x240 */
            /* DEBT(CAST): Direct member writes move the third row ahead of the model header load. */
            *(u_long128 *)(spr + offsetof(ModelRenderScratch, modelMatrix.row[0])) = q0;
            sh4 = vcnt << 4;
            sh5 = vcnt << 5;
            q1 = *(u_long128 *)(mvp + 0x10);
            __asm__ volatile("" : "+r"(q1) : : "memory"); /* DEBT(ORDER): lq 0x10 before addu */
            rawBuf = scrBuf + sh4;
            clipBuf = scrBuf + sh5;
            MODEL_RENDER(spr)->vertices = rawBuf;
            __asm__ volatile("" : "+r"(q1) : "r"(rawBuf) : "memory"); /* DEBT(ORDER): sw 0x394 before sq 0x250 */
            *(u_long128 *)(spr + offsetof(ModelRenderScratch, modelMatrix.row[1])) = q1;
            MODEL_RENDER(spr)->clip = clipBuf;
        }
        __asm__ volatile("" : "+r"(rawBuf), "+r"(clipBuf) : : "memory"); /* DEBT(ORDER): finish buffer ptrs */
        *(u_long128 *)(spr + offsetof(ModelRenderScratch, modelMatrix.row[2])) = *(u_long128 *)(mvp + 0x20);
        {
            u32 rf = reqBuf->flags;
            u32 of = omd->flag;
            *(u_long128 *)(spr + offsetof(ModelRenderScratch, modelMatrix.row[3])) = *(u_long128 *)(mvp + 0x30);
            if ((rf | of) & 0x400) {
                register float *clipMtx __asm__("$3") = mtx; /* DEBT(REG): Supply the clip transform in v1 to the VU block. */
                register u8 *src __asm__("$13") = vertSrc;
                register u8 *dstScr __asm__("$12") = scrBuf;
                register u8 *dstClip __asm__("$11") = clipBuf;
                register u8 *dstRaw __asm__("$10") = rawBuf;
                OP_MD_LOAD_CLIP_MTX(mvp, clipMtx, zBias);
                if (vcnt <= 0) {
                    goto f32_zero;
                }
                {
                    s32 n = vcnt;
                    primOfs = omd->pa;
                    rawOut = rawBuf;
                    gsFlag = reqBuf->drawId;
                    __asm__("" : : "r"(primOfs), "r"(rawOut), "r"(gsFlag)); /* DEBT(ORDER): load before F32 loop */
                    do {
                        OP_MD_TRANSFORM_CLIP_VERT_F32(src, dstScr, dstRaw, dstClip);
                        src += 0x10;
                        dstScr += 0x10;
                        dstRaw += 0x10;
                        dstClip += 0x10;
                        n--;
                    } while (n > 0);
                    goto setup_gs;
                }
            } else {
                register float *clipMtx __asm__("$3") = mtx; /* DEBT(REG): Supply the clip transform in v1 to the VU block. */
                register u8 *src __asm__("$13") = vertSrc;
                register u8 *dstScr __asm__("$12") = scrBuf;
                register u8 *dstClip __asm__("$11") = clipBuf;
                register u8 *dstRaw __asm__("$10") = rawBuf;
                register s32 n __asm__("$3");
                OP_MD_LOAD_CLIP_MTX(mvp, clipMtx, zBias);
                n = vcnt;
                __asm__("" : "+r"(dstRaw)); /* DEBT(REG): keep dstRaw in $t2 */
                rawOut = dstRaw;
                if (n <= 0) {
                    goto s16_zero;
                }
                primOfs = omd->pa;
                gsFlag = reqBuf->drawId;
                __asm__("" : : "r"(primOfs), "r"(rawOut), "r"(gsFlag)); /* DEBT(ORDER): load before S16 loop */
                do {
                    OP_MD_TRANSFORM_CLIP_VERT_S16(src, dstScr, dstRaw, dstClip);
                    src += 0x6;
                    dstScr += 0x10;
                    dstRaw += 0x10;
                    dstClip += 0x10;
                    n--;
                } while (n > 0);
                goto setup_gs;
            }
        }

    f32_zero:
        rawOut = rawBuf;
        primOfs = omd->pa;
        __asm__("" : "+r"(primOfs) : "r"(rawOut)); /* DEBT(ORDER): keep move t6 before lw s0 */
        __asm__("" : "+r"(reqBuf) : "r"(primOfs)); /* DEBT(ORDER): schedule lhu t7 after lui s3/s2 so only lui fp cross-jumps */
        gsFlag = reqBuf->drawId;
        goto setup_gs;

    s16_zero:
        primOfs = omd->pa;
        rawOut = rawBuf;
        gsFlag = reqBuf->drawId;

    setup_gs:
        {
            u64 dma75 = 0x70000005ULL;
            u64 g40 = 0x4000000000008001ULL;
            u64 regE = 0xEEEEULL;
            u64 six = 6ULL;
            GsEnvPacket *pCE0;
            GsEnvPacket *pD90;
            ModelClipData *clipTab;
            __asm__ volatile("" : "+r"(primOfs), "+r"(dma75), "+r"(g40), "+r"(regE), "+r"(six)); /* DEBT(ORDER): keep constants and prim in setup_gs */
            prim = (OmdPrimH *)((u8 *)omd + primOfs);
            __asm__("" : "+r"(prim)); /* DEBT(ORDER): emit addu $t8 before addiu pCE0/pD90 */
            rawVtxBuf = rawOut;
            pCE0 = &D_006F2CE0;
            pD90 = &D_006F2D90;
            MODEL_DRAW(spr)->dma[0] = dma75;
            /* DEBT(ORDER): Three references raise the clip address priority above the scratch index. */
            __asm__ volatile("" : : "m"(D_004F43A0.vif[0]), "m"(D_004F43A0.vif[0]),
                                   "m"(D_004F43A0.vif[0]));
            /* DEBT(FAKE): 31 empty statements extend the live range so GCC assigns fp to the clip address. */
#define PAD10 __asm__ volatile(""); __asm__ volatile(""); __asm__ volatile(""); __asm__ volatile(""); __asm__ volatile(""); \
              __asm__ volatile(""); __asm__ volatile(""); __asm__ volatile(""); __asm__ volatile(""); __asm__ volatile("");
            PAD10 PAD10 PAD10 __asm__ volatile("");
#undef PAD10
            MODEL_DRAW(spr)->gif[0] = g40;
            MODEL_DRAW(spr)->gif[1] = regE;
            MODEL_DRAW(spr)->tex0.reg = six;
            MODEL_DRAW(spr)->dma[1] = 0ULL;
            if (gsFlag != 0) {
                MODEL_DRAW(spr)->blend.alpha = MODEL_ALPHA(reqBuf);
                MODEL_DRAW(spr)->blend.fix = MODEL_ALPHA_FIX(reqBuf);
            } else {
                MODEL_DRAW(spr)->blend.alpha = omd->blend.bytes.alpha;
                MODEL_DRAW(spr)->blend.fix = omd->blend.bytes.alphafix;
            }
            MODEL_DRAW(spr)->blend.reg = 0x42ULL;
            if (reqBuf->flags & 8) {
                MODEL_COMPACT(spr)->zbuf = gsEnvQuad(&pD90->zbuf);
            } else {
                MODEL_COMPACT(spr)->zbuf = gsEnvQuad(&pCE0->zbuf);
            }
            if (omd->flag & 4) {
                MODEL_COMPACT(spr)->clamp.data = 0ULL;
            } else {
                MODEL_COMPACT(spr)->clamp.data = 5ULL;
            }
            MODEL_COMPACT(spr)->clamp.reg = 8ULL;
            clipTab = &D_004F43A0;
            OP_MD_LOAD_CLIP_BOUNDS(clipTab);
        }
    }
    __asm__("" : "=r"(keepS0), "=r"(keepS1), "=r"(keepS2)); /* DEBT(REG): occupy $s0-$s2 across switch */

next_prim:
    switch (prim->ptype) {
    case OMD_G3:
    case OMD_G3L:
        {
            register u64 reglist __asm__("$8") = 0x41ULL; /* DEBT(REG): stage the GIF register list in $8 before the packet store. */
            u64 tag0 = 0x2025C00000008000ULL;
            u64 tag1 = 0x2026C00000008000ULL;
            MODEL_RENDER(spr)->primitiveTag.control = tag0;
            MODEL_RENDER(spr)->clipTag.control = tag1;
            MODEL_RENDER(spr)->primitiveTag.registers = reglist;
            MODEL_RENDER(spr)->clipTag.registers = reglist;
        }
        OP_MD_KICK_STATE(spr2);
        count = prim->pc;
        {
            register OpDrawStats *st __asm__("$8") = &D_006F2E60; /* DEBT(REG): retain the counter base in $8 during primitive setup. */
            s32 c = st->submittedTriangles;
            prim++;
            st->submittedTriangles = c + count;
        }
        OP_MD_DRAW_CLIP_TRI_UNTEX(prim, count, spr2, rawVtxBuf);
        goto next_prim;

    case OMD_GT3:
    case OMD_GT3L:
        {
            register u32 p120 __asm__("$2") = MODEL_TEX0_WORDS(prim)[0]; /* DEBT(REG): keep the low TEX0 word in v0 through packet setup. */
            u64 reglist;
            u32 textureBase;
            register u64 tag0 __asm__("$5"); /* DEBT(REG): stage the GIF control word in $5 before the packet store. */
            u32 paletteBase;
            u64 tag1;
            register u32 *texTab __asm__("$19");
            reglist = 0x412ULL;
            textureBase = opTextureBase(&reqBuf->textureOffsets.base.texture);
            __asm__("" : "+r"(reglist), "+r"(textureBase) : "r"(p120)); /* DEBT(ORDER): build reglist before textureBase */
            tag0 = 0x302DC00000008000ULL;
            paletteBase = opTextureBase(&reqBuf->textureOffsets.base.palette);
            tag1 = 0x302EC00000008000ULL;
            __asm__("" : "+r"(paletteBase), "+r"(tag1) : "r"(tag0)); /* DEBT(ORDER): load paletteBase before tag1 */
            p120 += textureBase;
            __asm__ volatile("" : "+r"(p120) : "r"(tag1)); /* DEBT(ORDER): compute p120 before texTab */
            MODEL_DRAW(spr)->tex0.words[0] = p120;
            paletteBase <<= 5;
            MODEL_RENDER(spr)->primitiveTag.control = tag0;
            texTab = D_003F3900;
            __asm__("" : "+r"(texTab) : "r"(paletteBase) : "memory"); /* DEBT(ORDER): texTab lo after sd 0x1F0, sll before addiu */
            ((volatile ModelRenderScratch *)spr)->clipTag.control = tag1; /* DEBT(ORDER): keep sd 0x280, 0x288, 0x1F8 in order */
            ((volatile ModelRenderScratch *)spr)->clipTag.registers = reglist;
            MODEL_DRAW(spr)->tex0.words[1] = MODEL_TEX0_WORDS(prim)[1] + paletteBase;
            ((volatile ModelRenderScratch *)spr)->primitiveTag.registers = reglist;
            {
                register u32 scrollU __asm__("$9") = opUvOffset(&reqBuf->uv.offset.u); /* DEBT(REG): preserve the UV input register across packet stores. */
                register u32 scrollV __asm__("$8") = opUvOffset(&reqBuf->uv.offset.v); /* DEBT(REG): preserve the UV input register across packet stores. */
                OP_MD_ENV_UV_SCROLL_AND_KICK(spr2, texTab, scrollU, scrollV);
            }
        }
        count = prim->pc;
        {
            register OpDrawStats *st __asm__("$8") = &D_006F2E60; /* DEBT(REG): retain the counter base in $8 during primitive setup. */
            s32 c = st->submittedTriangles;
            prim++;
            st->submittedTriangles = c + count;
        }
        OP_MD_DRAW_CLIP_TRI_TEX(prim, count, spr2, rawVtxBuf);
        goto next_prim;

    case OMD_G4:
    case OMD_G4L:
        {
            register u64 reglist __asm__("$8") = 0x41ULL; /* DEBT(REG): stage the GIF register list in $8 before the packet store. */
            u64 tag0 = 0x2026400000008000ULL;
            u64 tag1 = 0x2026C00000008000ULL;
            MODEL_RENDER(spr)->primitiveTag.control = tag0;
            MODEL_RENDER(spr)->clipTag.control = tag1;
            MODEL_RENDER(spr)->primitiveTag.registers = reglist;
            MODEL_RENDER(spr)->clipTag.registers = reglist;
        }
        OP_MD_KICK_STATE(spr2);
        count = prim->pc;
        {
            s32 c = D_006F2E60.submittedQuads;
            prim++;
            D_006F2E60.submittedQuads = c + count;
        }
        OP_MD_DRAW_CLIP_QUAD_UNTEX(prim, count, spr2, rawVtxBuf);
        goto next_prim;

    case OMD_GT4:
    case OMD_GT4L:
        {
            register u32 p120 __asm__("$2") = MODEL_TEX0_WORDS(prim)[0]; /* DEBT(REG): keep the low TEX0 word in v0 through packet setup. */
            u64 reglist;
            u32 textureBase;
            register u64 tag0 __asm__("$5"); /* DEBT(REG): stage the GIF control word in $5 before the packet store. */
            u32 paletteBase;
            u64 tag1;
            register u32 *texTab __asm__("$19");
            reglist = 0x412ULL;
            textureBase = opTextureBase(&reqBuf->textureOffsets.base.texture);
            __asm__("" : "+r"(reglist), "+r"(textureBase) : "r"(p120)); /* DEBT(ORDER): build reglist before textureBase */
            tag0 = 0x302E400000008000ULL;
            paletteBase = opTextureBase(&reqBuf->textureOffsets.base.palette);
            tag1 = 0x302EC00000008000ULL;
            __asm__("" : "+r"(paletteBase), "+r"(tag1) : "r"(tag0)); /* DEBT(ORDER): load paletteBase before tag1 */
            p120 += textureBase;
            __asm__ volatile("" : "+r"(p120) : "r"(tag1)); /* DEBT(ORDER): compute p120 before texTab */
            MODEL_DRAW(spr)->tex0.words[0] = p120;
            paletteBase <<= 5;
            MODEL_RENDER(spr)->primitiveTag.control = tag0;
            texTab = D_003F3900;
            __asm__("" : "+r"(texTab) : "r"(paletteBase) : "memory"); /* DEBT(ORDER): texTab lo after sd 0x1F0, sll before addiu */
            ((volatile ModelRenderScratch *)spr)->clipTag.control = tag1; /* DEBT(ORDER): keep sd 0x280, 0x288, 0x1F8 in order */
            ((volatile ModelRenderScratch *)spr)->clipTag.registers = reglist;
            MODEL_DRAW(spr)->tex0.words[1] = MODEL_TEX0_WORDS(prim)[1] + paletteBase;
            ((volatile ModelRenderScratch *)spr)->primitiveTag.registers = reglist;
            {
                register u32 scrollU __asm__("$9") = opUvOffset(&reqBuf->uv.offset.u); /* DEBT(REG): preserve the UV input register across packet stores. */
                register u32 scrollV __asm__("$8") = opUvOffset(&reqBuf->uv.offset.v); /* DEBT(REG): preserve the UV input register across packet stores. */
                OP_MD_ENV_UV_SCROLL_AND_KICK(spr2, texTab, scrollU, scrollV);
            }
        }
        count = prim->pc;
        {
            s32 c = D_006F2E60.submittedQuads;
            prim++;
            D_006F2E60.submittedQuads = c + count;
        }
        OP_MD_DRAW_CLIP_QUAD_TEX(prim, count, spr2, rawVtxBuf);
        goto next_prim;

    default:
        break;
    }

    D_006F2E60.drawnTriangles += MODEL_RENDER(spr)->triangles;
    D_006F2E60.drawnQuads += MODEL_RENDER(spr)->quads;
    OP_MD_WAIT_GIF_DMA();
    __asm__("" : : "r"(keepS0), "r"(keepS1), "r"(keepS2), "r"(keepS7)); /* DEBT(REG): occupy $s0-$s2/$s7 across switch */
    {
        s32 idx = D_004F3F80;
        D_004F3F80 = idx - 1;
    }
    return MODEL_RENDER(spr)->state.request.packet;
}

u8 *op_md_one8(OmdH *omdArg, OpMdDrawReq *reqArg)
{
    u32 stackPad[8]; /* DEBT(PADDING): preserve original 0x140 stack frame */
    u8 mtxBuf[0x80];
    u8 *reqPtr = (u8 *)reqArg;
    register u32 keepS1 __asm__("$17");
    register OmdH *omd __asm__("$18");
    register u8 *spr2 __asm__("$19");
    register u8 *vtxBuf __asm__("$20");
    u8 *spr;
    OpMdDrawReq *reqBuf;
    u8 *normBuf;
    s32 count;
    OmdPrimH *prim;
    register u32 keepS0 __asm__("$16");
    int spIdx;

    (void)stackPad;
    __asm__("" : "=r"(omd) : "0"(omdArg)); /* DEBT(REG): pin $s2 */

    if (op_md_packet_size_check(omdArg, reqArg->packet, 1) != 0) {
        return reqArg->packet;
    }
    __asm__ volatile("" : "=r"(keepS1) : : "memory"); /* DEBT(REG): save $s1 and keep beqz delay slot nop */

    spIdx = D_004F3F80;
    {
        u8 **spTab = D_00703F20.cursor;
        register u8 *nextSpr __asm__("$3"); /* DEBT(REG): Reuse v1 for the next scratch cursor before publishing it. */
        spr = spTab[spIdx];
        spIdx++;
        D_004F3F80 = spIdx;
        nextSpr = spr + 0x2800;
        spr2 = spr;
        reqBuf = &MODEL_RENDER(spr)->state.request;
        __asm__("" : "+r"(spr2), "+r"(reqBuf)); /* DEBT(ORDER): move $s3 before addiu $s6 */
        spTab[spIdx] = nextSpr;
    }

    OP_MD_COPY_QW(reqBuf, reqPtr);
    OP_MD_COPY_QW(&MODEL_RENDER(spr)->state.request.uv, reqPtr + 0x10);
    OP_MD_COPY_QW(&MODEL_RENDER(spr)->state.request.matrix, reqPtr + 0x20);
    OP_MD_COPY_QW(&MODEL_RENDER(spr)->state.request.viewMatrix, reqPtr + 0x30);
    {
        u8 *src4 = reqPtr + 0x40;
        OP_MD_COPY_QW(&MODEL_RENDER(spr)->state.request.x40, src4);
    }
    reqPtr = (u8 *)reqBuf;
    __asm__("" : "+r"(reqBuf)); /* DEBT(CSE): keep reqBuf in $s6 */
    MMI_SQ_ZERO(0x1E0, spr2);
    {
        register u32 p34 __asm__("$2") = (u32)reqBuf->packet;
        u32 mask = 0x0FFFFFC0;
        void *points = reqBuf->geometry.tables.points;
        p34 = (p34 + 0x3F) & mask;
        reqBuf->packet = (u8 *)p34;
        OP_MD_RESOLVE_GEOMETRY(reqBuf, omd, points);
    }

    {
        register u32 col __asm__("$6") = reqBuf->color.packed; /* DEBT(REG): feed the VU0 color unpack from the original register. */
        OP_MD_UNPACK_COLOR(col);
    }
    OP_MD_STORE_COLOR(spr2);
    {
        register u32 *specPtr __asm__("$7") = &reqBuf->specular; /* DEBT(REG): unpack the specular word through the original argument register. */
        OP_MD_UNPACK_SPECULAR(specPtr, spr2);
    }

    {
        register s32 vc __asm__("$2") = omd->vc;
        register u8 *vb __asm__("$12") = reqBuf->workBuffer;
        u8 *nb = vb + (vc << 4);
        u32 flags;
        register u8 *vbOut __asm__("$14");
        register u8 *nbOut __asm__("$12");
        register s32 primOfs __asm__("$11"); /* DEBT(REG): keep the header offset live until the buffers are ready in $11. */
        u32 blendVal;
        MODEL_RENDER(spr)->vertices = vb;
        MODEL_RENDER(spr)->normals = nb;
        __asm__ volatile("" : "+r"(vb), "+r"(nb) : : "memory"); /* DEBT(ORDER): store 0x394/0x390 before loading flags */
        flags = reqBuf->flags;
        if (!(flags & 0x40)) {
            OP_MD_TRANSFORM_VERTS_ONE8(omd, reqPtr, spr2);
            if (omd->nc == 0) {
                goto no_light;
            }
            {
                register u32 f20 __asm__("$2") = flags & 0x20;
                if (f20 != 0) {
                    goto no_light;
                }
            }
            {
                register u8 *nbDst __asm__("$17") = nb;
                func_002D0AF0(mtxBuf, reqBuf->lightPositions, reqBuf->localMatrix);
                OP_MD_LOAD_LIGHT_MATRICES(mtxBuf, reqBuf);
                {
                    register s32 ncnt __asm__("$24") = omd->nc;
                    u8 *nsrc = reqBuf->geometry.tables.normals;
                    if (ncnt > 0) {
                        vbOut = MODEL_RENDER(spr)->vertices;
                        nbOut = MODEL_RENDER(spr)->normals;
                        primOfs = omd->pa;
                        blendVal = reqBuf->drawId;
                        do {
                            OP_MD_LIGHT_NORMAL_S16(nsrc, nbDst);
                            nbDst += 0x10;
                            nsrc += 6;
                            ncnt--;
                        } while (ncnt > 0);
                        goto gs_setup;
                    }
                }
                goto reload_gs;
            }
        } else {
            if (reqBuf->secondMatrix == 0) {
                reqBuf->secondMatrix = reqBuf->matrix;
            }
            func_002D14D8(omd, reqBuf, spr);
            goto reload_gs;
        }
    no_light:
        vbOut = vb;
        primOfs = omd->pa;
        nbOut = nb;
        __asm__("" : "+r"(nbOut), "+r"(reqBuf)); /* DEBT(ORDER): schedule lui $t7/$t5 before lhu $t2 */
        blendVal = reqBuf->drawId;
        goto gs_setup;
    reload_gs:
        vbOut = MODEL_RENDER(spr)->vertices;
        nbOut = MODEL_RENDER(spr)->normals;
        primOfs = omd->pa;
        blendVal = reqBuf->drawId;

    gs_setup:
        {
            GsEnvPacket *env0;
            GsEnvPacket *env1;
            u64 c20 = 0x20000000ULL;
            u64 g0 = 0x5000000000008001ULL;
            u64 e5 = 0xEEEEEULL;
            u64 c6 = 6ULL;

            __asm__("" : "+r"(c20), "+r"(g0), "+r"(e5), "+r"(c6), "+r"(primOfs)); /* DEBT(ORDER): build 4 constants before moves & keep addu in gs_setup */
            vtxBuf = vbOut;
            normBuf = nbOut;
            prim = (OmdPrimH *)((u8 *)omd + primOfs);
            __asm__("" : "+r"(vtxBuf), "+r"(normBuf), "+r"(prim)); /* DEBT(ORDER): moves/addu before env0/env1 lo */
            env0 = &D_006F2CE0;
            env1 = &D_006F2D90;
            __asm__("" : "+r"(env0), "+r"(env1)); /* DEBT(ORDER): finish env0/env1 before stores */
            MODEL_DRAW(spr)->dma[0] = c20;
            MODEL_DRAW(spr)->gif[0] = g0;
            MODEL_DRAW(spr)->gif[1] = e5;
            MODEL_DRAW(spr)->tex0.reg = c6;
            MODEL_DRAW(spr)->dma[1] = 0ULL;

            if (blendVal != 0) {
                MODEL_DRAW(spr)->blend.alpha = MODEL_ALPHA(reqBuf);
                MODEL_DRAW(spr)->blend.fix = MODEL_ALPHA_FIX(reqBuf);
            } else {
                MODEL_DRAW(spr)->blend.alpha = omd->blend.bytes.alpha;
                MODEL_DRAW(spr)->blend.fix = omd->blend.bytes.alphafix;
            }
            MODEL_DRAW(spr)->blend.reg = 0x42ULL;
            MODEL_FULL(spr)->test = gsEnvQuad(&env1->test);
            if (reqBuf->flags & 8) {
                MODEL_FULL(spr)->zbuf = gsEnvQuad(&env1->zbuf);
            } else {
                MODEL_FULL(spr)->zbuf = gsEnvQuad(&env0->zbuf);
            }
            if (omd->flag & 4) {
                MODEL_FULL(spr)->clamp.data = 0ULL;
            } else {
                MODEL_FULL(spr)->clamp.data = 5ULL;
            }
            {
                register u64 g2e0 __asm__("$3") = 0x1000000000008001ULL;
                u64 c8;
                register u64 ce __asm__("$4");
                ModelClipData *clipTab;
                __asm__("" : "+r"(g2e0)); /* DEBT(ORDER): build g2e0 before c8 */
                c8 = 8ULL;
                __asm__("" : "+r"(c8)); /* DEBT(ORDER): build c8 before sd 0x2E0 */
                MODEL_RENDER(spr)->adTag.control = g2e0;
                __asm__ volatile("" : : : "memory"); /* DEBT(ORDER): sd 0x2E0 before ce */
                ce = 0xEULL;
                __asm__("" : "+r"(ce)); /* DEBT(ORDER): build ce before sd 0x168 */
                MODEL_FULL(spr)->clamp.reg = c8;
                __asm__ volatile("" : "+r"(ce) : : "memory"); /* DEBT(ORDER): sd 0x168 before clipTab */
                clipTab = &D_004F43A0;
                __asm__("" : "+r"(clipTab), "+r"(ce)); /* DEBT(ORDER): build clipTab before sd 0x2E8 */
                MODEL_RENDER(spr)->adTag.registers = ce;
                OP_MD_LOAD_CLIP_BOUNDS(clipTab);
                {
                    register u8 *otPtr __asm__("$8") = D_006F3B20;
                    MODEL_RENDER(spr)->orderingTable = otPtr;
                }
                __asm__("" : : "m"(D_006F3B20[0])); /* DEBT(REG): break 6==6 tie so D_006F3B20 wins $s0 over D_004F43A0 */
            }
        }
    }
    __asm__("" : "=r"(keepS0)); /* DEBT(REG): occupy $s0 across switch so D_006F2E60 stays local */

    OP_MD_INIT_ONE8_OT(spr2);

next_prim:
    switch (prim->ptype) {
    case OMD_G3:
    case OMD_G3L:
        MODEL_RENDER(spr)->primitiveTag.control = 0x6025C00000008001ULL;
        MODEL_RENDER(spr)->primitiveTag.registers = 0x414141ULL;
        count = prim->pc;
        D_006F2E60.submittedTriangles += count;
        if (prim->ptype == OMD_G3L) {
            prim++;
            goto prim_err;
        }
        prim++;
        OP_MD_DRAW_ONE8_TRI_UNTEX(prim, count, spr2, vtxBuf, normBuf);
        __asm__ volatile("" : : "m"(D_004F3F80), "m"(D_004F3F80)); /* DEBT(ORDER): Weight the scratch index over the draw counters so its address stays in fp. */
        goto next_prim;

    case OMD_GT3:
    case OMD_GT3L:
        MODEL_RENDER(spr)->primitiveTag.control = 0x902DC00000008001ULL;
        MODEL_DRAW(spr)->tex0.words[0] = MODEL_TEX0_WORDS(prim)[0] + opTextureBase(&reqBuf->textureOffsets.base.texture);
        MODEL_RENDER(spr)->primitiveTag.registers = 0x412412412ULL;
        MODEL_DRAW(spr)->tex0.words[1] = MODEL_TEX0_WORDS(prim)[1] + (opTextureBase(&reqBuf->textureOffsets.base.palette) << 5);
        {
            u32 *texTab = D_003F3900;
            u32 scrollU = opUvOffset(&reqBuf->uv.offset.u);
            u32 scrollV = opUvOffset(&reqBuf->uv.offset.v);
            OP_MD_OT_UV_SCROLL(spr2, texTab, scrollU, scrollV);
        }
        count = prim->pc;
        {
            register OpDrawStats *st __asm__("$9") = &D_006F2E60; /* DEBT(REG): retain the counter base in $9 during primitive setup. */
            st->submittedTriangles += count;
        }
        if (prim->ptype == OMD_GT3L) {
            prim++;
            goto prim_err;
        }
        prim++;
        OP_MD_DRAW_ONE8_TRI_TEX(prim, count, spr2, vtxBuf, normBuf);
        goto next_prim;

    case OMD_G4:
    case OMD_G4L:
        MODEL_RENDER(spr)->primitiveTag.control = 0x8026400000008001ULL;
        MODEL_RENDER(spr)->primitiveTag.registers = 0x41414141ULL;
        count = prim->pc;
        D_006F2E60.submittedQuads += count;
        if (prim->ptype == OMD_G4L) {
            prim++;
            goto prim_err;
        }
        prim++;
        OP_MD_DRAW_ONE8_QUAD_UNTEX(prim, count, spr2, vtxBuf, normBuf);
        goto next_prim;

    case OMD_GT4:
    case OMD_GT4L:
        MODEL_RENDER(spr)->primitiveTag.control = 0xC02E400000008001ULL;
        MODEL_DRAW(spr)->tex0.words[0] = MODEL_TEX0_WORDS(prim)[0] + opTextureBase(&reqBuf->textureOffsets.base.texture);
        MODEL_RENDER(spr)->primitiveTag.registers = 0x412412412412ULL;
        MODEL_DRAW(spr)->tex0.words[1] = MODEL_TEX0_WORDS(prim)[1] + (opTextureBase(&reqBuf->textureOffsets.base.palette) << 5);
        {
            u32 *texTab = D_003F3900;
            u32 scrollU = opUvOffset(&reqBuf->uv.offset.u);
            u32 scrollV = opUvOffset(&reqBuf->uv.offset.v);
            OP_MD_OT_UV_SCROLL(spr2, texTab, scrollU, scrollV);
        }
        count = prim->pc;
        D_006F2E60.submittedQuads += count;
        if (prim->ptype == OMD_GT4L) {
            prim++;
            goto prim_err;
        }
        prim++;
        OP_MD_DRAW_ONE8_QUAD_TEX(prim, count, spr2, vtxBuf, normBuf);
        goto next_prim;

    prim_err:
        func_00120108(D_00575E00);
        func_002EA328(1);
        break;

    default:
        break;
    }

    D_006F2E60.drawnTriangles += MODEL_RENDER(spr)->triangles;
    D_006F2E60.drawnQuads += MODEL_RENDER(spr)->quads;
    OP_MD_FLUSH_ONE8_OT(spr2);
    {
        s32 idx = D_004F3F80;
        D_004F3F80 = idx - 1;
    }
    __asm__("" : : "r"(omd), "r"(keepS1), "r"(keepS0)); /* DEBT(REG): keep $s2, $s1, $s0 live */
    return MODEL_RENDER(spr)->state.request.packet + 0x40;
}

u8 *op_md_one8_fog(OmdH *omdArg, OpMdDrawReq *reqArg)
{
    u32 stackPad[32]; /* DEBT(PADDING): preserve original 0x120 stack frame */
    u8 *reqPtr = (u8 *)reqArg;
    register OmdH *omd __asm__("$17");
    register u32 keepS2 __asm__("$18");
    register OmdPrimH *prim __asm__("$19"); /* DEBT(REG): retain the advancing primitive cursor through the VU draw loop in $19. */
    register u8 *vtxBuf __asm__("$20");
    register u8 *spr __asm__("$21");
    register OpMdDrawReq *reqBuf __asm__("$22");
    register u8 *fogBuf __asm__("$23");
    s32 count;
    register u8 *spr2 __asm__("$25");
    int spIdx;
    u8 *vbTmp;
    u8 *fbTmp;

    (void)stackPad;
    __asm__("" : "=r"(omd) : "0"(omdArg)); /* DEBT(REG): pin $s1 */

    if (op_md_packet_size_check(omdArg, reqArg->packet, 1) != 0) {
        return reqArg->packet;
    }
    __asm__ volatile("" : "=r"(keepS2) : : "memory"); /* DEBT(REG): save $s2 and keep beqz delay slot nop */

    spIdx = D_004F3F80;
    {
        u8 **spTab = D_00703F20.cursor;
        register u8 *nextSpr __asm__("$3"); /* DEBT(REG): Reuse v1 for the next scratch cursor before publishing it. */
        spr = spTab[spIdx];
        spIdx++;
        D_004F3F80 = spIdx;
        nextSpr = spr + 0x2800;
        spr2 = spr;
        reqBuf = &MODEL_RENDER(spr)->state.request;
        __asm__("" : "+r"(spr2), "+r"(reqBuf)); /* DEBT(ORDER): move $t9 before addiu $s6 */
        spTab[spIdx] = nextSpr;
    }

    OP_MD_COPY_QW(reqBuf, reqPtr);
    OP_MD_COPY_QW(&MODEL_RENDER(spr)->state.request.uv, reqPtr + 0x10);
    OP_MD_COPY_QW(&MODEL_RENDER(spr)->state.request.matrix, reqPtr + 0x20);
    OP_MD_COPY_QW(&MODEL_RENDER(spr)->state.request.viewMatrix, reqPtr + 0x30);
    {
        u8 *src4 = reqPtr + 0x40;
        OP_MD_COPY_QW(&MODEL_RENDER(spr)->state.request.x40, src4);
    }
    reqPtr = (u8 *)reqBuf;
    __asm__("" : "+r"(reqBuf)); /* DEBT(CSE): keep reqBuf in $s6 */
    MMI_SQ_ZERO(0x1E0, spr2);
    {
        register u32 p34 __asm__("$2") = (u32)reqBuf->packet;
        u32 mask = 0x0FFFFFC0;
        void *points = reqBuf->geometry.tables.points;
        p34 = (p34 + 0x3F) & mask;
        reqBuf->packet = (u8 *)p34;
        OP_MD_RESOLVE_GEOMETRY(reqBuf, omd, points);
    }

    {
        register u32 col __asm__("$6") = reqBuf->color.packed; /* DEBT(REG): feed the VU0 color unpack from the original register. */
        OP_MD_UNPACK_COLOR(col);
    }
    OP_MD_STORE_COLOR(spr2);
    {
        register u32 *specPtr __asm__("$7") = &reqBuf->specular; /* DEBT(REG): unpack the specular word through the original argument register. */
        OP_MD_UNPACK_SPECULAR(specPtr, spr2);
    }

    {
        register u8 *vb __asm__("$13") = reqBuf->workBuffer;
        u8 *fogTab = D_00703FA0;
        s32 vc;
        register u8 *fb __asm__("$11");
        MODEL_RENDER(spr)->vertices = vb;
        vc = omd->vc;
        fb = vb + (vc << 4);
        MODEL_RENDER(spr)->fog = fb;
        vbTmp = vb;
        OP_MD_TRANSFORM_VERTS_S16_FOG(omd, reqPtr, spr2, fogTab);
        fbTmp = fb;
    }

    {
        GsEnvPacket *env0;
        GsEnvPacket *env1;

        {
            register u64 e5 __asm__("$5"); /* DEBT(REG): stage the five A+D selectors in a1 through packet setup. */
            register u64 c20 __asm__("$3"); /* DEBT(REG): prepare the DMA tag in v1 through packet setup. */
            register u64 g0 __asm__("$4"); /* DEBT(REG): form the GIF control word in a0 through packet setup. */
            register u64 c6 __asm__("$6"); /* DEBT(REG): hold the TEX0 register ID in a2 through packet setup. */
            __asm__ volatile("" : : : "memory"); /* DEBT(ORDER): keep env0 out of transform loop */
            env0 = &D_006F2CE0;
            e5 = 0xEEEEEULL;
            c20 = 0x20000000ULL;
            MODEL_DRAW(spr)->gif[1] = e5;
            __asm__ volatile("" : "+r"(c20) : "r"(e5) : "memory"); /* DEBT(ORDER): build c20 before sd 0x118 */
            env1 = &D_006F2D90;
            g0 = 0x5000000000008001ULL;
            c6 = 6ULL;
            MODEL_DRAW(spr)->dma[0] = c20;
            __asm__ volatile("" : : "r"(env1) : "memory"); /* DEBT(ORDER): env1 lo after sd 0x100, before sd 0x110 */
            MODEL_DRAW(spr)->gif[0] = g0;
            vtxBuf = vbTmp;
            __asm__ volatile("" : "+r"(vtxBuf) : : "memory"); /* DEBT(ORDER): move $s4 before sd 0x128 */
            MODEL_DRAW(spr)->tex0.reg = c6;
            fogBuf = fbTmp;
            MODEL_DRAW(spr)->dma[1] = 0ULL;
        }
        {
            register s32 primOfs __asm__("$2") = omd->pa; /* DEBT(REG): keep the header offset live until the buffers are ready in $2. */
            prim = (OmdPrimH *)((u8 *)omd + primOfs);
        }

        if ((s16)reqBuf->drawId != 0) {
            MODEL_DRAW(spr)->blend.alpha = MODEL_ALPHA(reqBuf);
            MODEL_DRAW(spr)->blend.fix = MODEL_ALPHA_FIX(reqBuf);
        } else {
            MODEL_DRAW(spr)->blend.alpha = omd->blend.bytes.alpha;
            MODEL_DRAW(spr)->blend.fix = omd->blend.bytes.alphafix;
        }
        MODEL_DRAW(spr)->blend.reg = 0x42ULL;
        MODEL_FULL(spr)->test = gsEnvQuad(&env1->test);
        if (reqBuf->flags & 8) {
            MODEL_FULL(spr)->zbuf = gsEnvQuad(&env1->zbuf);
        } else {
            MODEL_FULL(spr)->zbuf = gsEnvQuad(&env0->zbuf);
        }
        if (omd->flag & 4) {
            MODEL_FULL(spr)->clamp.data = 0ULL;
        } else {
            MODEL_FULL(spr)->clamp.data = 5ULL;
        }
        MODEL_FULL(spr)->clamp.reg = 8ULL;
        MODEL_RENDER(spr)->adTag.control = 0x1000000000008001ULL;
        MODEL_RENDER(spr)->adTag.registers = 0xEULL;
    }

    OP_MD_LOAD_CLIP_BOUNDS(&D_004F43A0);
    MODEL_RENDER(spr)->orderingTable = D_006F3B20;
    OP_MD_INIT_ONE8_OT(spr2);

next_prim:
    switch (prim->ptype) {
    case OMD_G3:
        {
            u64 tag0 = 0x6035C00000008001ULL;
            u64 reglist = 0x414141ULL;
            register OpDrawStats *st __asm__("$3"); /* DEBT(REG): retain the counter base in $3 during primitive setup. */
            register s32 c __asm__("$2");
            MODEL_RENDER(spr)->primitiveTag.control = tag0;
            st = &D_006F2E60;
            MODEL_RENDER(spr)->primitiveTag.registers = reglist;
            count = prim->pc;
            prim++;
            c = st->submittedTriangles;
            st->submittedTriangles = c + count;
        }
        OP_MD_DRAW_ONE8_FOG_TRI_UNTEX(prim, count, spr2, vtxBuf, fogBuf);
        goto next_prim;

    case OMD_GT3:
        {
            register u64 reglist __asm__("$6") = 0x412412412ULL; /* DEBT(REG): stage the GIF register list in $6 before the packet store. */
            u64 tag0 = 0x903DC00000008001ULL;
            MODEL_RENDER(spr)->primitiveTag.registers = reglist;
            MODEL_DRAW(spr)->tex0.words[0] = MODEL_TEX0_WORDS(prim)[0] + opTextureBase(&reqBuf->textureOffsets.base.texture);
            MODEL_RENDER(spr)->primitiveTag.control = tag0;
            MODEL_DRAW(spr)->tex0.words[1] = MODEL_TEX0_WORDS(prim)[1] + (opTextureBase(&reqBuf->textureOffsets.base.palette) << 5);
        }
        {
            register u32 *texTab __asm__("$9") = D_003F3900;
            register u32 scrollU __asm__("$8") = opUvOffset(&reqBuf->uv.offset.u); /* DEBT(REG): preserve the UV input register across packet stores. */
            u32 scrollV = opUvOffset(&reqBuf->uv.offset.v);
            OP_MD_OT_UV_SCROLL(spr2, texTab, scrollU, scrollV);
        }
        count = prim->pc;
        {
            register OpDrawStats *st __asm__("$7") = &D_006F2E60; /* DEBT(REG): retain the counter base in $7 during primitive setup. */
            register s32 c __asm__("$2") = st->submittedTriangles; /* DEBT(REG): keep the submitted count in $2 across the adjacent packet operations. */
            prim++;
            st->submittedTriangles = c + count;
        }
        OP_MD_DRAW_ONE8_FOG_TRI_TEX(prim, count, spr2, vtxBuf, fogBuf);
        goto next_prim;

    case OMD_G4:
        MODEL_RENDER(spr)->primitiveTag.control = 0x8036400000008001ULL;
        MODEL_RENDER(spr)->primitiveTag.registers = 0x41414141ULL;
        count = prim->pc;
        {
            s32 c = D_006F2E60.submittedQuads;
            prim++;
            D_006F2E60.submittedQuads = c + count;
            __asm__("" : : "r"(reqPtr)); /* DEBT(REG): give reqPtr loop weight so it keeps $s0 and case 4 uses $a0 */
        }
        OP_MD_DRAW_ONE8_FOG_QUAD_UNTEX(prim, count, spr2, vtxBuf, fogBuf);
        goto next_prim;

    case OMD_GT4:
        {
            register u64 reglist __asm__("$6") = 0x412412412412ULL; /* DEBT(REG): stage the GIF register list in $6 before the packet store. */
            u64 tag0 = 0xC03E400000008001ULL;
            MODEL_RENDER(spr)->primitiveTag.registers = reglist;
            MODEL_DRAW(spr)->tex0.words[0] = MODEL_TEX0_WORDS(prim)[0] + opTextureBase(&reqBuf->textureOffsets.base.texture);
            MODEL_RENDER(spr)->primitiveTag.control = tag0;
            MODEL_DRAW(spr)->tex0.words[1] = MODEL_TEX0_WORDS(prim)[1] + (opTextureBase(&reqBuf->textureOffsets.base.palette) << 5);
        }
        {
            register u32 *texTab __asm__("$8") = D_003F3900;
            register u32 scrollU __asm__("$7") = opUvOffset(&reqBuf->uv.offset.u); /* DEBT(REG): preserve the UV input register across packet stores. */
            register u32 scrollV __asm__("$6") = opUvOffset(&reqBuf->uv.offset.v); /* DEBT(REG): preserve the UV input register across packet stores. */
            OP_MD_OT_UV_SCROLL(spr2, texTab, scrollU, scrollV);
        }
        count = prim->pc;
        {
            register u32 r3 __asm__("$3"), r4 __asm__("$4"), r5 __asm__("$5"), r6 __asm__("$6"), r7 __asm__("$7"), r8 __asm__("$8");
            s32 c;
            c = D_006F2E60.submittedQuads;
            prim++;
            D_006F2E60.submittedQuads = c + count;
            __asm__("" : : "r"(r3), "r"(r4), "r"(r5), "r"(r6), "r"(r7), "r"(r8));
        }
        OP_MD_DRAW_ONE8_FOG_QUAD_TEX(prim, count, spr2, vtxBuf, fogBuf);
        goto next_prim;

    case OMD_G3L:
    case OMD_GT3L:
    case OMD_G4L:
    case OMD_GT4L:
        func_00120108(D_00575E70);
        func_002EA328(1);
        break;

    default:
        break;
    }

    D_006F2E60.drawnTriangles += MODEL_RENDER(spr)->triangles;
    D_006F2E60.drawnQuads += MODEL_RENDER(spr)->quads;
    OP_MD_FLUSH_ONE8_OT(spr2);
    {
        s32 idx = D_004F3F80;
        D_004F3F80 = idx - 1;
    }
    __asm__("" : : "r"(omd), "r"(reqPtr), "r"(keepS2)); /* DEBT(REG): keep $s1, $s0, $s2 live */
    return MODEL_RENDER(spr)->state.request.packet + 0x40;
}

u8 *func_002C9B78(OmdH *omdArg, OpMdDrawReq *reqArg)
{
    u32 stackPad[8]; /* DEBT(PADDING): preserve original 0xC0 stack frame */
    register OmdH *omd __asm__("$16");
    register u8 *reqPtr __asm__("$17");
    register u32 keepS2 __asm__("$18");
    register s32 count __asm__("$19"); /* DEBT(REG): pass the primitive count to the VU loop in $19. */
    u8 *spr;
    u8 *spr2;
    register OpMdDrawReq *reqBuf __asm__("$22");
    register u8 *normBuf __asm__("$23");
    register OmdPrimH *prim __asm__("$24"); /* DEBT(REG): retain the advancing primitive cursor through the VU draw loop in $24. */
    register u8 *vtxBuf __asm__("$25");
    int spIdx;
    u32 fogVal;

    (void)stackPad;
    __asm__ volatile("" : "=r"(omd), "=r"(reqPtr), "=r"(keepS2) : "0"(omdArg), "1"(reqArg)); /* DEBT(REG): pin omd=$s0, reqPtr=$s1, reserve $s2 so D_004F3F80 uses $fp */
    spIdx = D_004F3F80;
    {
        register u8 **spTab __asm__("$5") = D_00703F20.cursor; /* DEBT(REG): Keep the scratch stack base live through the cursor update. */
        register u8 *nextSpr __asm__("$3"); /* DEBT(REG): Reuse v1 for the next scratch cursor before publishing it. */
        spr = spTab[spIdx];
        spIdx++;
        D_004F3F80 = spIdx;
        nextSpr = spr + 0x1800;
        spr2 = spr;
        __asm__("" : "+r"(nextSpr), "+r"(spr2)); /* DEBT(ORDER): keep addiu $v1 and move $s5 before addiu $s6 */
        reqBuf = &MODEL_RENDER(spr)->state.request;
        __asm__("" : "+r"(reqBuf)); /* DEBT(CSE): keep reqBuf in $s6 */
        spTab[spIdx] = nextSpr;
    }

    OP_MD_COPY_QW(reqBuf, reqPtr);
    OP_MD_COPY_QW(&MODEL_RENDER(spr)->state.request.uv, reqPtr + 0x10);
    OP_MD_COPY_QW(&MODEL_RENDER(spr)->state.request.matrix, reqPtr + 0x20);
    OP_MD_COPY_QW(&MODEL_RENDER(spr)->state.request.viewMatrix, reqPtr + 0x30);
    {
        register u8 *src4 __asm__("$5") = reqPtr + 0x40;
        OP_MD_COPY_QW(&MODEL_RENDER(spr)->state.request.x40, src4);
    }
    reqPtr = (u8 *)reqBuf;

    MMI_SQ_ZERO(0x1E0, spr2);
    {
        register void *vp0 __asm__("$2") = reqBuf->geometry.tables.points; /* DEBT(REG): test the point override in v0 before loading the model offset. */
        void *vp = vp0;
        void *np;
        if (vp0 == 0) {
            s32 vofs = omd->va;
            vp = (u8 *)omd + vofs;
        }
        np = reqBuf->geometry.tables.normals;
        if (np == 0) {
            np = (u8 *)omd + omd->na;
        }
        reqBuf->geometry.tables.points = vp;
        reqBuf->geometry.tables.normals = np;
    }

    {
        register u32 col __asm__("$7") = reqBuf->color.packed; /* DEBT(REG): feed the VU0 color unpack from the original register. */
        OP_MD_UNPACK_COLOR(col);
    }
    OP_MD_STORE_COLOR(spr2);
    fogVal = func_002B7320();
    {
        register u32 fog __asm__("$7") = fogVal;
        register u32 *specPtr __asm__("$6") = &reqBuf->specular; /* DEBT(REG): unpack the specular word through the original argument register. */
        register u32 alpha __asm__("$5") = reqBuf->baseLevel;
        OP_MD_INIT_FOG_SPECULAR(specPtr, alpha, fog, spr2);
    }

    {
        s32 vertCnt = omd->vc;
        u8 *vb = reqBuf->workBuffer;
        MODEL_RENDER(spr)->vertices = vb;
        MODEL_RENDER(spr)->normals = vb + (vertCnt << 5);
        __asm__ volatile("" : : : "memory"); /* DEBT(ORDER): store spr+0x390 before loading flags */
    }

    {
        register u32 rflags __asm__("$13") = reqBuf->flags;
        if (!(rflags & 0x40)) {
            OP_MD_TRANSFORM_VERTS(omd, reqPtr, spr2);
            {
                register s32 normCnt __asm__("$12") = omd->nc;
                register u32 bit20 __asm__("$2");
                if (normCnt != 0 && !(bit20 = rflags & 0x20)) {
                    func_002D0F58(omd, reqBuf, spr);
                }
            }
        } else {
            func_002D10D8(omd, reqBuf, spr);
        }
    }

    {
        GsEnvPacket *env0 = &D_006F2CE0;
        GsEnvPacket *env1 = &D_006F2D90;

        MODEL_DRAW(spr)->dma[0] = 0x70000005ULL;
        MODEL_DRAW(spr)->dma[1] = 0ULL;
        MODEL_DRAW(spr)->gif[0] = 0x4000000000008001ULL;
        MODEL_DRAW(spr)->gif[1] = 0xEEEEEEEEULL;
        MODEL_DRAW(spr)->tex0.reg = 6ULL;

        prim = (OmdPrimH *)((u8 *)omd + omd->pa);
        vtxBuf = MODEL_RENDER(spr)->vertices;
        normBuf = MODEL_RENDER(spr)->normals;

        if ((s16)reqBuf->drawId != 0) {
            MODEL_DRAW(spr)->blend.alpha = MODEL_ALPHA(reqBuf);
            MODEL_DRAW(spr)->blend.fix = MODEL_ALPHA_FIX(reqBuf);
        } else {
            MODEL_DRAW(spr)->blend.alpha = omd->blend.bytes.alpha;
            MODEL_DRAW(spr)->blend.fix = omd->blend.bytes.alphafix;
        }
        MODEL_DRAW(spr)->blend.reg = 0x42ULL;
        if (reqBuf->flags & 8) {
            MODEL_COMPACT(spr)->zbuf = gsEnvQuad(&env1->zbuf);
        } else {
            MODEL_COMPACT(spr)->zbuf = gsEnvQuad(&env0->zbuf);
        }
        if (omd->flag & 4) {
            MODEL_COMPACT(spr)->clamp.data = 0ULL;
        } else {
            MODEL_COMPACT(spr)->clamp.data = 5ULL;
        }
        MODEL_COMPACT(spr)->clamp.reg = 8ULL;
    }

    OP_MD_LOAD_CLIP_BOUNDS(&D_004F43A0);

next_prim:
    {
        s8 ptype = prim->ptype;
        if (ptype < 0) {
            goto done_prims;
        }
        if (ptype >= 2) {
            if (ptype == MDC_TRIANGLE_GROUP) {
                goto case_10;
            }
            goto done_prims;
        }
        MODEL_RENDER(spr)->primitiveTag.control = 0x6005C00000008001ULL;
        MODEL_RENDER(spr)->primitiveTag.registers = 0x414141ULL;
        func_00120108(D_00575EC0, prim);
        func_002EA328(1);

    case_10:
        MODEL_RENDER(spr)->primitiveTag.control = 0x903DC00000008001ULL;
        {
            u32 t0 = opTextureBase(&reqBuf->textureOffsets.base.texture);
            register u32 t1 __asm__("$3");
            MODEL_DRAW(spr)->tex0.words[0] = MODEL_TEX0_WORDS(prim)[0] + t0;
            MODEL_RENDER(spr)->primitiveTag.registers = 0x412412412ULL;
            t1 = opTextureBase(&reqBuf->textureOffsets.base.palette);
            MODEL_DRAW(spr)->tex0.words[1] = MODEL_TEX0_WORDS(prim)[1] + (t1 << 5);
        }
        OP_MD_UNPACK_PRIM_COLOR(prim, spr2);
        OP_MD_UV_SCROLL_AND_KICK_STATE(reqBuf, spr2);
        count = prim->pc;
        {
            register OpDrawStats *stats __asm__("$4") = &D_006F2E60; /* DEBT(REG): keep the submitted triangle counter base in a0. */
            stats->submittedTriangles += count;
        }
        prim += sizeof(OmdExtendedGroup) / sizeof(*prim);
        if (reqBuf->flags & 0x20) {
            OP_MD_DRAW_TRI_UNLIT(prim, count, spr2, vtxBuf);
        } else {
            OP_MD_DRAW_TRI_LIT(prim, count, spr2, vtxBuf, normBuf);
        }
        goto next_prim;
    }
done_prims:

    D_006F2E60.drawnTriangles += MODEL_RENDER(spr)->triangles;
    D_006F2E60.drawnQuads += MODEL_RENDER(spr)->quads;
    OP_MD_WAIT_GIF_DMA();
    __asm__("" : : "r"(keepS2)); /* DEBT(REG): keep $s2 live to end of function */
    {
        s32 idx = D_004F3F80;
        D_004F3F80 = idx - 1;
    }
    return MODEL_RENDER(spr)->state.request.packet;
}

void func_002CA930(OmdH *omdArg, OpMdDrawReq *reqArg, const Oef2Texture *envTexArg, float param)
{
    register OmdH *omd __asm__("$16"); /* DEBT(REG): keep the model across setup calls. */
    register u32 keepS1 __asm__("$17"); /* DEBT(REG): reproduce the saved s1 slot in the prologue. */
    register u32 keepS2 __asm__("$18"); /* DEBT(REG): reproduce the saved s2 slot in the prologue. */
    register s32 count __asm__("$19"); /* DEBT(REG): pass the primitive count to the VU loop in $19. */
    register u8 *spr __asm__("$20"); /* DEBT(REG): retain scratch base across setup calls. */
    register OpMdDrawReq *reqBuf __asm__("$21"); /* DEBT(REG): retain request across setup calls. */
    register u8 *normBuf __asm__("$22"); /* DEBT(REG): hold normal buffer for VU setup. */
    register const Oef2Texture *envTex __asm__("$23"); /* DEBT(REG): keep the texture across the setup calls in $23. */
    register OmdPrimH *prim __asm__("$24"); /* DEBT(REG): retain the advancing primitive cursor through the VU draw loop in $24. */
    register u8 *vtxBuf __asm__("$25"); /* DEBT(REG): hold vertex buffer for VU setup. */
    u8 *envBuf;

    __asm__ volatile("" : "=r"(omd), "=r"(reqBuf), "=r"(envTex), "=r"(keepS1), "=r"(keepS2)
                     : "0"(omdArg), "1"(reqArg), "2"(envTexArg)); /* DEBT(ORDER): bind renderer inputs before scratch allocation. */

    spr = (u8 *)func_002B3888(0x1800);
    __asm__("" : "+r"(spr)); /* DEBT(ORDER): keep spr in $s4 */
    {
        register u32 f __asm__("$2") = omd->flag; /* DEBT(REG): preserve flag test register before setup. */
        omd->flag = f | 4;
    }
    reqBuf = func_002B73D8(omd, reqBuf, spr);

    {
        register u32 col __asm__("$6") = reqBuf->color.packed; /* DEBT(REG): feed the VU0 color unpack from the original register. */
        OP_MD_UNPACK_COLOR(col);
    }
    OP_MD_STORE_COLOR(spr);
    {
        register u32 *specPtr __asm__("$7") = &reqBuf->specular; /* DEBT(REG): unpack the specular word through the original argument register. */
        OP_MD_UNPACK_SPECULAR(specPtr, spr);
    }

    {
        register s32 normCnt __asm__("$4") = omd->nc; /* DEBT(REG): pass normal count in the first argument register. */
        envBuf = MODEL_RENDER(spr)->normals + (normCnt << 4);
        *(u8 **)(spr + 0x400) = envBuf;
    }

    OP_MD_TRANSFORM_VERTS_DUAL(omd, reqBuf, spr);
    func_002D1AB8(omd, reqBuf, spr, envBuf, (int)param, envTex->bufferWidth << 4, envTex->b0B << 4);

    {
        OmdPrimH *p = (OmdPrimH *)((u8 *)omd + omd->pa);
        vtxBuf = MODEL_RENDER(spr)->vertices;
        normBuf = MODEL_RENDER(spr)->normals;
        prim = p;
    }
    OP_MD_LOAD_CLIP_BOUNDS(&D_004F43A0);

next_prim:
    switch (prim->ptype) {
    case OMD_GT3L:
        MODEL_RENDER(spr)->primitiveTag.control = 0x902DC00000008001ULL;
        MODEL_RENDER(spr)->primitiveTag.registers = 0x412412412ULL;
        {
            register u64 tex0 __asm__("$6") = envTex->header.tex0; /* DEBT(REG): supply TEX0 to the packet writer in $6. */
            register u32 *texTab __asm__("$8") = D_003F3900; /* DEBT(REG): keep the UV table base live across packet writes. */
            register u32 scrollU __asm__("$19") = opUvOffset(&reqBuf->uv.offset.u); /* DEBT(REG): preserve the UV input register across packet stores. */
            register u32 scrollV __asm__("$9") = opUvOffset(&reqBuf->uv.offset.v); /* DEBT(REG): preserve the UV input register across packet stores. */
            ((ModelPackedTex *)spr)->tex0.data = tex0;
            OP_MD_ENV_UV_SCROLL_AND_KICK(spr, texTab, scrollU, scrollV);
        }
        count = prim->pc;
        {
            register OpDrawStats *st __asm__("$8") = &D_006F2E60; /* DEBT(REG): retain the counter base in $8 during primitive setup. */
            s32 c = st->submittedTriangles;
            st->submittedTriangles = c + count;
        }
        prim++;
        OP_MD_DRAW_ENV_TRI_VCOL(prim, count, spr, vtxBuf, normBuf);
        goto next_prim;

    case OMD_GT4L:
        MODEL_RENDER(spr)->primitiveTag.control = 0xC02E400000008001ULL;
        MODEL_RENDER(spr)->primitiveTag.registers = 0x412412412412ULL;
        {
            register u64 tex0 __asm__("$6") = envTex->header.tex0; /* DEBT(REG): supply TEX0 to the packet writer in $6. */
            register u32 *texTab __asm__("$8") = D_003F3900; /* DEBT(REG): keep the UV table base live across packet writes. */
            register u32 scrollU __asm__("$19") = opUvOffset(&reqBuf->uv.offset.u); /* DEBT(REG): preserve the UV input register across packet stores. */
            register u32 scrollV __asm__("$9") = opUvOffset(&reqBuf->uv.offset.v); /* DEBT(REG): preserve the UV input register across packet stores. */
            ((ModelPackedTex *)spr)->tex0.data = tex0;
            OP_MD_ENV_UV_SCROLL_AND_KICK(spr, texTab, scrollU, scrollV);
        }
        count = prim->pc;
        {
            s32 c = D_006F2E60.submittedQuads;
            D_006F2E60.submittedQuads = c + count;
        }
        prim++;
        OP_MD_DRAW_ENV_QUAD_VCOL(prim, count, spr, vtxBuf, normBuf);
        goto next_prim;

    case 0x10:
        MODEL_RENDER(spr)->primitiveTag.control = 0x902DC00000008001ULL;
        MODEL_RENDER(spr)->primitiveTag.registers = 0x412412412ULL;
        {
            register u64 tex0 __asm__("$6") = envTex->header.tex0; /* DEBT(REG): supply TEX0 to the packet writer in $6. */
            register u32 *texTab __asm__("$8") = D_003F3900; /* DEBT(REG): keep the UV table base live across packet writes. */
            register u32 scrollU __asm__("$19") = opUvOffset(&reqBuf->uv.offset.u); /* DEBT(REG): preserve the UV input register across packet stores. */
            register u32 scrollV __asm__("$9") = opUvOffset(&reqBuf->uv.offset.v); /* DEBT(REG): preserve the UV input register across packet stores. */
            ((ModelPackedTex *)spr)->tex0.data = tex0;
            OP_MD_ENV_UV_SCROLL_AND_KICK(spr, texTab, scrollU, scrollV);
        }
        count = prim->pc;
        {
            register OpDrawStats *st __asm__("$8") = &D_006F2E60; /* DEBT(REG): retain the counter base in $8 during primitive setup. */
            s32 c = st->submittedTriangles;
            st->submittedTriangles = c + count;
        }
        prim += sizeof(OmdExtendedGroup) / sizeof(*prim);
        OP_MD_DRAW_ENV_TRI_FLAT(prim, count, spr, vtxBuf, normBuf);
        goto next_prim;

    default:
        break;
    }

    D_006F2E60.drawnTriangles += MODEL_RENDER(spr)->triangles;
    D_006F2E60.drawnQuads += MODEL_RENDER(spr)->quads;
    OP_MD_WAIT_GIF_DMA();
    __asm__("" : : "r"(omd), "r"(keepS1), "r"(keepS2)); /* DEBT(REG): keep $s0, $s1, $s2 live so D_006F2E60 uses $fp */
    func_002B39C0(0x1800);
}

typedef struct {
    u32 low, high;
    u64 reg;
} ModelGsWrite;

typedef struct {
    u8 reserved[0x400];
    struct {
        u64 dma[2], gif[2];
        ModelGsWrite test, frame, zbuf;
    } setup;
    u8 pad450[0x30];
    struct {
        u64 dma[2], gif[2];
        u_long128 test, frame, zbuf;
    } restore;
} ModelGsScratch;

/* DEBT(CAST): a separate local pointer changes scheduling of the DMA setup. */
#define MODEL_GS(spr) ((ModelGsScratch *)(spr))

u8 *func_002CBCC0(OmdH *omdArg, OpMdDrawReq *reqArg, s32 zValArg, u32 alphaRegArg)
{
    register OmdH *omd __asm__("$16");
    register s32 zVal __asm__("$17");
    register u32 alphaReg __asm__("$18");
    register s32 count __asm__("$19"); /* DEBT(REG): pass the primitive count to the VU loop in $19. */
    register u8 *spr2 __asm__("$20");
    register u8 *spr __asm__("$21");
    register OpMdDrawReq *reqBuf __asm__("$22");
    register u8 *normBuf __asm__("$23");
    register OmdPrimH *prim __asm__("$24"); /* DEBT(REG): retain the advancing primitive cursor through the VU draw loop in $24. */
    register u8 *vtxBuf __asm__("$25");
    u16 vertCnt;
    int spIdx;

    __asm__("" : "=r"(reqBuf), "=r"(alphaReg), "=r"(zVal), "=r"(omd)
            : "0"(reqArg), "1"(alphaRegArg), "2"(zValArg), "3"(omdArg));
    __asm__ volatile("" : "+r"(reqBuf)); /* DEBT(ORDER): keep prologue saves before body */

    reqBuf->flags |= 8;
    spIdx = D_004F3F80;
    {
        u8 **spTab = D_00703F20.cursor;
        spr = spTab[spIdx];
        spIdx++;
        D_004F3F80 = spIdx;
        spr2 = spr;
        spTab[spIdx] = spr + 0x1800;
    }
    reqBuf = func_002B73D8(omd, reqBuf, spr);
    MMI_SQ_ZERO(0x1E0, spr2);

    {
        register u32 col __asm__("$6") = reqBuf->color.packed; /* DEBT(REG): feed the VU0 color unpack from the original register. */
        OP_MD_UNPACK_COLOR(col);
    }
    OP_MD_STORE_COLOR(spr2);
    {
        register u32 *specPtr __asm__("$7") = &reqBuf->specular; /* DEBT(REG): unpack the specular word through the original argument register. */
        OP_MD_UNPACK_SPECULAR(specPtr, spr2);
    }

    {
        register s32 vc __asm__("$3") = omd->vc;
        u8 *vb = reqBuf->workBuffer;
        vertCnt = (u16)omd->vc;
        MODEL_RENDER(spr)->vertices = vb;
        MODEL_RENDER(spr)->normals = vb + (vc << 4);
        __asm__ volatile("" : : : "memory"); /* DEBT(ORDER): store spr+0x394/0x390 before flag check */
    }

    if ((reqBuf->flags | omd->flag) & 0x400) {
        OP_MD_TRANSFORM_VERTS_DUAL(omd, reqBuf, spr2);
    } else {
        OP_MD_TRANSFORM_VERTS_S16_DUAL(omd, reqBuf, spr2);
    }

    {
        float zf = (float)zVal;
        s32 n16;
        u8 *vp;
        register s32 i __asm__("$19");
        n16 = (s32)vertCnt << 16;
        vp = MODEL_RENDER(spr)->vertices;
        __asm__("" : "+f"(zf), "+r"(n16), "+r"(vp)); /* DEBT(ORDER): cvt.s.w before sll */
        if (n16 > 0) {
            i = 0;
            do {
                register s32 lim __asm__("$2");
                *(volatile float *)(vp + 8) = zf;
                i++;
                lim = n16 >> 16;
                vp += 0x10;
                __asm__ volatile("" : "+r"(n16), "+r"(vp), "+r"(lim) : "r"(i) : "memory"); /* DEBT(ORDER): keep swc1 at top of loop */
                if (i >= lim) {
                    break;
                }
            } while (1);
        }
    }

    {
        u64 dmaTag = 0x70000004ULL;
        u64 gifTag0 = 0x3000000000008001ULL;
        u64 gifTag1 = 0xEEEEEEEEULL;
        register u8 *env0 __asm__("$3"); /* DEBT(REG): keep the environment base in v1 across both packet writes. */

        MODEL_GS(spr)->setup.dma[0] = dmaTag;
        MODEL_GS(spr)->setup.dma[1] = 0ULL;
        __asm__ volatile("" : : : "memory"); /* DEBT(ORDER): store 0x408 before 0x410 */
        /* DEBT(CAST): keep individual word loads independent of the full GS entries. */
        env0 = (u8 *)&D_006F2CE0;
        MODEL_GS(spr)->setup.gif[0] = gifTag0;
        __asm__ volatile("" : : : "memory"); /* DEBT(ORDER): sd 0x410 before lui c03 */
        {
            register u32 c03 __asm__("$2") = 0x30000; /* DEBT(REG): assemble the TEST value in v0 before the saved test load. */
            u_long128 q60;
            u64 d68;
            MODEL_GS(spr)->setup.gif[1] = gifTag1;
            c03 |= 0xD;
            __asm__("" : "+r"(c03), "+r"(env0)); /* DEBT(ORDER): ori c03 before loading q60 */
            q60 = *(u_long128 *)(env0 + offsetof(GsEnvPacket, test));
            d68 = *(u64 *)(env0 + offsetof(GsEnvPacket, test.ad.reg));
            __asm__("" : "+r"(q60), "+r"(d68)); /* DEBT(ORDER): lq 0x60 before ld 0x68 */
            MODEL_GS(spr)->setup.test.low = c03;
            MODEL_GS(spr)->setup.test.reg = d68;
            MODEL_GS(spr)->restore.test = q60;
        }
        {
            u64 d28 = *(u64 *)(env0 + offsetof(GsEnvPacket, frame.ad.reg));
            register u32 w20 __asm__("$2"); /* DEBT(REG): load the frame bits in v0 for the low word store. */
            u_long128 q20;
            __asm__ volatile("" : "+r"(d28) : : "memory"); /* DEBT(ORDER): ld 0x28 before lw 0x20 */
            w20 = *(u32 *)(env0 + offsetof(GsEnvPacket, frame));
            q20 = *(u_long128 *)(env0 + offsetof(GsEnvPacket, frame));
            MODEL_GS(spr)->setup.frame.low = w20;
            MODEL_GS(spr)->setup.frame.high = alphaReg;
            __asm__ volatile("" : "+r"(d28), "+r"(q20) : : "memory"); /* DEBT(ORDER): sw 0x434 before sd 0x438 */
            MODEL_GS(spr)->setup.frame.reg = d28;
            MODEL_GS(spr)->restore.frame = q20;
        }

        MODEL_GS(spr)->setup.zbuf.low = *(u32 *)(env0 + offsetof(GsEnvPacket, zbuf));
        MODEL_GS(spr)->setup.zbuf.high = 0;
        MODEL_GS(spr)->setup.zbuf.reg = *(u64 *)(env0 + offsetof(GsEnvPacket, zbuf.ad.reg));
        MODEL_GS(spr)->restore.dma[0] = dmaTag;
        MODEL_GS(spr)->restore.dma[1] = 0ULL;
        MODEL_GS(spr)->restore.gif[0] = gifTag0;
        MODEL_GS(spr)->restore.gif[1] = gifTag1;
        MODEL_GS(spr)->restore.zbuf = *(u_long128 *)(env0 + offsetof(GsEnvPacket, zbuf));
    }

    func_002B3778();
    func_002DBA28(D_003F395C, (void *)((u32)spr + (0x80000000U + offsetof(ModelGsScratch, setup))));

    prim = (OmdPrimH *)((u8 *)omd + omd->pa);
    vtxBuf = MODEL_RENDER(spr)->vertices;
    __asm__("" : "+r"(vtxBuf), "=r"(zVal)); /* DEBT(ORDER): load vtxBuf before normBuf */
    normBuf = MODEL_RENDER(spr)->normals;
    OP_MD_LOAD_CLIP_BOUNDS(&D_004F43A0);

next_prim:
    switch (prim->ptype) {
    case OMD_G3:
        {
            u64 tag0 = 0x6025C00000008001ULL;
            register u64 reglist __asm__("$8"); /* DEBT(REG): stage the GIF register list in $8 before the packet store. */
            __asm__("" : "+r"(tag0), "+r"(reglist)); /* DEBT(ORDER): build tag0 before reglist */
            reglist = 0x414141ULL;
            MODEL_RENDER(spr)->primitiveTag.control = tag0;
            MODEL_RENDER(spr)->primitiveTag.registers = reglist;
        }
        OP_MD_KICK_STATE(spr2);
        count = prim->pc;
        {
            register OpDrawStats *st __asm__("$8") = &D_006F2E60; /* DEBT(REG): retain the counter base in $8 during primitive setup. */
            s32 c = st->submittedTriangles;
            st->submittedTriangles = c + count;
        }
        prim++;
        OP_MD_DRAW_SHADOW_TRI_UNTEX(prim, count, spr2, vtxBuf);
        goto next_prim;

    case OMD_GT3:
        MODEL_RENDER(spr)->primitiveTag.control = 0x902DC00000008001ULL;
        MODEL_DRAW(spr)->tex0.words[0] = MODEL_TEX0_WORDS(prim)[0] + opTextureBase(&reqBuf->textureOffsets.base.texture);
        MODEL_RENDER(spr)->primitiveTag.registers = 0x412412412ULL;
        MODEL_DRAW(spr)->tex0.words[1] = MODEL_TEX0_WORDS(prim)[1] + (opTextureBase(&reqBuf->textureOffsets.base.palette) << 5);
        {
            register u32 *texTab __asm__("$19") = D_003F3900;
            register u32 scrollU __asm__("$9") = opUvOffset(&reqBuf->uv.offset.u); /* DEBT(REG): preserve the UV input register across packet stores. */
            register u32 scrollV __asm__("$8") = opUvOffset(&reqBuf->uv.offset.v); /* DEBT(REG): preserve the UV input register across packet stores. */
            OP_MD_ENV_UV_SCROLL_AND_KICK(spr2, texTab, scrollU, scrollV);
        }
        count = prim->pc;
        {
            register OpDrawStats *st __asm__("$8") = &D_006F2E60; /* DEBT(REG): retain the counter base in $8 during primitive setup. */
            s32 c = st->submittedTriangles;
            st->submittedTriangles = c + count;
        }
        prim++;
        OP_MD_DRAW_SHADOW_TRI_TEX(prim, count, spr2, vtxBuf);
        goto next_prim;

    case OMD_G4:
        {
            u64 tag0 = 0x8026400000008001ULL;
            u64 reglist;
            reglist = 0x41414141ULL;
            MODEL_RENDER(spr)->primitiveTag.control = tag0;
            __asm__("" : "+r"(tag0), "+r"(reglist)); /* DEBT(ORDER): build tag0 before reglist */
            MODEL_RENDER(spr)->primitiveTag.registers = reglist;
        }
        OP_MD_KICK_STATE(spr2);
        count = prim->pc;
        {
            register u32 r3 __asm__("$3"), r4 __asm__("$4"), r5 __asm__("$5"), r6 __asm__("$6"), r7 __asm__("$7");
            s32 c;
            c = D_006F2E60.submittedQuads;
            prim++;
            D_006F2E60.submittedQuads = c + count;
            __asm__("" : : "r"(r3), "r"(r4), "r"(r5), "r"(r6), "r"(r7));
        }
        OP_MD_DRAW_SHADOW_QUAD_UNTEX(prim, count, spr2, vtxBuf);
        goto next_prim;

    case OMD_GT4:
        MODEL_RENDER(spr)->primitiveTag.control = 0xC02E400000008001ULL;
        MODEL_DRAW(spr)->tex0.words[0] = MODEL_TEX0_WORDS(prim)[0] + opTextureBase(&reqBuf->textureOffsets.base.texture);
        MODEL_RENDER(spr)->primitiveTag.registers = 0x412412412412ULL;
        MODEL_DRAW(spr)->tex0.words[1] = MODEL_TEX0_WORDS(prim)[1] + (opTextureBase(&reqBuf->textureOffsets.base.palette) << 5);
        {
            register u32 *texTab __asm__("$19") = D_003F3900;
            u32 scrollU = opUvOffset(&reqBuf->uv.offset.u);
            register u32 scrollV __asm__("$8") = opUvOffset(&reqBuf->uv.offset.v); /* DEBT(REG): preserve the UV input register across packet stores. */
            OP_MD_ENV_UV_SCROLL_AND_KICK(spr2, texTab, scrollU, scrollV);
        }
        count = prim->pc;
        {
            register u32 r3 __asm__("$3"), r4 __asm__("$4"), r5 __asm__("$5"), r6 __asm__("$6"), r7 __asm__("$7");
            s32 c;
            c = D_006F2E60.submittedQuads;
            prim++;
            D_006F2E60.submittedQuads = c + count;
            __asm__("" : : "r"(r3), "r"(r4), "r"(r5), "r"(r6), "r"(r7));
        }
        OP_MD_DRAW_SHADOW_QUAD_TEX(prim, count, spr2, vtxBuf);
        goto next_prim;

    case OMD_G3L:
    case OMD_GT3L:
    case OMD_G4L:
    case OMD_GT4L:
        func_00120108(D_00575EF0);
        func_002EA328(1);
        break;

    default:
        break;
    }

    D_006F2E60.drawnTriangles += MODEL_RENDER(spr)->triangles;
    D_006F2E60.drawnQuads += MODEL_RENDER(spr)->quads;
    func_002B3778();
    func_002DBA28(D_003F395C, (void *)((u32)spr + (0x80000000U + offsetof(ModelGsScratch, restore))));
    func_002B3778();
    __asm__("" : : "r"(normBuf), "r"(omd), "r"(alphaReg), "r"(zVal)); /* DEBT(REG): keep $s7, $s0, $s2, $s1 live */
    {
        register s32 idx __asm__("$3") = D_004F3F80;
        D_004F3F80 = idx - 1;
    }
    return MODEL_RENDER(spr)->state.request.packet;
}

#include "op_shape_vu0.h"

extern u8 D_00703FA0[];
extern u8 D_006F3B20[];
extern u8 D_006F3960[];
extern u8 D_006F3B20[];
extern void func_002B3778(void);

typedef struct {
    u64 control;
    u64 registers;
} ShapeGifTag;

/* The standard chain sets CLAMP before the primitives. With TEST or ZBUF
 * overrides the setup grows by two A+D entries and a restore follows the draw. */
typedef struct {
    s64 dma;
    u64 reserved;
    ShapeGifTag setup;
    u64 clamp[2]; /* Only the low half of this packed GIF register is written. */
    union {
        ShapeGifTag draw;
        struct {
            GsAdPacket test;
            GsAdPacket zbuf;
            ShapeGifTag draw;
        } override;
    } body;
} ShapeChainHeader;

typedef struct {
    ShapeGifTag setup;
    u_long128 test;
    u_long128 zbuf;
} ShapeRestore;

void *func_002CD590(OpShapePacket *shapeArg, ShapeDrawParams *draw)
{
    u32 stackPad[8]; /* DEBT(PADDING): preserve original 0x80 stack frame */
    u8 *pkt;
    register OpShapePacket *shape __asm__("$17") = shapeArg; /* DEBT(REG): retain the shape in s1 through VU setup. */
    register ShapeChainHeader *hdr __asm__("$18"); /* DEBT(REG): retain the packet header in s2 across VU calls */
    u16 flags;
    u16 shapeFlags;
    register s16 *verts __asm__("$5"); /* DEBT(REG): pass the vertex stream to VU blocks in a1 */
    register u8 *attrs __asm__("$7"); /* DEBT(REG): pass the attribute stream to VU blocks in a3 */
    u32 drawn;
    u32 primFog;
    s32 qwc;
    s32 otIdx;

    (void)stackPad;
    flags = draw->flags;
    if (!(flags & 4)) {
        u32 p = (u32)draw->packet + 0xF;
        u32 mask = 0xFFFFFFF0u;
        pkt = (u8 *)(p & mask);
    } else {
        pkt = (u8 *)func_002B3888(0x1800);
        flags = draw->flags;
    }

    {
        register OpDrawStats *st __asm__("$5") = &D_006F2E60; /* DEBT(REG): update draw counters through a1 before loading vertices */
        s32 cnt0 = shape->count;
        register s32 attrOfs __asm__("$4"); /* DEBT(REG): load the attribute offset in a0 before the previous count */
        s32 prevCnt;
        s32 nextCnt;
        ModelClipData *clipTab;
        attrOfs = shape->attrOffset;
        prevCnt = st->submittedShapes;
        __asm__ volatile("" : "+r"(attrOfs), "+r"(prevCnt)); /* DEBT(ORDER): load attrOfs & prevCnt before clipTab */
        attrs = (u8 *)shape + attrOfs;
        clipTab = &D_004F43A0;
        __asm__("" : "+r"(attrs), "+r"(clipTab), "+r"(prevCnt)); /* DEBT(ORDER): finish attrs & clipTab before adding cnt0 */
        nextCnt = prevCnt + cnt0;
        __asm__("" : "+r"(nextCnt), "+r"(pkt)); /* DEBT(ORDER): add cnt0 before copying hdr = pkt */
        hdr = (ShapeChainHeader *)pkt;
        __asm__("" : "+r"(hdr), "+r"(nextCnt)); /* DEBT(ORDER): copy hdr = pkt before storing st->submittedShapes */
        st->submittedShapes = nextCnt;
        verts = shape->vertices;
        OP_VU0_LOAD_CLIP_BOUNDS(clipTab);
    }

    pkt += offsetof(ShapeChainHeader, body.draw) + sizeof(ShapeGifTag);
    shapeFlags = shape->flags;
    {
        u32 hasEnv = flags & 0x18;
        u8 *pktExt = pkt + 2 * sizeof(GsAdPacket);
        if (hasEnv) {
            pkt = pktExt;
        }
    }

    if (!(shapeFlags & 8)) {
        if (!(flags & 0xC00)) {
            if (draw->secondMatrix == 0) {
                OP_SHAPE_TRANSFORM_SPRITE(shape, draw, verts, attrs, pkt, drawn);
            } else {
                OP_SHAPE_TRANSFORM_SPRITE_DUAL(shape, draw, verts, attrs, pkt, drawn);
            }
        } else {
            OP_SHAPE_TRANSFORM_SPRITE_FOG(shape, draw, verts, attrs, pkt, drawn);
        }
    } else {
        if (!(flags & 0xC00)) {
            if (draw->secondMatrix == 0) {
                OP_SHAPE_TRANSFORM_QUAD(shape, draw, verts, attrs, pkt, drawn);
            } else {
                OP_SHAPE_TRANSFORM_QUAD_DUAL(shape, draw, verts, attrs, pkt, drawn);
            }
        } else {
            OP_SHAPE_TRANSFORM_QUAD_FOG(shape, draw, verts, attrs, pkt, drawn);
        }
    }
    __asm__("" : "+r"(flags), "+r"(shapeFlags)); /* DEBT(CSE): recompute flag tests after VU0 loop */

    {
        register u32 cnt __asm__("$7") = drawn; /* DEBT(REG): reuse a3 for the emitted primitive count */
        register s32 total __asm__("$4") = D_006F2E60.drawnShapes + cnt; /* DEBT(REG): update the cumulative count in a0 before testing draw flags */
        D_006F2E60.drawnShapes = total;
        primFog = (flags & 0x800) ? 0x20 : 0;
        if (cnt != 0) {
            if (flags & 0x18) {
                GsEnvPacket *env = &D_006F2CE0;
                ShapeRestore *restore = (ShapeRestore *)pkt;

                hdr->setup.control = 0x3000000000000001ULL;
                hdr->setup.registers = 0xEE8ULL;
                hdr->clamp[0] = 5ULL;
                hdr->body.override.test.reg = 0x47ULL;
                if (flags & 0x10) {
                    hdr->body.override.test.data = 0x3000DULL;
                } else {
                    hdr->body.override.test.data = env->test.ad.data;
                }
                hdr->body.override.zbuf.reg = 0x4EULL;
                if (flags & 8) {
                    hdr->body.override.zbuf.data = env->zbuf.ad.data & 0xFFFFFFFEFFFFFFFFULL;
                } else {
                    hdr->body.override.zbuf.data = env->zbuf.ad.data;
                }

                if (shapeFlags & 8) {
                    u64 lo = (u64)(u16)cnt | 0xE000000000000000ULL;
                    u64 hi = ((u64)(primFog | 0x54) << 47) | 0x0000400000000000ULL;
                    hdr->body.override.draw.registers = 0x00412412412412E6ULL;
                    hdr->body.override.draw.control = lo | hi;
                } else {
                    u64 lo = (u64)(u16)cnt | 0x7000000000000000ULL;
                    u64 hi = ((u64)(primFog | 0x56) << 47) | 0x0000400000000000ULL;
                    hdr->body.override.draw.registers = 0x042412E6ULL;
                    hdr->body.override.draw.control = lo | hi;
                }

                restore->setup.control = 0x2000000000008001ULL;
                restore->test = gsEnvQuad(&env->test);
                restore->setup.registers = 0xEEULL;
                restore->zbuf = gsEnvQuad(&env->zbuf);
                pkt += sizeof(ShapeRestore);
            } else {
                hdr->setup.control = 0x1000000000000001ULL;
                hdr->setup.registers = 8ULL;
                hdr->clamp[0] = 5ULL;
                if (shapeFlags & 8) {
                    u64 lo = (((u64)cnt | 0x8000ULL) & 0xFFFFULL) | 0xE000000000000000ULL;
                    u64 hi = ((u64)(primFog | 0x54) << 47) | 0x0000400000000000ULL;
                    hdr->body.draw.control = lo | hi;
                    hdr->body.draw.registers = 0x00412412412412E6ULL;
                } else {
                    u64 lo = (((u64)cnt | 0x8000ULL) & 0xFFFFULL) | 0x7000000000000000ULL;
                    u64 hi = ((u64)(primFog | 0x56) << 47) | 0x0000400000000000ULL;
                    hdr->body.draw.control = lo | hi;
                    hdr->body.draw.registers = 0x042412E6ULL;
                }
            }
            __asm__("" : : "r"(cnt), "r"(shapeFlags), "r"(primFog)); /* DEBT(REG): keep cnt ($a3), shapeFlags ($t9), primFog ($t0) live across GIFtag setup */

            qwc = (s32)(pkt - (u8 *)hdr) / 16;
            if (flags & 4) {
                hdr->dma = qwc + 0x6FFFFFFF;
                func_002B3778();
                __asm__("" : : : "$2"); /* DEBT(ORDER): discard v0 before forming the DMA address. */
                func_002DBA28(D_003F395C, DMA_SCRATCHPAD_CHAIN(hdr));
                func_002B3778();
                func_002B39C0(0x1800);
                return draw->packet;
            }

            if (flags & 0x20) {
                otIdx = draw->params.otIndex;
                if (otIdx < 0) {
                    otIdx = 0;
                } else if (otIdx >= 0x103C) {
                    otIdx = 0x103B;
                }
                OP_OT_LINK_PACKET(D_006F3960, hdr, otIdx, qwc);
                return pkt;
            } else {
                otIdx = *(s32 *)(pkt - 8) / 0x3000;
                if (otIdx < 0) {
                    otIdx = 0;
                } else if (otIdx >= 0x1000) {
                    otIdx = 0xFFF;
                }
                OP_OT_LINK_PACKET(D_006F3B20, hdr, otIdx, qwc);
                return pkt;
            }
        } else {
            if (flags & 4) {
                func_002B39C0(0x1800);
            }
            return pkt;
        }
    }
}
