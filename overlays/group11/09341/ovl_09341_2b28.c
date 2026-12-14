#include "common.h"
#include "chr_vu0.h"

typedef struct {
    u8 pad00[0x1C];
    void (*visit)(void *);
} VTable;

typedef struct Chr Chr;
typedef struct {
    u8 pad[0x58];
    Chr *chr;
} EffectOwner;

typedef struct Node {
    VTable *vt;
    u8 pad04[4];
    struct Node *next;
    u8 pad0C[4];
    struct Node *child;
    u8 pad14[6];
    u8 visit_stamp;
    u8 pad1B[5];
    u8 tex_buf[0x60];
    unsigned long q80;
    EffectOwner *owner;
    struct {
        u8 pad00[0xA0];
        float matrix[4][4];
    } *transform;
    void *payload;
    float f94;
    float f98;
    float f9C;
    float fA0;
    float fA4;
    float fA8;
    u8 *clut;
    s16 hB0;
    u8 padB2[2];
    u16 flags;
    u8 padB6[2];
    u16 ramp_width;
    s16 countdown;
    u8 bBC;
} Node;

typedef struct {
    Node *node;
    u8 active;
    u8 stamp;
} Visitor;

typedef struct {
    unsigned long a;
    unsigned long b;
} Copy16;

typedef union {
    Copy16 copy;
    float values[4];
} Vec;

typedef struct {
    u8 pad00[8];
    volatile unsigned long q08;
    float (*light_colors)[4];
    float (*light_directions)[4];
    u8 pad18[0x18];
    Vec *vector30;
    u8 pad34[0x10];
    float (*matrix)[4];
    void *payload;
    Vec *vector4C;
    float f50;
    float f54;
    volatile unsigned long q58;
} DrawCtx;

typedef struct {
    float mtx[4][4];
    float pad40[4];
    DrawCtx ctx;
    float light_col[4][4];
    float light_dir[3][4];
    Vec v120;
    Vec v130;
    Node *arg1;
    Node *arg2;
    Node *arg3;
    Node *arg4;
} DrawFrame;

extern s8 D_00373080[];
extern unsigned long D_006F2D10;
extern s32 D_01B00040;
extern float D_01B00960[][4];
extern u_long128 D_01B014C0[];
extern Copy16 D_01B0DEF0;

extern void Sg_LightGetDir(s32, float *);
extern void Sg_LightGetColor(s32, float *);
extern void Ch_TextureLoadImage(Chr *, s32);
extern void func_0010D4D8(Chr *, s32);
extern float func_00110AF0(Chr *);
extern void *func_002B3888(s32 size);
extern void func_002B39C0(s32 size);
extern void func_002DA928(void *, s32, s32, s32, s32, s32, s32, s32);
extern void func_002DAC50(void *, void *);
extern void func_002DCE08(float *, float (*)[4], float *);
extern void func_002DCE38(float (*)[4], float (*)[4], float (*)[4]);
extern void func_002DCEC8(float *, float *);
extern void func_002DCF48(float (*)[4], float (*)[4]);
extern void func_002DD068(float *, float *, float);
extern void func_002F8660(s32);

extern void func_01B02AE0(Node **);
extern void func_01B03920(Node **);

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(expr) + (offset)))

/* Keep repeated stack addresses local to each vector-library call. */
static __inline__ DrawFrame *draw_frame(DrawFrame *frame)
{
    register DrawFrame *base __asm__("$29") = frame;
    __asm__("" : "+r"(base));
    return base;
}

#define NORMALIZE_ROW(stack, index)                                                                \
    {                                                                                              \
        register float *row __asm__("$4") = draw_frame(stack)->mtx[index];                         \
        func_002DCEC8(row, row);                                                                   \
    }

