#define SAMPLE_PARTICLE_POSITION fn_01b0ed30
#include "tracker_update.h"
#include "p6_attach.h"
#include "group_position.h"

extern P6NodeVt g_vtbl_d238;

void ovl_09653_01b0d238(P6Iter *visit)
{
    UpdateParticleTracker(visit);
}

typedef struct {
    P6Node *parent;
    P6Node *child;
} AppendChild;

void ovl_09653_01b0d320(AppendChild *message)
{
    P6Node *parent = message->parent;
    P6Node *child = message->child;
    child->next = parent;
    parent->count++;
    child->prev = parent->last;
    parent->last->next = child;
    parent->last = child;
    child->parent = parent;
}

void ovl_09653_01b0d358(ParticleTracker **tracker)
{
    P6Node *n = &(*tracker)->node;
    P6Node *p = n->parent;
    if (p != 0) {
        p->count--;
        if (n->next == p) {
            p->last = n->prev;
        } else {
            n->next->prev = n->prev;
        }
        if (n->prev == p) {
            p->first = n->next;
        } else {
            n->prev->next = n->next;
        }
        n->prev = n;
        n->next = n;
        n->parent = 0;
    }
}

void ovl_09653_01b0d3c0(GroupPositionInit *init)
{
    P6LinkChild(&init->object->node, init->parent);
    init->object->group = init->group;
    init->object->node.vt = &g_vtbl_d238;
}

void ovl_09653_01b0d430(void)
{
}
