#include "common.h"

typedef struct Node1CE0_09693_d430 Node1CE0_09693_d430;
struct Node1CE0_09693_d430 {
    void *vtbl;
    Node1CE0_09693_d430 *prev;
    Node1CE0_09693_d430 *next;
    Node1CE0_09693_d430 *tail;
    Node1CE0_09693_d430 *head;
    Node1CE0_09693_d430 *parent;
    u16 count;
    u8 b1A;
    u8 b1B;
    u8 pad1C[0x24];
    void *p40;
    void *p44;
};

typedef struct {
    Node1CE0_09693_d430 *node;
    Node1CE0_09693_d430 *parent;
    void *p08;
    void *p0C;
} Arg1CE0_09693_d430;

extern u8 g_vtable_1ce0[];

void func_01B11CE0(Arg1CE0_09693_d430 *a)
{
    Node1CE0_09693_d430 *n = a->node;
    Node1CE0_09693_d430 *p = a->parent;

    n->vtbl = g_vtable_1ce0;
    n->b1A = 0xFF;
    n->head = n;
    n->tail = n;
    n->parent = p;
    n->b1B = 0;
    if (p != 0) {
        n->prev = p;
        n->next = p->head;
        if (p->head == p) {
            p->tail = n;
        } else {
            p->head->prev = n;
        }
        p->head = n;
        p->count++;
    }
    {
        void *p0C = a->p0C;
        void *p08 = a->p08;
        n->p44 = p0C;
        __asm__("" : : "m"(n->p44)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        n->p40 = p08;
    }
}