#define NEGATE_ROW(stack, index)                                                                   \
    {                                                                                              \
        register float *row __asm__("$4") = draw_frame(stack)->mtx[index];                         \
        __asm__("" : "+r"(row) : : "$f12");                                                        \
        {                                                                                          \
            register float factor __asm__("$f12") = -1.0f;                                         \
            __asm__("" : "+f"(factor) : "r"(row) : "$5");                                          \
            func_002DD068(row, row, factor);                                                       \
        }                                                                                          \
    }

#define TRANSFORM_LIGHT(stack, index)                                                              \
    {                                                                                              \
        register float *row __asm__("$4") = draw_frame(stack)->light_dir[index];                   \
        register DrawFrame *fm __asm__("$29") = (stack);                                           \
        __asm__("" : "+r"(row) : "r"(fm) : "$5");                                                  \
        func_002DCE08(row, fm->mtx, row);                                                          \
    }

void func_01B02B28(Visitor *visitor)
{
    DrawFrame frame;
    Node *root = visitor->node;
    Node *node;
    float scale;
    float f94;
    float f98;

    if (root->visit_stamp == visitor->stamp) {
        visitor->active = 0;
    } else {
        Node *child = root->child;
        while (child != root) {
            visitor->node = child;
            child = child->next;
            visitor->node->vt->visit(visitor);
        }
        visitor->node = root;
        root->visit_stamp = visitor->stamp;
        visitor->active = 1;
    }

    if ((visitor->active & 1) == 0) {
        return;
    }

    node = visitor->node;
    if (D_01B00040 == 0) {
        if (--node->countdown == -1) {
            frame.arg1 = node;
            func_01B03920(&frame.arg1);
            frame.arg2 = node;
            func_01B02AE0(&frame.arg2);
            return;
        }
        if (node->flags & 4) {
            float v = node->f94 + node->fA0;
            node->f94 = v;
            if (node->fA0 > 0.0f) {
                if (v > node->f9C) {
                    node->f94 = node->f9C;
                    node->flags &= ~4;
                }
            } else {
                if (v < node->f9C) {
                    node->f94 = node->f9C;
                    node->flags &= ~4;
                }
            }
        }
    }

    frame.v130.copy = D_01B0DEF0;
    __asm__("" : : "m"(frame.v130));
    frame.v120.copy = frame.v130.copy;

    if (node->flags & 2) {
        Ch_TextureLoadImage(node->owner->chr, -1);
        func_0010D4D8(node->owner->chr, -1);
    }

    if (node->flags & 8) {
        register s32 start_i __asm__("$8");
        register s32 i __asm__("$6");
        s32 zero_cnt;
        register s32 width __asm__("$4");
        if (D_01B00040 == 0) {
            node->fA4 -= node->fA8;
        }
        start_i = (s32)(node->fA4 * 256.0f);
        i = start_i;
        __asm__("" : "+r"(i));
        if (i < 0) {
            i = 0;
        }
        width = node->ramp_width;
        for (; i < 256 && i < start_i + width; i++) {
            u8 *p = node->clut + ((i & 0xE0) << 2);
            p += D_00373080[i & 0x1F] << 2;
            p[3] = (u8)(s32)(((float)(i - start_i) / (float)width) * 128.0f);
        }
        {
            register s32 j __asm__("$7") = i;
            s32 cond;
            __asm__("" : "+r"(j));
            cond = (j < 256);
            __asm__ volatile("" : "+r"(cond));
            zero_cnt = 0;
            if (cond) {
                do {
                    register s32 lo __asm__("$5") = D_00373080[j & 0x1F];
                    u8 *p = node->clut + ((j & 0xE0) << 2);
                    register u8 *q __asm__("$5") = p + (lo << 2);
                    __asm__("" : "+r"(q));
                    q[3] = 0;
                    zero_cnt++;
                    j++;
                } while (j < 256);
            }
        }
        func_002DA928(node->tex_buf, node->hB0, 4, node->bBC, 0, 0, 16, 16);
        func_002F8660(0);
        func_002DAC50(node->tex_buf, node->clut);
        {
            register s32 ok __asm__("$3") = (zero_cnt < 256);
            if (!ok) {
                frame.arg3 = node;
                func_01B03920(&frame.arg3);
                frame.arg4 = node;
                func_01B02AE0(&frame.arg4);
                return;
            }
        }
    }

    {
        int index = 0;
        register DrawFrame *fm __asm__("$29") = &frame;
        Sg_LightGetColor(index, fm->light_col[0]);
    }
    Sg_LightGetColor(1, draw_frame(&frame)->light_col[1]);
    Sg_LightGetColor(2, draw_frame(&frame)->light_col[2]);
    Sg_LightGetColor(3, draw_frame(&frame)->light_col[3]);

    Sg_LightGetDir(0, draw_frame(&frame)->light_dir[0]);
    draw_frame(&frame)->light_dir[0][3] = 0.0f;
    __asm__("" : : "m"(frame.light_dir[0][3]) : "$4");
    Sg_LightGetDir(1, draw_frame(&frame)->light_dir[1]);
    draw_frame(&frame)->light_dir[1][3] = 0.0f;
    __asm__("" : : "m"(frame.light_dir[1][3]) : "$4");
    Sg_LightGetDir(2, draw_frame(&frame)->light_dir[2]);
    draw_frame(&frame)->light_dir[2][3] = 0.0f;

    func_002DCF48(frame.mtx, node->transform->matrix);

    NORMALIZE_ROW(&frame, 0);
    {
        float factor = -1.0f;
        __asm__("" : "+f"(factor));
        {
            float *row = draw_frame(&frame)->mtx[0];
            func_002DD068(row, row, factor);
        }
    }
    NORMALIZE_ROW(&frame, 1);
    NEGATE_ROW(&frame, 1);
    NORMALIZE_ROW(&frame, 2);
    NEGATE_ROW(&frame, 2);

    TRANSFORM_LIGHT(&frame, 0);
    TRANSFORM_LIGHT(&frame, 1);
    TRANSFORM_LIGHT(&frame, 2);

    func_002DCE38(frame.mtx, D_01B00960, node->transform->matrix);

    scale = func_00110AF0(node->owner->chr);
    frame.v130.values[3] = scale;

    {
        register float (*colors)[4] __asm__("$8");
        register Vec *v120 __asm__("$6");
        register Vec *v130 __asm__("$7");
        register unsigned long q58 __asm__("$4");
        register u8 *ctx __asm__("$16");
        register float (*dirs)[4] __asm__("$5");
        register float f94_r __asm__("$f2");
        register float f98_r __asm__("$f1");
        register float ten __asm__("$f3");
        register unsigned long q80_r __asm__("$3");
        void *pl;

        q58 = D_006F2D10;
        ten = 10.0f;
        v120 = &frame.v120;
        f94_r = node->f94;
        v130 = &frame.v130;
        __asm__("" : "+r"(v120), "+f"(f94_r), "+r"(v130) : "f"(ten));
        colors = frame.light_col;
        __asm__("" : "+r"(colors), "+f"(f94_r) : "r"(q58));
        f94_r *= scale;
        __asm__("" : "+r"(node) : "f"(f94_r));
        q80_r = *(volatile unsigned long *)&node->q80;
        pl = *(void *volatile *)&node->payload;
        __asm__ volatile("" : "+r"(pl) : "r"(q80_r));
        dirs = frame.light_dir;
        __asm__("" : "+r"(dirs) : "r"(pl));
        frame.ctx.q58 = q58;
        __asm__ volatile("");
        ctx = (u8 *)&frame.ctx;
        f94_r *= ten;
        __asm__ volatile("" : "+r"(ctx), "+f"(f94_r));
        frame.ctx.q08 = q80_r;
        *(void *volatile *)&frame.ctx.payload = pl;
        __asm__ volatile("" : "+r"(v120));
        {
            register s32 sz __asm__("$4") = 0x39F0;
            __asm__("" : "+r"(v120), "+r"(sz));
            *(Vec *volatile *)&frame.ctx.vector30 = v120;
            *(volatile float *)&frame.ctx.f54 = f94_r;
            *(Vec *volatile *)&frame.ctx.vector4C = v130;
            *(void *volatile *)&frame.ctx.light_colors = colors;
            f98_r = *(volatile float *)&node->f98;
            *(void *volatile *)&frame.ctx.light_directions = dirs;
            f98_r *= scale;
            __asm__("" : "+f"(f98_r) : "m"(frame.ctx.light_directions));
            *(void *volatile *)&frame.ctx.matrix = frame.mtx;
            f98_r *= ten;
            f94_r += f98_r;
            frame.ctx.f50 = f94_r;

            {
                register u8 *spr __asm__("$10");
                register u8 *nrm_base __asm__("$23");
                register u8 *cur __asm__("$8");
                register u8 *tri __asm__("$7");
                register u8 *prim __asm__("$9");
                register u8 *next_tri __asm__("$25");
                u_long128 *tbl;
                u32 init_cnt;
                u32 mesh_cnt;

                spr = func_002B3888(sz);
            __asm__("" : "+r"(spr)); /* DEBT(CSE): keep spr in $t2 */

            {
                register unsigned long c6 __asm__("$6") = 6UL;
                register u_long128 *t __asm__("$8");
                register u8 *buf0 __asm__("$5");
                register unsigned long q08 __asm__("$4");
                register u8 *buf_end __asm__("$3");
                register u_long128 q __asm__("$2");
                M2C_FIELD(spr, unsigned long *, 0x18) = c6;
                __asm__ volatile("");
                t = D_01B014C0;
                __asm__("" : "+r"(spr) : "r"(t));
                buf0 = spr + 0x1E0;
                __asm__("" : "+r"(buf0) : : "memory");
                q08 = frame.ctx.q08;
                __asm__("" : "+r"(spr) : "r"(q08));
                buf_end = spr + 0x1DE0;
                __asm__("" : "+r"(t) : "r"(buf_end));
                q = *(volatile u_long128 *)t;
                *(u8 *volatile *)(spr + 0x108) = buf_end;
                t--;
                *(u8 *volatile *)(spr + 0x10C) = buf0;
                *(volatile u_long128 *)spr = q;
                *(volatile unsigned long *)(spr + 0x110) = q08;
                *(volatile unsigned long *)(spr + 0x118) = c6;
                *(volatile u32 *)(spr + 0x100) = 0;
                *(u8 *volatile *)(spr + 0x104) = buf0;
                tbl = t;
            }

            __asm__("" : "+r"(spr) : : "memory");
            {
                register void *scl __asm__("$5") = frame.ctx.vector4C;
                register void *mtx __asm__("$9") = frame.ctx.matrix;
                register void *col __asm__("$6") = frame.ctx.vector30;
                CHR_VU0_INIT_STATE(spr, ctx, tbl, mtx, scl, col);
            }

            {
                register u8 *pl __asm__("$7") = frame.ctx.payload;
                M2C_FIELD(spr, u8 **, 0x1DC) = pl + 0x10;
                init_cnt = (M2C_FIELD(spr, u8 *, 0x39E6) = M2C_FIELD(pl, u8 *, 4));
            }

            if (init_cnt != 0) {
                cur = M2C_FIELD(spr, u8 **, 0x10C);
                do {
                    u8 *mesh = M2C_FIELD(spr, u8 **, 0x1DC);
                    u8 *model;
                    u8 *vtx, *pr;
                    register u32 offC __asm__("$5");
                    CHR_VU0_MUL_MTX(spr, M2C_FIELD(mesh, void **, 4));
                    model = M2C_FIELD(mesh, u8 **, 0);
                    vtx = model + M2C_FIELD(model, u32 *, 8);
                    pr = model + M2C_FIELD(model, u32 *, 4);
                    __asm__("" : "+r"(vtx));
                    offC = M2C_FIELD(model, u32 *, 0xC);
                    *(volatile u8 **)(spr + 0x1D4) = vtx;
                    *(volatile u8 **)(spr + 0x1D8) = pr;
                    __asm__("" : "+r"(offC) : : "memory");
                    nrm_base = model + offC;
                    M2C_FIELD(spr, u8 **, 0x1D0) = model;
                    __asm__("" : : : "memory");
                    do {
                        register s32 tri_cnt __asm__("$2");
                        prim = M2C_FIELD(spr, u8 **, 0x1D8);
                        if (M2C_FIELD(prim, s8 *, 1) != 0x10) {
                            goto flush_cur_live;
                        }
                        tri = prim + 0x20;
                        tri_cnt = M2C_FIELD(prim, u16 *, 2);
                        M2C_FIELD(spr, u16 *, 0x39E4) = tri_cnt;
                        if ((tri_cnt << 16) > 0) {
                            register volatile u32 *d_stat __asm__("$22") = (volatile u32 *)0x1000E010;
                            register volatile u32 *d2_madr __asm__("$21") = (volatile u32 *)0x1000A010;
                            register volatile u32 *d2_qwc __asm__("$20") = (volatile u32 *)0x1000A020;
                            register volatile u32 *d2_chcr __asm__("$19") = (volatile u32 *)0x1000A000;
                            register u32 c4 __asm__("$30") = 4;
                            goto tri_loop_entry;
                            do {
                                prim = M2C_FIELD(spr, u8 **, 0x1D8);
                                cur = M2C_FIELD(spr, u8 **, 0x10C);
                            tri_loop_entry:
                                {
                                    u8 *lim = M2C_FIELD(spr, u8 **, 0x108) - 0x10;
                                    register u8 *vtx_base __asm__("$6");
                                    register u32 i0 __asm__("$24");
                                    register u32 i1 __asm__("$11");
                                    register u32 i2 __asm__("$12");
                                    register u32 u0 __asm__("$13");
                                    register u32 v0 __asm__("$14");
                                    register u32 u1 __asm__("$15");
                                    register u32 v1 __asm__("$16");
                                    register u32 u2 __asm__("$17");
                                    register u32 v2 __asm__("$18");
                                    register u8 *vp0 __asm__("$2");
                                    register u8 *vp1 __asm__("$4");
                                    register u8 *vp2 __asm__("$3");
                                    __asm__("" : "+r"(lim));
                                    if ((u32)(lim - cur) < 0x160U) {
                                        register u8 *buf_start __asm__("$4");
                                        u32 toggle;
                                        register u8 *new_buf __asm__("$3");
                                        register u8 *end_adj __asm__("$3");
                                        M2C_FIELD(cur, unsigned long *, 0) = 0x8000UL;
                                        next_tri = tri + 0x1C;
                                        buf_start = M2C_FIELD(spr, u8 **, 0x104);
                                        i0 = M2C_FIELD(tri, u16 *, 0);
                                        vtx_base = M2C_FIELD(spr, u8 **, 0x1D4);
                                        i1 = M2C_FIELD(tri, u16 *, 2);
                                        i2 = M2C_FIELD(tri, u16 *, 4);
                                        u0 = M2C_FIELD(tri, u16 *, 8);
                                        v0 = M2C_FIELD(tri, u16 *, 0xA);
                                        u1 = M2C_FIELD(tri, u16 *, 0xC);
                                        v1 = M2C_FIELD(tri, u16 *, 0xE);
                                        u2 = M2C_FIELD(tri, u16 *, 0x10);
                                        v2 = M2C_FIELD(tri, u16 *, 0x12);
                                        while (*(volatile u32 *)0x1000A000 & 0x100) {
                                        }
                                        __asm__("" : "+r"(buf_start) : : "memory");
                                        end_adj = buf_start - 0x10;
                                        __asm__ volatile("" : "+r"(end_adj));
                                        {
                                            register u32 madr __asm__("$2") = 0x80000000U;
                                            u32 qwc;
                                            register u32 c256 __asm__("$4");
                                            register u32 c7168 __asm__("$5");
                                            __asm__("" : "+r"(madr));
                                            *d_stat = c4;
                                            __asm__ volatile("" : "+r"(madr), "+r"(end_adj));
                                            madr = (u32)buf_start | madr;
                                            qwc = (u32)(cur - end_adj);
                                            *d2_madr = madr;
                                            __asm__ volatile("" : "+r"(qwc));
                                            qwc >>= 4;
                                            __asm__ volatile("" : "+r"(qwc));
                                            c256 = 0x100;
                                            __asm__("" : "+r"(qwc) : "r"(c256));
                                            *d2_qwc = qwc;
                                            __asm__ volatile("" : "+r"(c256));
                                            c7168 = 0x1C00;
                                            __asm__("" : "+r"(c256) : "r"(c7168));
                                            *d2_chcr = c256;
                                            toggle = M2C_FIELD(spr, u32 *, 0x100) + 1;
                                            M2C_FIELD(spr, u32 *, 0x100) = toggle;
                                            new_buf = spr + ((toggle & 1) * c7168 + 0x1E0);
                                        }
                                        M2C_FIELD(spr, u8 **, 0x10C) = new_buf;
                                        M2C_FIELD(spr, u8 **, 0x108) = new_buf + 0x1C00;
                                        __asm__("" : "+r"(new_buf));
                                        M2C_FIELD(spr, u8 **, 0x104) = new_buf;
                                    } else {
                                        i0 = M2C_FIELD(tri, u16 *, 0);
                                        next_tri = tri + 0x1C;
                                        vtx_base = M2C_FIELD(spr, u8 **, 0x1D4);
                                        i1 = M2C_FIELD(tri, u16 *, 2);
                                        i2 = M2C_FIELD(tri, u16 *, 4);
                                        u0 = M2C_FIELD(tri, u16 *, 8);
                                        v0 = M2C_FIELD(tri, u16 *, 0xA);
                                        u1 = M2C_FIELD(tri, u16 *, 0xC);
                                        v1 = M2C_FIELD(tri, u16 *, 0xE);
                                        u2 = M2C_FIELD(tri, u16 *, 0x10);
                                        v2 = M2C_FIELD(tri, u16 *, 0x12);
                                    }
                                    __asm__("" : "+r"(i0), "+r"(i1), "+r"(i2), "+r"(vtx_base));
                                    {
                                        register u32 o0 __asm__("$2") = i0 << 4;
                                        register u32 o1 __asm__("$4") = i1 << 4;
                                        register u32 o2 __asm__("$3");
                                        float f0;
                                        register float f1 __asm__("$f1");
                                        vp0 = vtx_base + o0;
                                        vp1 = vtx_base + o1;
                                        f0 = M2C_FIELD(vp0, float *, 0);
                                        __asm__("" : "+r"(i2) : "r"(vp1), "f"(f0));
                                        o2 = i2 << 4;
                                        vp2 = vtx_base + o2;
                                        __asm__("" : "+r"(u0) : "r"(vp2));
                                        *(volatile u32 *)(spr + 0xD0) = u0;
                                        *(volatile float *)(spr + 0x60) = f0;
                                        *(volatile u32 *)(spr + 0xD4) = v0;
                                        f0 = M2C_FIELD(vp0, float *, 4);
                                        *(volatile u32 *)(spr + 0xE0) = u1;
                                        *(volatile float *)(spr + 0x64) = f0;
                                        *(volatile u32 *)(spr + 0xE4) = v1;
                                        f0 = *(volatile float *)(vp0 + 8);
                                        *(volatile u32 *)(spr + 0xF0) = u2;
                                        *(volatile float *)(spr + 0x68) = f0;
                                        *(volatile u32 *)(spr + 0xF4) = v2;
                                        f1 = M2C_FIELD(vp1, float *, 0);
                                        *(u8 *volatile *)(spr + 0x39E0) = vp2;
                                        *(volatile float *)(spr + 0x70) = f1;
                                        M2C_FIELD(spr, float *, 0x74) = M2C_FIELD(vp1, float *, 4);
                                        f1 = M2C_FIELD(vp1, float *, 8);
                                        M2C_FIELD(spr, float *, 0x78) = f1;
                                        M2C_FIELD(spr, float *, 0x80) = M2C_FIELD(vp2, float *, 0);
                                        f1 = M2C_FIELD(vp2, float *, 4);
                                        M2C_FIELD(spr, float *, 0x84) = f1;
                                        M2C_FIELD(spr, float *, 0x88) = M2C_FIELD(vp2, float *, 8);
                                    }
                                    M2C_FIELD(spr, unsigned long *, 0x10) =
                                        ((unsigned long)M2C_FIELD(prim, u32 *, 0xC) << 32) |
                                        (unsigned long)M2C_FIELD(prim, u32 *, 8);
                                    CHR_VU0_DRAW_TRI(spr, tri, nrm_base);
                                    tri = next_tri;
                                }
                                {
                                    register s32 tc __asm__("$6") = M2C_FIELD(spr, u16 *, 0x39E4) - 1;
                                    M2C_FIELD(spr, u16 *, 0x39E4) = tc;
                                    tri_cnt = tc;
                                }
                            } while ((tri_cnt << 16) > 0);
                            cur = M2C_FIELD(spr, u8 **, 0x10C);
                        }
                        M2C_FIELD(spr, u8 **, 0x1D8) = tri;
                    } while (M2C_FIELD(tri, s8 *, 1) != -1);
                    {
                        register u32 rem __asm__("$2") = M2C_FIELD(spr, u8 *, 0x39E6) - 1;
                        M2C_FIELD(spr, u8 **, 0x1DC) += 0x10;
                        M2C_FIELD(spr, u8 *, 0x39E6) = rem;
                        mesh_cnt = rem & 0xFF;
                    }
                } while (mesh_cnt != 0);
            } else {
                cur = M2C_FIELD(spr, u8 **, 0x10C);
            }

        flush_cur_live:
            {
                u8 *buf_start = M2C_FIELD(spr, u8 **, 0x104);
                if (cur != buf_start) {
                    register u8 *end_adj __asm__("$6");
                    M2C_FIELD(cur, unsigned long *, 0) = 0x8000UL;
                    while (*(volatile u32 *)0x1000A000 & 0x100) {
                    }
                    __asm__("" : "+r"(buf_start) : : "memory");
                    end_adj = buf_start - 0x10;
                    __asm__("" : "+r"(end_adj));
                    {
                        register u32 v_stat __asm__("$3") = 4;
                        register volatile u32 *r_stat __asm__("$2") = (volatile u32 *)0x1000E010;
                        register volatile u32 *r_madr __asm__("$5") = (volatile u32 *)0x1000A010;
                        register u32 v_madr __asm__("$4") = (u32)buf_start | 0x80000000U;
                        *r_stat = v_stat;
                        *r_madr = v_madr;
                    }
                    *(volatile u32 *)0x1000A020 = (u32)(cur - end_adj) >> 4;
                    *(volatile u32 *)0x1000A000 = 0x100;
                    while (*(volatile u32 *)0x1000A000 & 0x100) {
                    }
                }
            }
            func_002B39C0(0x39F0);
            __asm__ volatile("");
            }
        }
    }
}
