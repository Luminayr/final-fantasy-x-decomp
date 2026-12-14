#include "trail_flight.h"

extern TrailScene *D_01B0B398;

extern void func_01B01BB0(P8Task *);
extern void func_01B01CE8(SeededTrail *);
extern P8Task *func_01B07000(P8TaskFn);
extern void func_01B071C8(P8Task *);

void func_01B01D50(void) {
    TrailScene *s = D_01B0B398;
    TrailGroup *sub = &s->group;

    if (sub->mode == 0) {
        func_01B01CE8(&sub->trail);
    }
    if (sub->mode != 1) {
        sub->remaining = 0x71;
        func_01B071C8(func_01B07000(func_01B01BB0));
    }
}
