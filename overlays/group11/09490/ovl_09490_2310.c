#include "trail_flight.h"

extern TrailScene *D_01B0B398;

void func_01B02310(u8 *arg0) {
    TrailGroup *p = &D_01B0B398->group;

    if (p->count == p->completed) {
        p->finished = 1;
        arg0[0x56] = 1;
    }
}
