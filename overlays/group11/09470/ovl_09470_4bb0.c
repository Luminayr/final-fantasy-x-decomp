#include "common.h"

#include "ovl_resident.h"
typedef struct {
    u8 pad00[0x1C];
    void (*visit)(void *);
} VTable_09470_4bb0;

typedef struct Chr Chr;
typedef struct {
    u8 pad[0x58];
    Chr *chr;
} EffectOwner_09470_4bb0;
typedef struct Node_09470_4bb0 {
    VTable_09470_4bb0 *vt;
    u8 pad04[4];
    struct Node_09470_4bb0 *next;
    u8 pad0C[4];
    struct Node_09470_4bb0 *child;
    u8 pad14[6];
    u8 visit_stamp;
    u8 pad1B[0x65];
    unsigned long q80;
    EffectOwner_09470_4bb0 *owner;
    struct {
        u8 pad00[0xa0];
        float matrix[4][4];
    } *transform;
    void *payload;
    float f94;
    float f98;
    u8 pad9C[0x18];
    u16 flags;
    u8 padB6[4];
    s16 countdown;
} Node_09470_4bb0;

typedef struct {
    Node_09470_4bb0 *node;
    u8 active;
    u8 stamp;
} Visitor_09470_4bb0;

typedef struct {
    unsigned long a;
    unsigned long b;
} Copy16_09470_4bb0;
typedef union {
    Copy16_09470_4bb0 copy;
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
} DrawCtx_09470_4bb0;

extern unsigned long D_006F2D10;
extern float D_01B00840[][4];
extern Copy16_09470_4bb0 D_01B701D0;

extern void Sg_LightGetDir(s32, float *);
extern void Sg_LightGetColor(s32, float *);
extern void Ch_TextureLoadImage(Chr *, s32);
extern void func_0010D4D8(Chr *, s32);
extern float func_00110AF0(Chr *);

extern void func_01B03F40(DrawCtx_09470_4bb0 *);
extern void func_01B04B68(Node_09470_4bb0 **);
extern void func_01B04EC8(Node_09470_4bb0 **);

typedef struct {
    float mtx[4][4];
    float pad40[4];
    DrawCtx_09470_4bb0 ctx;
    float light_col[4][4];
    float light_dir[3][4];
    Vec v120;
    Vec v130;
    Node_09470_4bb0 *arg1;
    Node_09470_4bb0 *arg2;
} DrawFrame_09470_4bb0;

/* Keep repeated stack addresses local to each vector-library call. */
static __inline__ DrawFrame_09470_4bb0 *draw_frame(DrawFrame_09470_4bb0 *frame)
{
    register DrawFrame_09470_4bb0 *base __asm__("$29") = frame; /* DEBT(REG): pin to match ee-gcc register allocation */
    __asm__("" : "+r"(base)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
    return base;
}
/* Keep the in-place vector calls in their original argument registers. */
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
        DrawFrame_09470_4bb0 *fm = (stack);                                           \
        __asm__("" : "+r"(row) : "r"(fm) : "$5");                                                  /* DEBT(ORDER): barrier to match ee-gcc scheduling */ \
        func_002DCE08(row, fm->mtx, row);                                                          \
    }

void func_01B04BB0(Visitor_09470_4bb0 *visitor)
{
    DrawFrame_09470_4bb0 frame;
    Node_09470_4bb0 *root = visitor->node;
    Node_09470_4bb0 *node;
    float scale;
    float f94;
    float f98;

    if (root->visit_stamp == visitor->stamp) {
        visitor->active = 0;
    } else {
        Node_09470_4bb0 *child = root->child;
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
    if (node->countdown-- > 0) {
        return;
    }

    if ((node->flags & 1) == 0) {
        return;
    }

    if (node->payload == 0) {
        return;
    }

    frame.v120.copy = D_01B701D0;
    frame.v130.copy = D_01B701D0;

    if (node->flags & 2) {
        Ch_TextureLoadImage(node->owner->chr, -1);
        func_0010D4D8(node->owner->chr, -1);
    }

    {
        int index = 0;
        register DrawFrame_09470_4bb0 *fm __asm__("$29") = &frame; /* DEBT(REG): pin to match ee-gcc register allocation */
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

    func_002DCE38(frame.mtx, D_01B00840, node->transform->matrix);

    scale = func_00110AF0(node->owner->chr);
    frame.v130.values[3] = scale;

    {
        register float (*colors)[4] __asm__("$7"); /* DEBT(REG): pin to match ee-gcc register allocation */
        register Vec *v120 __asm__("$9"); /* DEBT(REG): pin to match ee-gcc register allocation */
        register Vec *v130 __asm__("$6"); /* DEBT(REG): pin to match ee-gcc register allocation */
        register unsigned long q58 __asm__("$8"); /* DEBT(REG): pin to match ee-gcc register allocation */
        v120 = &frame.v120;

        f94 = node->f94 * scale * 10.0f;
        frame.ctx.q08 = node->q80;

        colors = frame.light_col;
        v130 = &frame.v130;
        frame.ctx.payload = node->payload;
        q58 = D_006F2D10;
        frame.ctx.q58 = q58;
        frame.ctx.vector30 = v120;
        frame.ctx.f54 = f94;
        frame.ctx.vector4C = v130;
        frame.ctx.light_colors = colors;
        __asm__("" : "+m"(node->f98)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        f98 = node->f98;
        frame.ctx.light_directions = frame.light_dir;
        f98 *= scale;
        f98 *= 10.0f;

        frame.ctx.matrix = frame.mtx;
        frame.ctx.f50 = f94 + f98;
        func_01B03F40(&frame.ctx);
    }
    if (node->flags & 0x10) {
        frame.arg1 = node;
        func_01B04EC8(&frame.arg1);
        frame.arg2 = node;
        func_01B04B68(&frame.arg2);
    }
}
