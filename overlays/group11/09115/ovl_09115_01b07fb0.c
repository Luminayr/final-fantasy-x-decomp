#include "script.h"

extern P6NodeVt D_01B05008;

void func_01B07FB0(AttachFollower *a0)
{
    OrbitFollower *follower = a0->node;
    P6Node *n = &follower->node;
    P6Node *p = a0->parent;

    n->vt = &D_01B05008;
    n->mark = 0xFF;
    n->last = n;
    n->first = n;
    n->parent = p;
    n->b1B = 0;
    if (p != 0) {
        n->next = p;
        n->prev = p->last;
        if (p->last == p) {
            p->first = n;
        } else {
            p->last->next = n;
        }
        p->last = n;
        p->count += 1;
    }
    follower->basis = a0->basis;
    follower->progress = 0;
    follower->step = 0;
    follower->multiplier = 0;
}
