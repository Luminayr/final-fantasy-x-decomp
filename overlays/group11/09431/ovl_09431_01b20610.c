#include "common.h"

typedef struct Node20610 {
    void **vtbl;              /* 0x000 */
    struct Node20610 *prev;   /* 0x004 */
    struct Node20610 *next;   /* 0x008 */
    struct Node20610 *tail;   /* 0x00C */
    struct Node20610 *head;   /* 0x010 */
    struct Node20610 *parent; /* 0x014 */
    u16 child_count;          /* 0x018 */
    u8 visit_id;              /* 0x01A */
    u8 b1B;                   /* 0x01B */
    u8 pad1C[0x04];           /* 0x01C */
    float m20[4][4];          /* 0x020 */
    float m60[4][4];          /* 0x060 */
    float mA0[4][4];          /* 0x0A0 */
    float mE0[4][4];          /* 0x0E0 */
    float v120[3];            /* 0x120 */
    void *p12C;               /* 0x12C */
    float v130[4];            /* 0x130 */
    struct Node20610 *p140;   /* 0x140 */
    void *p144;               /* 0x144 */
    void *p148;               /* 0x148 */
    u8 b14C;                  /* 0x14C */
    u8 pad14D[3];             /* 0x14D */
    float f150;               /* 0x150 */
    struct Node20610 *p154;   /* 0x154 */
} Node20610;

typedef struct InitMsg20610 {
    Node20610 *node;
    Node20610 *parent;
    Node20610 *p08;
    Node20610 *p0C;
} InitMsg20610;

extern u8 g_sym_0880[];
extern u8 g_sym_08b0[];
extern u8 g_sym_08e0[];
extern void *g_vtbl_9a20[];

extern void func_002DD128(void *);
extern void func_002DD0C0(void *, void *);
extern void func_002DD0B0(void *, void *);

static inline void link_node(Node20610 *n, Node20610 *parent)
{
    n->visit_id = 0xFF;
    n->head = n;
    n->tail = n;
    n->parent = parent;
    n->b1B = 0;
    if (parent != 0) {
        n->prev = parent;
        n->next = parent->head;
        if (parent->head == parent) {
            parent->tail = n;
        } else {
            parent->head->prev = n;
        }
        parent->head = n;
        parent->child_count++;
    }
}

void ovl_09431_01b20610(InitMsg20610 *msg)
{
    Node20610 *n = msg->node;

    link_node(n, msg->parent);
    n->p144 = g_sym_0880;
    n->p140 = msg->p08;
    n->p154 = msg->p0C;
    n->p148 = g_sym_08b0;
    n->p12C = g_sym_08e0;
    n->b14C = 0;
    n->f150 = 0.0f;
    n->mA0[1][0] = 0.0f;
    n->mA0[1][2] = 0.0f;
    n->mA0[1][3] = 0.0f;
    n->v120[2] = 0.0f;
    n->v120[1] = 0.0f;
    n->v120[0] = 0.0f;
    n->mA0[1][1] = 1.0f;
    func_002DD128(n->m60);
    func_002DD0C0(n->mE0, n->m60);
    func_002DD0C0(n->m20, n->m60);
    func_002DD0B0(n->v130, g_sym_0880 + 0x20);
    msg->node->vtbl = g_vtbl_9a20;
}

void ovl_09431_01b20738(void)
{
}
