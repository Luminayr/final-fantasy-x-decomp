#ifndef FFX_P6_SHORT_VISIT_H
#define FFX_P6_SHORT_VISIT_H

#include "p6_node.h"

/* Compact slot 7 packet. Unlike P6Iter, this occupies only eight bytes on EE. */
typedef struct {
    P6Node *cur;
    u8 done;
    u8 mark;
} P6ShortVisit;

typedef void (*P6ShortCallback)(P6ShortVisit *);

static inline void P6VisitShortNode(P6Node *node, P6ShortVisit *visit)
{
    P6ShortCallback callback = node->vt->fn[7];
    callback(visit);
}

/* Slot 7 traverses the children from last to first. Save the previous
 * sibling before invoking a callback that may detach the current node. */
static inline void P6VisitShortChildren(P6ShortVisit *m)
{
    P6Node *root = m->cur;

    if (root->mark == m->mark) {
        m->done = 0;
    } else {
        P6Node *cur = root->last;
        while (cur != root) {
            m->cur = cur;
            cur = cur->prev;
            P6VisitShortNode(m->cur, m);
        }
        m->cur = root;
        root->mark = m->mark;
        m->done = 1;
    }
}

#endif
