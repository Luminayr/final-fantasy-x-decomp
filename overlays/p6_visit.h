#ifndef FFX_P6_VISIT_H
#define FFX_P6_VISIT_H

#include "p6_node.h"

typedef void (*P6VisitCallback)(P6Iter *);

static inline void P6VisitNode(P6Iter *visit)
{
    P6VisitCallback update = visit->cur->vt->fn[7];
    update(visit);
}

static inline void P6VisitChildren(P6Iter *visit)
{
    P6Node *node = visit->cur;

    if (node->mark == visit->mark) {
        visit->done = 0;
    } else {
        P6Node *child = node->last;
        while (child != node) {
            /* Save the link before the callback can detach this child. */
            visit->cur = child;
            child = child->prev;
            P6VisitNode(visit);
        }
        visit->cur = node;
        node->mark = visit->mark;
        visit->done = 1;
    }
}

#endif
