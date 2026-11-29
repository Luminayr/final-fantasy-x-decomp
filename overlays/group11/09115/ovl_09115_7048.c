#include "common.h"

typedef struct Node7048 {
    void *vt;
    struct Node7048 *prev;
    struct Node7048 *next;
    struct Node7048 *tail;
    struct Node7048 *head;
    struct Node7048 *parent;
    u16 count;
    u8 flag1A;
    u8 flag1B;
    u16 h1C;
    u16 h1E;
    void *p20;
    u8 pad24[0x0C];
    u16 h30;
    u16 h32;
    u16 h34;
    u8 pad36[0x0A];
    u8 sub40[0x18];
    int f58;
    int f5C;
    int f60;
    u8 pad64[0x0C];
    u8 sub70[1];
} Node7048;

typedef struct Arg7048 {
    Node7048 *node;
    Node7048 *parent;
    void *f8;
    u16 fC;
    u16 fE;
    void *f10;
} Arg7048;

extern u8 D_01B04FA8[];
extern void func_002DD0B0(void *, void *);

void func_01B07048(Arg7048 *a0)
{
    register void *vt __asm__("$3") = D_01B04FA8;
    Node7048 *n = a0->node;
    Node7048 *p = a0->parent;

    a0->fC = 0x80;
    a0->f8 = n->sub70;
    a0->fE = 0x40;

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

    {
        Node7048 *m = a0->node;
        void *f10 = a0->f10;
        m->h1C = a0->fC;
        m->p20 = a0->f8;
        m->h1E = a0->fE;
        m->h34 = 0;
        m->h32 = 0;
        m->h30 = 0;
        func_002DD0B0(n->sub40, f10);
    }

    n->f58 = 0;
    n->f60 = 0;
}
