/* tu_331 0x2b6b50-0x2cec08: medium; ~op (config/tu_map.tsv) */
/* DEBT(NAME): module and names guessed: misc wrappers (see w10.h). */
#include "common.h"
#include "ffx/model_draw.h"
#include "vu0.h"
#include "ffx/q7.h"
#include "ffx/w10.h"
#include "ffx/r7.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(expr) + (offset)))
extern s32 D_004F4140[];

/* DEBT(CAST) */
s32 op_md_size_get(void *arg0) {
    u8 *p = (u8 *)arg0 + 0x20;
    s32 sz;
    s32 t;
    s32 cnt;
    s32 prod;
    while (1) {
        switch (M2C_FIELD(p, s8 *, 1) & 0xF0) {
        case 0x10:
        case 0x20:
            return 0;
        case 0xF0:
            p += 0x10;
            sz = (s32)p - (s32)arg0;
            sz += M2C_FIELD(arg0, s16 *, 0x12) * 6;
            sz += M2C_FIELD(arg0, s16 *, 0x14) * 6;
            return (sz + 0xF) & 0x7FFFFFF0;
        }
        t = M2C_FIELD(p, u8 *, 1) & 7;
        cnt = M2C_FIELD(p, s16 *, 2);
        t = D_004F4140[t];
        prod = t * cnt;
        p = prod + p;
        p += 0x10;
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

extern s32 D_004F4140[];

/* DEBT(FAKE): tex0 split via a real-instruction asm. Every C form of the TBP/CBP
 * extraction either truncates the u64 (dsll32/dsra32 or andi 0xffff) before the
 * s16 subtraction or ties tbp to a1; the target does andi/dsrl32/andi straight on a1. */
void op_md_tex0_change_limit(s32 a, u64 tex0, s32 c, s32 e)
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
    p = ((OmdH *)a)->prim;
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

void op_md_tex0_change(s32 a, u64 b) {
    op_md_tex0_change_limit(a, b, 0, 0x4000);
}

/* DEBT(FAKE) */
void func_002B6E20(s32 a0, u16 a1, u16 a2) {
    register u32 _a1 __asm__("$5") = a1;
    register u32 _a2 __asm__("$6") = a2;
    register u64 t0 __asm__("$2");
    register u64 t1 __asm__("$3");
    register u64 res __asm__("$7");
    __asm__ volatile("" : "+r"(_a1), "+r"(_a2));
    t0 = _a1 & 0x3FFF;
    __asm__ volatile("" : "+r"(_a2), "+r"(t0));
    t1 = _a2 & 0x3FFF;
    res = t0 | (t1 << 37);
    __asm__ volatile("" : "+r"(res));
    op_md_tex0_change(a0, res);
}

/* DEBT(FAKE) */
void func_002B6E40(s32 a0, u16 a1, u16 a2, u16 a3, u16 a4) {
    register u32 _a1 __asm__("$5") = a1;
    register u32 _a2 __asm__("$6") = a2;
    register u64 t0 __asm__("$2");
    register u64 t1 __asm__("$3");
    register u64 res __asm__("$9");
    __asm__ volatile("" : "+r"(_a1), "+r"(_a2));
    t0 = _a1 & 0x3FFF;
    __asm__ volatile("" : "+r"(_a2), "+r"(t0));
    t1 = _a2 & 0x3FFF;
    res = t0 | (t1 << 37);
    __asm__ volatile("" : "+r"(res));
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

s32 op_md_packet_size_check(void) {
    return 0;
}

void func_002B7128(MdcTriangle *a, u8 *b);

s32 op_md_vn_index(u8 *md, u16 *out, u16 *work)
{
    int i;
    OmdH *model = (OmdH *)md;
    MdcTriangleGroup *p;
    MdcTriangle *q;
    u16 *dst;
    u16 *src;
    s16 n;

    model->vna = (u8 *)out - md;
    model->flag |= 8;
    src = work;
    for (i = 0; i < model->vc; i++, src += 0x20) {
        *src = 0;
    }
    p = (MdcTriangleGroup *)model->prim;
    while (p->type != -1) {
        q = p->triangles;
        for (i = 0; i < p->count; i++, q++) {
            func_002B7128(q, (u8 *)work);
        }
        p = (MdcTriangleGroup *)q;
    }
    dst = out;
    *dst = model->nc;
    dst += 8;
    for (i = 0; i < model->vc; i++) {
        src = (u16 *)((i << 6) + (int)work);
        n = *src++;
        *dst++ = n;
        for (; n > 0; n--) {
            *dst++ = *src++;
        }
    }
    return ((s32)dst + 0xF) & 0xFFFFFF0;
}

void func_002B7128(MdcTriangle *a, u8 *b)
{
    s16 *list;
    s16 n;
    s16 *p;
    int i;

    i = 0;
    list = (s16 *)(b + ((u16)a->vertex[0] << 6));
    n = list[0];
    p = list + 1;
    for (; i < n; i++, p++) {
        if (*p == a->normal[0]) {
            goto next1;
        }
    }
    *p = a->normal[0];
    list[0] = n + 1;
next1:
    i = 0;
    list = (s16 *)(b + ((u16)a->vertex[1] << 6));
    n = list[0];
    p = list + 1;
    for (; i < n; i++, p++) {
        if (*p == a->normal[1]) {
            goto next2;
        }
    }
    *p = a->normal[1];
    list[0] = n + 1;
next2:
    i = 0;
    list = (s16 *)(b + ((u16)a->vertex[2] << 6));
    n = list[0];
    p = list + 1;
    for (; i < n; i++, p++) {
        if (*p == a->normal[2]) {
            goto next3;
        }
    }
    *p = a->normal[2];
    list[0] = n + 1;
next3:;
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
        /* DEBT(ORDER): advance the cursor separately on the absolute and relative paths. */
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

void func_002B7590(void *model, void *matrix, void *local, void *transform, int packet)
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
    block.request.x04 = packet;
    block.request.drawId = 0x88;
    block.request.x0C.word = 0;
    block.request.color.packed = 0x80808080;
    block.request.x1C = 0x40404040;
    block.request.x44 = matrix;
    block.request.matrix = matrix;
    block.request.lightColors = (Vec4 *)D_004F4210;
    block.request.lightPositions = (Vec4 *)D_007641B0;
    block.request.localMatrix = local;
    block.request.packet = (u8 *)0x6C00000;
    OP_MD_CLEAR_POINTS(&block.request);
    block.request.x40 = 0;
    func_002C9B78(model, &block.request);
}


void op_md_draw_map_test(int model, void *matrix, int packet)
{
    OpMdDrawReq req;

    req.matrix = matrix;
    req.x04 = packet;
    req.drawId = 0x88;
    req.color.packed = 0x80808080;
    req.flags = 0x41C;
    req.x0C.word = 0;
    req.uv.packed = 0;
    req.x1C = 0;
    req.x44 = 0;
    req.packet = 0;
    OP_MD_CLEAR_POINTS(&req);
    req.x40 = 0;
    func_002BCB60(model, &req);
}


extern s32 D_004F4380;
extern u8 D_004F3FD0[];
extern u8 D_004F4010[];
void func_002B56D8(void *a, void *b, void *c);
int func_002C19A0(int a, void *req);
int func_002C0068(int a, void *req);
int func_002BAF68(int a, void *req);
int func_002B7FB0(int a, void *req);
int op_md_one8_fog(int a, void *req);
int op_md_one8(int a, void *req);
void func_002CA930(void *md, void *req, void *a2, float f);

int op1_md_draw(int a, OpMdDrawReq *req)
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
        func_002C9B78(e->pkt, req);
    }
    req->matrix = saved_20;
    req->localMatrix = saved_2C;
    return ret;
}

int func_002B7CE8(MdcHdr *mdc, OpMdDrawReq *req, void *m2, void *m3, void *m4, void *a5, float f, void *m6)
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
        func_002CA930(e->pkt, req, a5, f);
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
        int c10 = 0x10;
        int stride = sizeof(MdcTriangle);

        do {
            u8 *md = e->pkt;
            MdcTriangleGroup *p = (MdcTriangleGroup *)((OmdH *)md)->prim;
            register int tag __asm__("$3"); /* DEBT(REG): test the primitive type through v1 */

            e++;
            tag = p->type;
            if (tag == c10) {
                int next_i = i + 1;

                do {
                    int k = p->count;

                    total += k;
                    p = (MdcTriangleGroup *)((u8 *)p + k * stride);
                    p++;
                } while (p->type == c10);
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

/* One mesh of a bounding-box model: its vertex quads start off bytes from the mesh header. */
typedef struct {
    u8 pad0[8];
    s32 off;
    u8 pad1[6];
    s16 count;
} BboxMesh;

typedef struct {
    BboxMesh *mesh;
    void *mtx;
    u8 pad[8];
} BboxPart;

typedef struct {
    u8 pad0[4];
    u16 count;
    u8 pad1[10];
    BboxPart parts[1];
} BboxModel;

/* Transforms every vertex of every mesh of model and grows the box [min, max] (xyz) around them. */
void func_002B7EA0(BboxModel *model, void *view, float *min, float *max)
{
    float m[4][4];
    /* DEBT(REG): mesh, vertex pointer, vertex count and part in s0..s3, as in the original. */
    register BboxMesh *mesh __asm__("$16");
    register u8 *v __asm__("$17");
    register int k __asm__("$18");
    register BboxPart *part __asm__("$19");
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
    part = model->parts;
    if (n <= 0)
        goto end;
next:
    mesh = part->mesh;
    v = (u8 *)(mesh->off + (int)mesh);
    k = mesh->count;
    func_002B56D8(m, view, part->mtx);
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
    v += 0x10;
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

INCLUDE_HASM("game/op/op_2B6B50", func_002B7FB0);
INCLUDE_RODATA("build/ee_asm/game/op/op_2B6B50/rodata", jtbl_00575D30);

INCLUDE_HASM("game/op/op_2B6B50", func_002BAF68);

INCLUDE_HASM("game/op/op_2B6B50", func_002BCB60);
INCLUDE_RODATA("build/ee_asm/game/op/op_2B6B50/rodata", jtbl_00575D50);

INCLUDE_HASM("game/op/op_2B6B50", func_002C0068);

INCLUDE_HASM("game/op/op_2B6B50", func_002C19A0);
INCLUDE_RODATA("build/ee_asm/game/op/op_2B6B50/rodata", jtbl_00575DE0);

INCLUDE_HASM("game/op/op_2B6B50", op_md_one8);
INCLUDE_RODATA("build/ee_asm/game/op/op_2B6B50/rodata", jtbl_00575E50);

INCLUDE_HASM("game/op/op_2B6B50", op_md_one8_fog);
INCLUDE_RODATA("build/ee_asm/game/op/op_2B6B50/rodata", jtbl_00575EA0);

INCLUDE_HASM("game/op/op_2B6B50", func_002C9B78);

INCLUDE_HASM("game/op/op_2B6B50", func_002CA930);

INCLUDE_HASM("game/op/op_2B6B50", func_002CBCC0);
INCLUDE_RODATA("build/ee_asm/game/op/op_2B6B50/rodata", jtbl_00575F20);

INCLUDE_HASM("game/op/op_2B6B50", func_002CD590);
