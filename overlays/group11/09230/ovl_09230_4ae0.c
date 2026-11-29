#include "common.h"

typedef struct Node4AE0 {
    void *vt;
    struct Node4AE0 *prev;
    struct Node4AE0 *next;
    struct Node4AE0 *tail;
    struct Node4AE0 *head;
    struct Node4AE0 *parent;
    u16 count;
    u8 flag1A;
    u8 flag1B;
    u8 pad1C[0x10];
    float f2C;
    u8 pad30[0x10];
    float f40;
    float f44;
    float f48;
    float f4C;
    float f50;
    float f54;
    int f58;
    int f5C;
    u8 f60;
    u8 f61;
} Node4AE0;

typedef struct Arg4AE0 {
    Node4AE0 *node;
    Node4AE0 *parent;
    int f8;
    float fC;
    float f10;
} Arg4AE0;

extern u8 D_01B02128[];

static inline void init_node(Node4AE0 *n, Node4AE0 *p, void *vt)
{
    n->vt = vt;
    n->flag1A = 0xFF;
    n->head = n;
    n->tail = n;
    n->parent = p;
    n->flag1B = 0;
    if (p != 0) {
        n->prev = p;
        n->next = p->head;
        if (p->head == p) {
            p->tail = n;
        } else {
            p->head->prev = n;
        }
        p->head = n;
        p->count += 1;
    }
}

void func_01B04AE0(Arg4AE0 *a0)
{
    register Arg4AE0 *arg __asm__("$6") = a0;
    Node4AE0 *n = arg->node;
    Node4AE0 *p = arg->parent;

    n->vt = D_01B02128;
    n->flag1A = 0xFF;
    n->head = n;
    n->tail = n;
    n->parent = p;
    n->flag1B = 0;
    if (p != 0) {
        n->prev = p;
        n->next = p->head;
        if (p->head == p) {
            p->tail = n;
        } else {
            p->head->prev = n;
        }
        p->head = n;
        p->count += 1;
    }
    {
        register int f8 __asm__("$3") = arg->f8;
        register int six __asm__("$4") = 6;
        n->f2C = 1.0f;
        n->f60 = 3;
        n->f40 = 0.0f;
        n->f44 = 0.0f;
        n->f48 = 0.0f;
        n->f4C = 0.0f;
        n->f58 = f8;
        {
            float fC = arg->fC;
            n->f5C = six;
            n->f50 = fC;
            {
                float f10 = arg->f10;
                n->f61 = 0;
                n->f54 = f10;
            }
        }
    }
}
