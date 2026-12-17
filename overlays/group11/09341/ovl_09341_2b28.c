#include "common.h"
#include "chr_vu0.h"

#include "ovl_resident.h"
typedef struct {
    u8 pad00[0x1C];
    void (*visit)(void *);
} VTable_09341_2b28;

typedef struct Chr Chr;
typedef struct {
    u8 pad[0x58];
    Chr *chr;
} EffectOwner_09341_2b28;

typedef struct Node_09341_2b28 {
    VTable_09341_2b28 *vt;
    u8 pad04[4];
    struct Node_09341_2b28 *next;
    u8 pad0C[4];
    struct Node_09341_2b28 *child;
    u8 pad14[6];
    u8 visit_stamp;
    u8 pad1B[5];
    u8 tex_buf[0x60];
    unsigned long q80;
    EffectOwner_09341_2b28 *owner;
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
} Node_09341_2b28;

typedef struct {
    Node_09341_2b28 *node;
    u8 active;
    u8 stamp;
} Visitor_09341_2b28;

typedef struct {
    unsigned long a;
    unsigned long b;
} Copy16_09341_2b28;

typedef union {
    Copy16_09341_2b28 copy;
    float values[4];
} Vec;

typedef struct {
    u8 pad00[8];
    unsigned long q08;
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
    unsigned long q58;
} DrawCtx_09341_2b28;

typedef struct {
    float mtx[4][4];
    float pad40[4];
    DrawCtx_09341_2b28 ctx;
    float light_col[4][4];
    float light_dir[3][4];
    Vec v120;
    Vec v130;
    Node_09341_2b28 *arg1;
    Node_09341_2b28 *arg2;
    Node_09341_2b28 *arg3;
    Node_09341_2b28 *arg4;
} DrawFrame_09341_2b28;

extern s8 D_00373080[];
extern unsigned long D_006F2D10;
extern s32 D_01B00040;
extern float D_01B00960[][4];
extern u_long128 D_01B014C0[];
extern Copy16_09341_2b28 D_01B0DEF0;

extern void Sg_LightGetDir(s32, float *);
extern void Sg_LightGetColor(s32, float *);
extern void Ch_TextureLoadImage(Chr *, s32);
extern void func_0010D4D8(Chr *, s32);
extern float func_00110AF0(Chr *);
extern void *func_002B3888(s32 size);
extern void func_002B39C0(s32 size);
extern int func_002DA928(void *, s32, s32, s32, s32, s32, s32, s32);
extern int func_002DAC50(void *, void *);
extern void func_002F8660(s32);

extern void func_01B02AE0(Node_09341_2b28 **);
extern void func_01B03920(Node_09341_2b28 **);

