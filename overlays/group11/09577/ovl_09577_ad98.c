#include "p6_short_visit.h"
#include "p6_consume.h"

void func_01B0AC60(P6Reservation *);
void func_002DD0B0(void *, void *);

void func_01B0AD98(P6Consume *arg)
{
    ConsumeRingSegments(arg);
}

void func_01B0AE18(void)
{
}

void func_01B0AE20(P6ShortVisit *m)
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
        func_01B0AC60(&arg);
        func_002DD0B0(arg.segments[0], (u8 *)o->source + 0x20);
    }
}
