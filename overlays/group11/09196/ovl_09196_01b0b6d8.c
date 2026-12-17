#include "common.h"

typedef struct Node_09196 {
    void *vtbl;
    struct Node_09196 *prev;
    struct Node_09196 *next;
    struct Node_09196 *head;
    struct Node_09196 *tail;
    struct Node_09196 *parent;
    u16 count;
    u8 b1A;
    u8 b1B;
    void *p1C;
} Node_09196;

typedef struct {
    Node_09196 *n;
    Node_09196 *p;
    void *p1C;
} ArgB6D8;

extern u8 D_01B05D90[];

void func_01B0B6D8(ArgB6D8 *a)
{
    Node_09196 *n = a->n;
    Node_09196 *p = a->p;
    n->vtbl = D_01B05D90;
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
    a->n->p1C = a->p1C;
}
