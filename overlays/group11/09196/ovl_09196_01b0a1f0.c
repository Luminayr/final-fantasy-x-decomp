#include "common.h"

#include "../../types/Node.h"

typedef struct {
    Node *n;
    Node *p;
} ArgA1F0;

extern u8 D_01B05CF0[];

void func_01B0A1F0(ArgA1F0 *a)
{
    Node *n = a->n;
    Node *p = a->p;
    n->vtbl = D_01B05CF0;
    n->b1A = 0xFF;
    n->tail = n;
    n->head = n;
    n->parent = p;
    n->b1B = 0;
    if (p != 0) {
        n->prev = p;
        n->next = p->tail;
        if (p->tail == p) {
            p->head = n;
        } else {
            p->tail->prev = n;
        }
        p->tail = n;
        p->count++;
    }
    a->n->w24 = 0;
}
