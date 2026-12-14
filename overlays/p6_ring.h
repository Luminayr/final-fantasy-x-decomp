#ifndef FFX_P6_RING_H
#define FFX_P6_RING_H

#include "p6_attach.h"

/* A reservation can split at the end of storage. */
typedef struct {
    P6RingNode *ring;
    u16 count;
    u16 lengths[2];
    u16 pad0A;
    u8 *segments[2];
} P6Reservation;

typedef struct {
    P6RingNode ring;
    P6Node *source;
} P6SourceRing;

typedef struct {
    P6Node *cur;
    u8 done;
    u8 mark;
} P6RingVisit;

typedef void (*P6RingCallback)(P6RingVisit *);

static inline void VisitRingNode(P6Node *node, P6RingVisit *visit)
{
    P6RingCallback callback = node->vt->fn[7];
    callback(visit);
}

/* Slot 7 traverses the children from last to first. Save the previous
 * sibling before invoking a callback that may detach the current node. */
static inline void VisitRingChildren(P6RingVisit *m)
{
    P6Node *root = m->cur;

    if (root->mark == m->mark) {
        m->done = 0;
    } else {
        P6Node *cur = root->last;
        while (cur != root) {
            m->cur = cur;
            cur = cur->prev;
            VisitRingNode(m->cur, m);
        }
        m->cur = root;
        root->mark = m->mark;
        m->done = 1;
    }
}

#endif
