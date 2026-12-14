#include "p6_short_visit.h"
#include "p6_ring.h"

extern void g_fn_b390(P6Reservation *);
void func_002DD0B0(void *, void *);

void func_01B0B550(P6ShortVisit *m)
{
    P6VisitShortChildren(m);
    if (m->done & 1) {
        P6SourceRing *o = (P6SourceRing *)m->cur;
        P6Reservation arg;
        P6ShortVisit sub;
        P6Node *src;

        src = o->source;
        sub.mark = m->mark;
        sub.cur = src;
        P6VisitShortNode(src, &sub);
        arg.ring = &o->ring;
        arg.count = 1;
        g_fn_b390(&arg);
        func_002DD0B0(arg.segments[0], (u8 *)o->source + 0x20);
    }
}
