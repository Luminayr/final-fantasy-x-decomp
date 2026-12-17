#include "p6_overlay.h"

extern P6NodeVt D_01B08BD0;

#include "../../types/ObjA000.h"

#include "../../types/ArgA000.h"

void func_01B0A000(ArgA000 *a)
{
    ObjA000 *o = a->obj;
    P6Node *p = a->parent;

    o->node.mark = 0xFF;
    o->node.last = &o->node;
    o->node.first = &o->node;
    o->node.parent = p;
    o->node.b1B = 0;
    if (p != 0) {
        o->node.next = p;
        o->node.prev = p->last;
        if (p->last == p) {
            p->first = &o->node;
        } else {
            p->last->next = &o->node;
        }
        p->last = &o->node;
        p->count++;
    }
    o->p30 = a->p08;
    o->w3C = 0;
    o->w40 = 0;
    o->p34 = a->p0C;
    o->b52 = 0;
    o->b50 = 0;
    o->b51 = 0;
    o->w38 = 0;
    a->obj->node.vt = &D_01B08BD0;
}
