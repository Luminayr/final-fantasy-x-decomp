#include "common.h"
#include "vu0.h"

typedef struct Node Node;
typedef struct Msg Msg;

typedef struct {
    u8 pad00[0x1C];
    void (*update)(Msg *);
} Vtable;

struct Msg {
    Node *node;
    u8 dirty;
    u8 tick;
    u8 pad06[10];
};

typedef struct {
    Vtable *vtable;
    u8 pad04[0x1C];
    float v20[4];
} VecNode;

struct Node {
    Vtable *vtable;     /* 0x000 */
    u8 pad04[0x04];
    Node *next;         /* 0x008 */
    u8 pad0C[0x04];
    Node *child;        /* 0x010 */
    u8 pad14[0x06];
    u8 tick;            /* 0x01A */
    u8 pad1B[0x05];
    float m20[4][4];    /* 0x020 */
    float m60[4][4];    /* 0x060 */
    float mA0[4][4];    /* 0x0A0 */
    float mE0[4][4];    /* 0x0E0 */
    u8 pad120[0x0C];
    Node *parent;       /* 0x12C */
    float v130[4];      /* 0x130 */
    u8 pad140[0x04];
    VecNode *scaleNode; /* 0x144 */
    VecNode *rotNode;   /* 0x148 */
    u8 mode;            /* 0x14C */
    u8 reattach;        /* 0x14D */
    u8 pad14E[0x02];
    Node *newParent;    /* 0x150 */
    u8 pad154[0x0C];
    float m160[4][4];   /* 0x160 */
    float v1A0[4];      /* 0x1A0 */
    u8 pad1B0[0x04];
    float f1B4;         /* 0x1B4 */
    float f1B8;         /* 0x1B8 */
    void *p1BC;         /* 0x1BC */
};

extern void (*OVL_9617_ROT_TBL[])(float *, float *);

extern void func_002DCE08(float *, float *, float *);
extern void func_002DCE38(float *, float *, float *);
extern void func_002DCEC8(float *, float *);
extern void func_002DCF48(float *, float *);
extern void func_002DD050(float *, float *, float *);
extern void func_002DD068(float *, float *, float);
extern void func_002DD0B0(float *, float *);
#ifdef OVL_9617_TAIL_FN
extern void OVL_9617_TAIL_FN(void **);
#endif

void OVL_9617_FUNC(Msg *msg)
{
    float mat0[4][4];
    float mat1[4][4];
    float scale[4];
    Msg m1;
    Msg m2;
    Msg m3;
    void *tailArg;
    Node *node = msg->node;
    Node *parent = node->parent;

    if (node->tick == msg->tick) {
        msg->dirty = 0;
    } else {
        Node *c = node->child;
        while (c != node) {
            msg->node = c;
            c = c->next;
            msg->node->vtable->update(msg);
        }
        msg->node = node;
        node->tick = msg->tick;
        msg->dirty = 1;
    }

    if (!(msg->dirty & 1)) {
        return;
    }

    {
        Node *n = (Node *)node->scaleNode;
        m1.tick = msg->tick;
        m1.node = n;
        n->vtable->update(&m1);
    }

    {
        Node *n = (Node *)node->rotNode;
        m2.tick = msg->tick;
        m2.node = n;
        n->vtable->update(&m2);
    }

    if (parent != 0) {
        m3.node = parent;
        m3.tick = msg->tick;
        parent->vtable->update(&m3);
    }

    OVL_9617_ROT_TBL[node->mode](&mat0[0][0], node->rotNode->v20);
    func_002DCE38(&node->m60[0][0], &node->m160[0][0], &mat0[0][0]);
    func_002DD068(scale, node->scaleNode->v20, node->scaleNode->v20[3] * node->f1B4);
    func_002DD068(node->m20[0], node->m60[0], scale[0]);
    func_002DD068(node->m20[1], node->m60[1], scale[1]);
    func_002DD068(node->m20[2], node->m60[2], scale[2]);
    func_002DD0B0(node->m20[3], node->v1A0);
    func_002DD050(node->v130, parent->v130, node->scaleNode->v20);
    func_002DCE38(&node->mE0[0][0], &parent->mE0[0][0], &node->m60[0][0]);
    func_002DCE38(&node->mA0[0][0], &parent->mA0[0][0], &node->m20[0][0]);
    func_002DCE08(node->mA0[3], &parent->mE0[0][0], node->m20[3]);

    {
        float *p1 = parent->mA0[3];
        VU0_LQC2(1, 0, node->mA0[3]);
        VU0_LQC2(2, 0, p1);
        VU0_LQC2(3, 0, node->mA0[3]);
        VU0_OP("vadd.xyz $vf3, $vf1, $vf2");
        VU0_SQC2(3, 0, node->mA0[3]);
    }

    {
        register u32 re __asm__("$3") = node->reattach; /* DEBT(REG): pin to match ee-gcc allocation */
        if (re != 0) {
            node->f1B4 = node->f1B8;
            m3.node = node->newParent;
            m3.tick = msg->tick;
            m3.node->vtable->update(&m3);

            func_002DCF48(&mat0[0][0], &node->newParent->mA0[0][0]);
            {
                register float *a1 __asm__("$5") = &parent->mE0[0][0]; /* DEBT(REG): pin to match ee-gcc allocation */
                float *p;
                p = &mat1[0][0];
                __asm__ volatile("" : "+r"(p)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                func_002DCE38(p, a1, &node->m160[0][0]);
            }
            {
                float *p = &mat1[0][0];
                __asm__("" : "+r"(p)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                func_002DCE38(p, p, &mat0[0][0]);
            }
            func_002DCEC8(node->m160[0], mat1[0]);
            func_002DCEC8(node->m160[1], mat1[1]);
            func_002DCEC8(node->m160[2], mat1[2]);
            func_002DCE08(node->v1A0, &mat0[0][0], node->mA0[3]);
            func_002DD068(node->v1A0, node->v1A0, node->f1B4);
            node->v1A0[3] = 1.0f;
            node->parent = node->newParent;
            node->reattach = 0;
        }
    }

#ifdef OVL_9617_TAIL_FN
    tailArg = node->p1BC;
    OVL_9617_TAIL_FN(&tailArg);
#endif
}
