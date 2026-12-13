#include "blur_node.h"

extern P6NodeVt g_vt_a6c0;

static inline void attach_node(P6Node *n, P6Node *p, P6NodeVt *vt)
{
    n->vt = vt;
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
        p->count++;
    }
}

void func_01B0A6C0(BlurNodeInit *a)
{
    BlurNodeInit *ap = a;
    BlurNode *o;
    int two;
    /* DEBT(REG): Load the transform child in a0 before the position child. */
    register ComponentTransformNode *transform __asm__("$4");
    BlurPositionNode *position;

    attach_node(&ap->object->node, ap->parent, &g_vt_a6c0);
    o = ap->object;
    two = 2;
    transform = ap->transform;
    position = ap->position;
    o->bufferOffset = 0;
    o->transform = transform;
    {
        /* DEBT(REG): Reload the blur object in v1 for the final flags store. */
        register BlurNode *o2 __asm__("$3") = ap->object;
        /* DEBT(ORDER): Keep the second object pointer live through the position store. */
        __asm__ volatile("" : "+r"(o2));
        o->position = position;
        o2->fade.flags = two;
    }
}