/* Keep repeated stack addresses local to each vector-library call. */
static __inline__ DrawFrame_09341_2b28 *draw_frame(DrawFrame_09341_2b28 *frame)
{
    register DrawFrame_09341_2b28 *base __asm__("$29") = frame; /* DEBT(REG): pin to match ee-gcc register allocation */
    __asm__("" : "+r"(base)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
    return base;
}

#define NORMALIZE_ROW(stack, index)                                                                \
    {                                                                                              \
        float *row = draw_frame(stack)->mtx[index];                         \
        func_002DCEC8(row, row);                                                                   \
    }

#define NEGATE_ROW(stack, index)                                                                   \
    {                                                                                              \
        float *row = draw_frame(stack)->mtx[index];                         \
        __asm__("" : "+r"(row) : : "$f12");                                                        /* DEBT(ORDER): barrier to match ee-gcc scheduling */ \
        {                                                                                          \
            register float factor __asm__("$f12") = -1.0f;                                         /* DEBT(REG): pin to match ee-gcc register allocation */ \
                                                      \
            func_002DD068(row, row, factor);                                                       \
        }                                                                                          \
    }

#define TRANSFORM_LIGHT(stack, index)                                                              \
    {                                                                                              \
        float *row = draw_frame(stack)->light_dir[index];                   \
        DrawFrame_09341_2b28 *fm = (stack);                                           \
        __asm__("" : "+r"(row) : "r"(fm) : "$5");                                                  /* DEBT(ORDER): barrier to match ee-gcc scheduling */ \
        func_002DCE08(row, fm->mtx, row);                                                          \
    }

void func_01B02B28(Visitor_09341_2b28 *visitor)
{
    DrawFrame_09341_2b28 frame;
    Node_09341_2b28 *root = visitor->node;
    Node_09341_2b28 *node;
    float scale;
    float f94;
    float f98;

    if (root->visit_stamp == visitor->stamp) {
        visitor->active = 0;
    } else {
        Node_09341_2b28 *child = root->child;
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
    __asm__("" : : "m"(frame.v130)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
    frame.v120.copy = frame.v130.copy;

    if (node->flags & 2) {
        Ch_TextureLoadImage(node->owner->chr, -1);
        func_0010D4D8(node->owner->chr, -1);
    }

    if (node->flags & 8) {
        register s32 start_i __asm__("$8"); /* DEBT(REG): pin to match ee-gcc register allocation */
        register s32 i __asm__("$6"); /* DEBT(REG): pin to match ee-gcc register allocation */
        s32 zero_cnt;
        s32 width;
        if (D_01B00040 == 0) {
            node->fA4 -= node->fA8;
        }
        start_i = (s32)(node->fA4 * 256.0f);
        i = start_i;
        __asm__("" : "+r"(i)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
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
            register s32 j __asm__("$7") = i; /* DEBT(REG): pin to match ee-gcc register allocation */
            s32 cond;
            cond = (j < 256);
            zero_cnt = 0;
            if (cond) {
                do {
                    register s32 lo __asm__("$5") = D_00373080[j & 0x1F]; /* DEBT(REG): pin to match ee-gcc register allocation */
                    u8 *p = node->clut + ((j & 0xE0) << 2);
                    register u8 *q __asm__("$5") = p + (lo << 2); /* DEBT(REG): pin to match ee-gcc register allocation */
                    __asm__("" : "+r"(q)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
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
            register s32 ok __asm__("$3") = (zero_cnt < 256); /* DEBT(REG): pin to match ee-gcc register allocation */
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
        register DrawFrame_09341_2b28 *fm __asm__("$29") = &frame; /* DEBT(REG): pin to match ee-gcc register allocation */
        Sg_LightGetColor(index, fm->light_col[0]);
    }
    Sg_LightGetColor(1, draw_frame(&frame)->light_col[1]);
    Sg_LightGetColor(2, draw_frame(&frame)->light_col[2]);
    Sg_LightGetColor(3, draw_frame(&frame)->light_col[3]);

    Sg_LightGetDir(0, draw_frame(&frame)->light_dir[0]);
    draw_frame(&frame)->light_dir[0][3] = 0.0f;
    __asm__("" : : "m"(frame.light_dir[0][3]) : "$4"); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
    Sg_LightGetDir(1, draw_frame(&frame)->light_dir[1]);
    draw_frame(&frame)->light_dir[1][3] = 0.0f;
    __asm__("" : : "m"(frame.light_dir[1][3]) : "$4"); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
    Sg_LightGetDir(2, draw_frame(&frame)->light_dir[2]);
    draw_frame(&frame)->light_dir[2][3] = 0.0f;

    func_002DCF48(frame.mtx, node->transform->matrix);

    NORMALIZE_ROW(&frame, 0);
    {
        float factor = -1.0f;
        __asm__("" : "+f"(factor)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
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
        register float (*colors)[4] __asm__("$8"); /* DEBT(REG): pin to match ee-gcc register allocation */
        register Vec *v120 __asm__("$6"); /* DEBT(REG): pin to match ee-gcc register allocation */
        register Vec *v130 __asm__("$7"); /* DEBT(REG): pin to match ee-gcc register allocation */
        register unsigned long q58 __asm__("$4"); /* DEBT(REG): pin to match ee-gcc register allocation */
        u8 *ctx;
        float (*dirs)[4];
        register float f94_r __asm__("$f2"); /* DEBT(REG): pin to match ee-gcc register allocation */
        float f98_r;
        register float ten __asm__("$f3"); /* DEBT(REG): pin to match ee-gcc register allocation */
        unsigned long q80_r;
        void *pl;

        q58 = D_006F2D10;
        ten = 10.0f;
        v120 = &frame.v120;
        f94_r = node->f94;
        v130 = &frame.v130;
        __asm__("" : "+r"(v120), "+f"(f94_r), "+r"(v130) : "f"(ten)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        colors = frame.light_col;
        __asm__("" : "+r"(colors), "+f"(f94_r), "+r"(node) : "r"(q58)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        f94_r *= scale;
        q80_r = *(unsigned long *)&node->q80;
        pl = *(void**)&node->payload;
        __asm__ volatile("" : "+r"(pl) : "r"(q80_r)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        dirs = frame.light_dir;
        frame.ctx.q58 = q58;
        ctx = (u8 *)&frame.ctx;
        f94_r *= ten;
        __asm__ volatile("" : "+r"(ctx), "+f"(f94_r)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        frame.ctx.q08 = q80_r;
        *(void**)&frame.ctx.payload = pl;
        __asm__ volatile("" : "+r"(v120)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        {
            s32 sz = 0x39F0;
            __asm__("" : "+r"(v120), "+r"(sz)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            *(Vec *volatile *)&frame.ctx.vector30 = v120;
            *(volatile float *)&frame.ctx.f54 = f94_r;
            *(Vec *volatile *)&frame.ctx.vector4C = v130;
            *(void *volatile *)&frame.ctx.light_colors = colors;
            f98_r = *(volatile float *)&node->f98;
            *(void *volatile *)&frame.ctx.light_directions = dirs;
            f98_r *= scale;
            *(void *volatile *)&frame.ctx.matrix = frame.mtx;
            f98_r *= ten;
            f94_r += f98_r;
            frame.ctx.f50 = f94_r;

            {
                ChrSpr *spr;
                u8 *nrm_base;
                register u8 *cur __asm__("$8"); /* DEBT(REG): pin to match ee-gcc register allocation */
                ChrTri *tri;
                register ChrPrim *prim __asm__("$9"); /* DEBT(REG): pin to match ee-gcc register allocation */
                ChrTri *next_tri;
                u_long128 *tbl;
                u32 init_cnt;
                u32 mesh_cnt;

                spr = func_002B3888(sz);

            {
                unsigned long c6 = 6UL;
                register u_long128 *t __asm__("$8"); /* DEBT(REG): pin to match ee-gcc register allocation */
                register u8 *buf0 __asm__("$5"); /* DEBT(REG): pin to match ee-gcc register allocation */
                unsigned long q08;
                u8 *buf_end;
                u_long128 q;
                spr->tex0_reg = c6;
                __asm__ volatile(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                t = D_01B014C0;
                __asm__("" : "+r"(spr) : "r"(t)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                buf0 = spr->dma_buf[0];
                __asm__("" : "+r"(buf0) : : "memory"); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                q08 = frame.ctx.q08;
                __asm__("" : "+r"(spr) : "r"(q08)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                buf_end = spr->dma_buf[1];
                __asm__("" : "+r"(t) : "r"(buf_end)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                q = *(volatile u_long128 *)t;
                *(u8 *volatile *)&spr->buf_end = buf_end;
                t--;
                *(u8 *volatile *)&spr->cur = buf0;
                *(volatile u_long128 *)&spr->gif_tag = q;
                *(volatile unsigned long *)&spr->fog_tex0 = q08;
                *(volatile unsigned long *)&spr->fog_reg = c6;
                *(volatile u32 *)&spr->buf_toggle = 0;
                *(u8 *volatile *)&spr->buf_start = buf0;
                tbl = t;
            }

            __asm__("" : "+r"(spr) : : "memory"); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            {
                register void *scl __asm__("$5") = frame.ctx.vector4C; /* DEBT(REG): pin to match ee-gcc register allocation */
                register void *mtx __asm__("$9") = frame.ctx.matrix; /* DEBT(REG): pin to match ee-gcc register allocation */
                void *col = frame.ctx.vector30;
                CHR_VU0_INIT_STATE(spr, ctx, tbl, mtx, scl, col);
            }

            {
                register ChrPayload *pl __asm__("$7") = frame.ctx.payload; /* DEBT(REG): pin to match ee-gcc register allocation */
                spr->mesh = pl->meshes;
                init_cnt = (spr->mesh_cnt = pl->mesh_cnt);
            }

            if (init_cnt != 0) {
                cur = spr->cur;
                do {
                    ChrMesh *mesh = spr->mesh;
                    ChrModel *model;
                    u8 *vtx;
                    ChrPrim *pr;
                    u32 offC;
                    CHR_VU0_MUL_MTX(spr, mesh->local_mtx);
                    model = mesh->model;
                    vtx = (u8 *)model + model->vtx_off;
                    pr = (ChrPrim *)((u8 *)model + model->prim_off);
                    offC = model->nrm_off;
                    spr->vtx_base = vtx;
                    spr->prim = pr;
                    nrm_base = (u8 *)model + offC;
                    spr->model = model;
                    do {
                        s32 tri_cnt;
                        prim = spr->prim;
                        if (prim->type != 0x10) {
                            goto flush_cur_live; /* DEBT(GOTO): preserve ee-gcc CFG */
                        }
                        tri = (ChrTri *)(prim + 1);
                        tri_cnt = prim->tri_cnt;
                        spr->tri_cnt = tri_cnt;
                        if ((tri_cnt << 16) > 0) {
                            register volatile u32 *d_stat __asm__("$22") = (volatile u32 *)0x1000E010; /* DEBT(REG): pin to match ee-gcc register allocation */
                            register volatile u32 *d2_madr __asm__("$21") = (volatile u32 *)0x1000A010; /* DEBT(REG): pin to match ee-gcc register allocation */
                            register volatile u32 *d2_qwc __asm__("$20") = (volatile u32 *)0x1000A020; /* DEBT(REG): pin to match ee-gcc register allocation */
                            register volatile u32 *d2_chcr __asm__("$19") = (volatile u32 *)0x1000A000; /* DEBT(REG): pin to match ee-gcc register allocation */
                            u32 c4 = 4;
                            goto tri_loop_entry; /* DEBT(GOTO): preserve ee-gcc CFG */
                            do {
                                prim = spr->prim;
                                cur = spr->cur;
                            tri_loop_entry:
                                {
                                    u8 *lim = spr->buf_end - 0x10;
                                    register u8 *vtx_base __asm__("$6"); /* DEBT(REG): pin to match ee-gcc register allocation */
                                    register u32 i0 __asm__("$24"); /* DEBT(REG): pin to match ee-gcc register allocation */
                                    register u32 i1 __asm__("$11"); /* DEBT(REG): pin to match ee-gcc register allocation */
                                    u32 i2;
                                    u32 u0;
                                    u32 v0;
                                    u32 u1;
                                    u32 v1;
                                    register u32 u2 __asm__("$17"); /* DEBT(REG): pin to match ee-gcc register allocation */
                                    register u32 v2 __asm__("$18"); /* DEBT(REG): pin to match ee-gcc register allocation */
                                    ChrVtx *vp0;
                                    ChrVtx *vp1;
                                    ChrVtx *vp2;
                                    if ((u32)(lim - cur) < 0x160U) {
                                        u8 *buf_start;
                                        u32 toggle;
                                        u8 *new_buf;
                                        register u8 *end_adj __asm__("$3"); /* DEBT(REG): pin to match ee-gcc register allocation */
                                        *(unsigned long *)cur = 0x8000UL;
                                        next_tri = tri + 1;
                                        buf_start = spr->buf_start;
                                        i0 = tri->i0;
                                        vtx_base = spr->vtx_base;
                                        i1 = tri->i1;
                                        i2 = tri->i2;
                                        u0 = tri->u0;
                                        v0 = tri->v0;
                                        u1 = tri->u1;
                                        v1 = tri->v1;
                                        u2 = tri->u2;
                                        v2 = tri->v2;
                                        while (*(volatile u32 *)0x1000A000 & 0x100) {
                                        }
                                        __asm__("" : "+r"(buf_start), "+r"(i0), "+r"(i1), "+r"(i2), "+r"(vtx_base) :  : "memory"); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                                        end_adj = buf_start - 0x10;
                                        __asm__ volatile("" : "+r"(end_adj)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                                        {
                                            u32 madr = 0x80000000U;
                                            u32 qwc;
                                            u32 c256;
                                            register u32 c7168 __asm__("$5"); /* DEBT(REG): pin to match ee-gcc register allocation */
                                            *d_stat = c4;
                                            madr = (u32)buf_start | madr;
                                            qwc = (u32)(cur - end_adj);
                                            *d2_madr = madr;
                                            qwc >>= 4;
                                            c256 = 0x100;
                                            *d2_qwc = qwc;
                                            c7168 = 0x1C00;
                                            __asm__ volatile("" : "+r"(qwc), "+r"(c256) : "r"(c7168)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                                            *d2_chcr = c256;
                                            toggle = spr->buf_toggle + 1;
                                            spr->buf_toggle = toggle;
                                            new_buf = (u8 *)spr + ((toggle & 1) * c7168 + 0x1E0);
                                        }
                                        spr->cur = new_buf;
                                        spr->buf_end = new_buf + 0x1C00;
                                        __asm__("" : "+r"(new_buf)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                                        spr->buf_start = new_buf;
                                    } else {
                                        i0 = tri->i0;
                                        next_tri = tri + 1;
                                        vtx_base = spr->vtx_base;
                                        i1 = tri->i1;
                                        i2 = tri->i2;
                                        u0 = tri->u0;
                                        v0 = tri->v0;
                                        u1 = tri->u1;
                                        v1 = tri->v1;
                                        u2 = tri->u2;
                                        v2 = tri->v2;
                                    }
                                    {
                                        register u32 o0 __asm__("$2") = i0 << 4; /* DEBT(REG): pin to match ee-gcc register allocation */
                                        register u32 o1 __asm__("$4") = i1 << 4; /* DEBT(REG): pin to match ee-gcc register allocation */
                                        register u32 o2 __asm__("$3"); /* DEBT(REG): pin to match ee-gcc register allocation */
                                        float f0;
                                        register float f1 __asm__("$f1"); /* DEBT(REG): pin to match ee-gcc register allocation */
                                        vp0 = (ChrVtx *)(vtx_base + o0);
                                        vp1 = (ChrVtx *)(vtx_base + o1);
                                        f0 = vp0->x;
                                        __asm__("" : "+r"(i2) : "r"(vp1), "f"(f0)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                                        o2 = i2 << 4;
                                        vp2 = (ChrVtx *)(vtx_base + o2);
                                        __asm__("" : "+r"(u0) : "r"(vp2)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                                        *(volatile u32 *)&spr->st[0].u = u0;
                                        *(volatile float *)&spr->vtx[0].x = f0;
                                        *(volatile u32 *)&spr->st[0].v = v0;
                                        f0 = vp0->y;
                                        *(volatile u32 *)&spr->st[1].u = u1;
                                        *(volatile float *)&spr->vtx[0].y = f0;
                                        *(volatile u32 *)&spr->st[1].v = v1;
                                        f0 = *(volatile float *)&vp0->z;
                                        *(volatile u32 *)&spr->st[2].u = u2;
                                        *(volatile float *)&spr->vtx[0].z = f0;
                                        *(volatile u32 *)&spr->st[2].v = v2;
                                        f1 = vp1->x;
                                        *(ChrVtx *volatile *)&spr->vp2_save = vp2;
                                        spr->vtx[1].x = f1;
                                        spr->vtx[1].y = vp1->y;
                                        f1 = vp1->z;
                                        spr->vtx[1].z = f1;
                                        spr->vtx[2].x = vp2->x;
                                        f1 = vp2->y;
                                        spr->vtx[2].y = f1;
                                        spr->vtx[2].z = vp2->z;
                                    }
                                    spr->tex0 = ((unsigned long)prim->tex0_hi << 32) | (unsigned long)prim->tex0_lo;
                                    CHR_VU0_DRAW_TRI(spr, tri, nrm_base);
                                    tri = next_tri;
                                }
                                {
                                    s32 tc = spr->tri_cnt - 1;
                                    spr->tri_cnt = tc;
                                    tri_cnt = tc;
                                }
                            } while ((tri_cnt << 16) > 0);
                            cur = spr->cur;
                        }
                        spr->prim = (ChrPrim *)tri;
                    } while (((ChrPrim *)tri)->type != -1);
                    {
                        u32 rem = spr->mesh_cnt - 1;
                        spr->mesh++;
                        spr->mesh_cnt = rem;
                        mesh_cnt = rem & 0xFF;
                    }
                } while (mesh_cnt != 0);
            } else {
                cur = spr->cur;
            }

        flush_cur_live:
            {
                u8 *buf_start = spr->buf_start;
                if (cur != buf_start) {
                    register u8 *end_adj __asm__("$6"); /* DEBT(REG): pin to match ee-gcc register allocation */
                    *(unsigned long *)cur = 0x8000UL;
                    while (*(volatile u32 *)0x1000A000 & 0x100) {
                    }
                    __asm__("" : "+r"(buf_start) : : "memory"); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                    end_adj = buf_start - 0x10;
                    __asm__("" : "+r"(end_adj)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                    {
                        u32 v_stat = 4;
                        volatile u32 *r_madr = (volatile u32 *)0x1000A010;
                        u32 v_madr = (u32)buf_start | 0x80000000U;
                        *((volatile u32 *)0x1000E010) = v_stat;
                        *r_madr = v_madr;
                    }
                    *(volatile u32 *)0x1000A020 = (u32)(cur - end_adj) >> 4;
                    *(volatile u32 *)0x1000A000 = 0x100;
                    while (*(volatile u32 *)0x1000A000 & 0x100) {
                    }
                }
            }
            func_002B39C0(sizeof(ChrSpr));
            }
        }
    }
}
