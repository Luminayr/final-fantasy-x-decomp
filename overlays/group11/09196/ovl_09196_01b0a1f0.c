#include "common.h"

typedef struct Node_09196_01b0a1f0 {
    void *vtbl;
    struct Node_09196_01b0a1f0 *prev;
    struct Node_09196_01b0a1f0 *next;
    struct Node_09196_01b0a1f0 *head;
    struct Node_09196_01b0a1f0 *tail;
    struct Node_09196_01b0a1f0 *parent;
    u16 count;
    u8 b1A;
    u8 b1B;
    u8 pad1C[0x08];
    int w24;
} Node_09196_01b0a1f0;

typedef struct {
    Node_09196_01b0a1f0 *n;
    Node_09196_01b0a1f0 *p;
} ArgA1F0;

extern u8 D_01B05CF0[];

void func_01B0A1F0(ArgA1F0 *a)
{
    Node_09196_01b0a1f0 *n = a->n;
    Node_09196_01b0a1f0 *p = a->p;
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
