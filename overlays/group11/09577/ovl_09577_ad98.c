#include "p6_ring.h"

void func_01B0AC60(P6Reservation *);
void func_002DD0B0(void *, void *);

typedef struct {
    P6RingNode *obj;
    u16 cnt;
} ArgAD98;

void func_01B0AD98(ArgAD98 *arg)
{
    P6RingNode *p = arg->obj;
    s32 cnt = arg->cnt;

    if (cnt < p->lengths[0]) {
        p->lengths[0] -= cnt;
        p->segments[0] += cnt * p->stride;
    } else {
        cnt -= p->lengths[0];
        if (cnt >= p->lengths[1]) {
            p->lengths[1] = 0;
            p->lengths[0] = 0;
        } else {
            p->lengths[0] = p->lengths[1] - cnt;
            /* The original stores a byte offset here, without adding storage. */
            p->segments[0] = (u8 *)(cnt * p->stride);
            p->lengths[1] = 0;
            p->segments[1] = p->segments[0] + p->lengths[0] * p->stride;
        }
    }
}

void func_01B0AE18(void)
{
}

void func_01B0AE20(P6RingVisit *m)
{
    VisitRingChildren(m);
    if (m->done & 1) {
        P6SourceRing *o = (P6SourceRing *)m->cur;
        P6Reservation arg;
        P6RingVisit sub;
        P6Node *src;

        src = o->source;
        sub.mark = m->mark;
        sub.cur = src;
        VisitRingNode(src, &sub);
        arg.ring = &o->ring;
        arg.count = 1;
        func_01B0AC60(&arg);
        func_002DD0B0(arg.segments[0], (u8 *)o->source + 0x20);
    }
}
