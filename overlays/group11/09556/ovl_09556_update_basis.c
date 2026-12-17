#include "common.h"
#include "vu0.h"

#include "ovl_resident.h"
typedef struct Node_09556_update_basis Node_09556_update_basis;
typedef struct Update_09556_update_basis Update_09556_update_basis;
typedef struct {
    u8 pad0[0x1C];
    void (*update)(Update_09556_update_basis *);
} Vtable_09556_update_basis;

struct Node_09556_update_basis {
    Vtable_09556_update_basis *vt;
    u8 pad4[4];
    Node_09556_update_basis *next;
    u8 padC[4];
    Node_09556_update_basis *child;
    u8 pad14[6];
    u8 tick;
    u8 pad1B[5];
    float right[4], up[4], forward[4];
    u8 pad50[0x50];
    float matrix[16];
    u8 padE0[0x50];
    float scale[4];
    Node_09556_update_basis *start, *width;
    u8 pad148[8];
    float blend;
    int horizontal;
    Node_09556_update_basis *end;
};
struct Update_09556_update_basis {
    Node_09556_update_basis *node;
    u8 dirty, tick;
    u8 pad[10];
};

extern void func_002DCFF8(float *, float *, float *, float);

static inline void update_child(Node_09556_update_basis *child, Update_09556_update_basis *ctx)
{
    Update_09556_update_basis msg;
    msg.node = child;
    msg.tick = ctx->tick;
    child->vt->update(&msg);
}

static inline float horizontal_length(float *v)
{
    float len;
    __asm__ volatile("lqc2     $vf31, 0(%1)\n"
                     "vmul.xz  $vf31, $vf31, $vf31\n"
                     "vaddz.x  $vf31, $vf31, $vf31\n"
                     "vsqrt    Q, $vf31x\n"
                     "vwaitq\n"
                     "vaddq.x  $vf31, $vf0, Q\n"
                     "qmfc2    $2, $vf31\n"
                     "mtc1     $2, %0"
                     : "=f"(len)
                     : "r"(v)
                     : "$2", "memory");
    return len;
}

void func_01B06468(Update_09556_update_basis *ctx)
{
    Node_09556_update_basis *n = ctx->node;
    if (n->tick == ctx->tick) {
        ctx->dirty = 0;
    } else {
        Node_09556_update_basis *c = n->child;
        while (c != n) {
            ctx->node = c;
            c = c->next;
            ctx->node->vt->update(ctx);
        }
        ctx->node = n;
        n->tick = ctx->tick;
        ctx->dirty = 1;
    }
    if (ctx->dirty & 1) {
        float v[4];
        float length;
        update_child(n->start, ctx);
        update_child(n->end, ctx);
        update_child(n->width, ctx);
        func_002DD038(v, n->end->right, n->start->right);
        length = VU0_KE_LENGTH_XYZ(v);
        func_002DCEC8(v, v);
        if (n->horizontal) {
            length *= horizontal_length(v);
            v[1] = 0;
            func_002DCEC8(v, v);
        }
        func_002DD068(v, v,-1.0f);
        func_002DCFF8(v, v, n->forward, n->blend);
        func_002DCEC8(n->forward, v);
        v[0] = 0;
        v[1] = 1;
        v[2] = 0;
        v[3] = 1;
        func_002DCE80(n->right, v, n->forward);
        func_002DCE80(n->up, n->forward, n->right);
        func_002DD0B0(n->scale, n->width->right);
        func_002DD068(v, n->scale, n->scale[3]);
        func_002DD068(n->right, n->right, v[0]);
        func_002DD068(n->up, n->up, v[1]);
        func_002DD068(n->forward, n->forward, v[2] * length * 0.05f);
        func_002DD0C0(n->matrix, n->right);
        func_002DD0B0(n->matrix + 12, n->start->right);
    }
}
