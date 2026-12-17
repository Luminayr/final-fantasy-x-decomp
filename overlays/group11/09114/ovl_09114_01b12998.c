#include "common.h"
#include "vu0.h"

typedef struct Node12998 Node12998;
struct Node12998 {
    void (**vtbl)(void *);    /* 0x00 */
    Node12998 *prev;          /* 0x04 */
    Node12998 *next;          /* 0x08 */
    Node12998 *tail;          /* 0x0C */
    Node12998 *head;          /* 0x10 */
    Node12998 *parent;        /* 0x14 */
    u16 child_count;          /* 0x18 */
    u8 visit_id;              /* 0x1A */
    u8 pad1B[5];              /* 0x1B */
    float col[4];             /* 0x20 */
    float col2[4];            /* 0x30 */
    float step[4];            /* 0x40 */
    float t[2];               /* 0x50 */
    s32 count;                /* 0x58 */
    u16 flags;                /* 0x5C */
    u8 b5E;                   /* 0x5E */
};

typedef struct Visit12998 {
    Node12998 *node;          /* 0x00 */
    u8 visited;               /* 0x04 */
    u8 visit_id;              /* 0x05 */
} Visit12998;

extern void *g_pkt_0048;
extern void *func_002B2F30(void *, u32, unsigned char, unsigned char);
extern void func_002DD038(float *, float *, float *);
extern void g_fn_12be0(void *);

static inline void iter_children(Visit12998 *it)
{
    Node12998 *root = it->node;
    Node12998 *n;

    if (root->visit_id == it->visit_id) {
        it->visited = 0;
        return;
    }
    n = root->head;
    while (n != root) {
        it->node = n;
        n = n->next;
        it->node->vtbl[7](it);
    }
    it->node = root;
    root->visit_id = it->visit_id;
    it->visited = 1;
}

void ovl_09114_01b12998(Visit12998 *ctx)
{
    u32 rgba[4];              /* sp+0x00 */
    void *msg[4];             /* sp+0x10 */

    iter_children(ctx);

    if (ctx->visited & 1) {
        Node12998 *n = ctx->node;
        if (n->count != 0) {
            float *c = n->col;
            float *s = n->step;
            float *t = n->t;
            u32 p0, p1;

            __asm__ volatile("lqc2     $vf30, 0(%0)\n"
                             "lqc2     $vf31, 0(%1)\n"
                             "lqc2     $vf29, 0(%2)\n"
                             "vmuly.xyzw $vf30xyzw, $vf30xyzw, $vf29y\n"
                             "vadd.xyzw $vf31xyzw, $vf31xyzw, $vf30xyzw\n"
                             "sqc2     $vf31, 0(%1)\n"
                             "vftoi0.xyzw $vf31xyzw, $vf31xyzw\n"
                             "sqc2     $vf31, 0(%3)\n"
                             "vaddy.x  $vf29x, $vf29x, $vf29y\n"
                             "sqc2     $vf29, 0(%2)"
                             :
                             : "r"(s), "r"(c), "r"(t), "r"(rgba)
                             : "memory");

            p0 = rgba[0] | (rgba[3] << 24);
            p1 = (rgba[2] << 16) | (rgba[1] << 8);
            g_pkt_0048 = func_002B2F30(g_pkt_0048, p0 | p1, n->b5E, 128);
            if (n->t[0] >= 0.999f) {
                func_002DD038(c, n->col2, s);
                n->t[0] = 0.0f;
                n->count--;
            }
        } else if (n->flags & 1) {
            msg[0] = n;
            g_fn_12be0(msg);
        }
    }
}
