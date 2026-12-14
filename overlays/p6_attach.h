#ifndef FFX_P6_ATTACH_H
#define FFX_P6_ATTACH_H

#include "p6_node.h"

typedef struct {
    P6Node node;
    u16 capacity;
    u16 stride;
    u8 *storage;
} P6BufferNode;

typedef struct {
    P6BufferNode *obj;
    P6Node *parent;
    u8 *storage;
    u16 capacity;
    u16 stride;
} P6BufferInit;

typedef struct {
    P6Node node;
    u16 capacity;
    u16 stride;
    u8 *storage;
    u8 *segments[2];
    u16 lengths[2];
    u16 writeIndex;
    u16 usedCount;
    u16 readIndex;
} P6RingNode;

typedef struct {
    P6RingNode *obj;
    P6Node *parent;
    u8 *storage;
    u16 capacity;
    u16 stride;
} P6RingInit;

static inline void P6LinkChild(P6Node *n, P6Node *p)
{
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

static inline void P6AttachNode(P6Node *n, P6Node *p, P6NodeVt *vt)
{
    n->vt = vt;
    P6LinkChild(n, p);
}

static inline void P6AttachBuffer(P6BufferInit *a, P6NodeVt *vt)
{
    P6AttachNode(&a->obj->node, a->parent, vt);
    a->obj->capacity = a->capacity;
    a->obj->storage = a->storage;
    a->obj->stride = a->stride;
}

static inline void P6AttachRing(P6RingInit *a, P6NodeVt *vt)
{
    P6AttachNode(&a->obj->node, a->parent, vt);
    a->obj->capacity = a->capacity;
    a->obj->storage = a->storage;
    a->obj->stride = a->stride;
    a->obj->readIndex = 0;
    a->obj->usedCount = 0;
    a->obj->writeIndex = 0;
}

#endif
