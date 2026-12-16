/* PAL 0x01B042E8: motion node update. The empty "=r" asm after each use of `combined` ends
 * CSE's knowledge of the sp+64 address, so every use recomputes it as in the original. */
#include "common.h"

typedef float Vector[4];
typedef Vector Matrix[4];
typedef struct Node Node;
typedef struct Update Update;
typedef struct {
    void *unused[7];
    void (*update)(Update *);
} Methods;

struct Node {
    Methods *methods;
    Node *prev, *next, *tail, *head, *parent;
    u16 count;
    u8 stamp, flags;
    u32 pad1C;
    Vector pos;
};
struct Update {
    Node *node;
    u8 dirty, stamp;
    u8 pad06[10];
};
typedef struct {
    Node base;
    u8 pad30[0x30];
    Matrix orientation, transform;
    Vector unit[3];
    int pad110[8];
    Vector scale;
    Node *position, *scaling, *rotation;
    u8 rotation_type;
    u8 pad14D[3];
    Matrix local, world;
    Vector origin;
    float from, delta, value;
    int actor, element, relative, channel, animating, elapsed, duration;
} Motion;

extern void (*D_01B022C8[])(Matrix, Vector);
struct Chr;
extern void func_00110C30(struct Chr *chr, s32 i, float v);
extern void func_002DD0B0(void *, void *);
extern void func_002DD068(void *, void *, float);
extern void func_002DCE08(void *, void *, void *);
extern void func_002DCE38(void *, void *, void *);
extern void func_002DCEC8(void *, void *);
struct Chr;
extern void *Ch_GetRootGlobalMatrix(struct Chr *chr, void *src);
extern void func_002DCF48(void *, void *);
extern void func_00108DA0(struct Chr *chr, s32 i, s32 v);

static __inline__ float tenth(void)
{
    float scale = 0.1f;
    __asm__("" : "+f"(scale)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
    return scale;
}
void func_01B042E8(Update *ctx)
{
    Matrix temp, combined;
    Vector scale;
    Update pos, rotation, scaling;
    Node *self = ctx->node;
    if (self->stamp == ctx->stamp) {
        ctx->dirty = 0;
    } else {
        Node *child = self->head;
        while (child != self) {
            ctx->node = child;
            child = child->next;
            ctx->node->methods->update(ctx);
        }
        ctx->node = self;
        self->stamp = ctx->stamp;
        ctx->dirty = 1;
    }

    if (ctx->dirty & 1) {
        Motion *m = (Motion *)ctx->node;
        pos.node = m->position;
        pos.stamp = ctx->stamp;
        pos.node->methods->update(&pos);
        rotation.node = m->rotation;
        rotation.stamp = ctx->stamp;
        rotation.node->methods->update(&rotation);
        scaling.node = m->scaling;
        scaling.stamp = ctx->stamp;
        scaling.node->methods->update(&scaling);
        if (m->animating) {
            int elapsed = m->elapsed;
            m->elapsed = elapsed + 1;
            m->value = m->from + m->delta * elapsed / m->duration;
            if (elapsed >= m->duration) {
                m->animating = 0;
                m->value = m->from + m->delta;
            }
            func_00110C30((struct Chr *)m->actor, m->channel, m->value);
        }
        D_01B022C8[m->rotation_type](m->orientation, m->rotation->pos);
        func_002DD0B0(m->scale, m->scaling->pos);
        if (m->relative) {
            func_002DD0B0(m->local[3], m->origin);
            func_002DD068(temp[0], m->local[0], tenth());
            func_002DD068(temp[1], m->local[1], tenth());
            func_002DD068(temp[2], m->local[2], tenth());
            func_002DD0B0(temp[3], m->local[3]);
            func_002DCE08(m->local[3], temp, m->position->pos);
        } else {
            m->local[3][0] = m->position->pos[0];
            m->local[3][1] = m->position->pos[1];
            m->local[3][2] = m->position->pos[2];
        }
        {
            void *q = combined;
            func_002DCE38(q, m->local, m->orientation);
            __asm__("" : "=r"(q)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        }
        func_002DD068(scale, m->scaling->pos, m->scaling->pos[3]);
        {
            void *q = combined[0];
            func_002DCEC8(m->unit[0], q);
            __asm__("" : "=r"(q)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        }
        func_002DD068(m->transform[0], m->unit[0], scale[0]);
        {
            void *q = combined;
            func_002DCEC8(m->unit[1], ((Vector *)q)[1]);
            __asm__("" : "=r"(q)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        }
        func_002DD068(m->transform[1], m->unit[1], scale[1]);
        {
            void *q = combined;
            func_002DCEC8(m->unit[2], ((Vector *)q)[2]);
            __asm__("" : "=r"(q)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        }
        func_002DD068(m->transform[2], m->unit[2], scale[2]);
        {
            void *q = combined;
            func_002DD0B0(m->transform[3], ((Vector *)q)[3]);
            __asm__("" : "=r"(q)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        }
        func_002DCF48(temp, Ch_GetRootGlobalMatrix((struct Chr *)m->actor, 0));
        func_002DCE38(m->world, temp, combined);
        m->world[3][0] *= 1000000.0f;
        m->world[3][1] *= 1000000.0f;
        m->world[3][2] *= 1000000.0f;
        func_00108DA0((struct Chr *)m->actor, m->element, (s32)m->world);
    }
}
