#include "ovl_09468_node.h"

extern void func_002DD0B0(void *, void *);

void ovl_09468_2a18(Msg2A18 *m) {
    Ovl9468Node *o = m->obj;
    u16 h;
    o->col30[0] = (float)o->particle.scale[0] * (1.0f / 4096.0f);
    o->col30[1] = (float)o->particle.scale[1] * (1.0f / 4096.0f);
    o->col30[2] = (float)o->particle.scale[2] * (1.0f / 4096.0f);
    o->col30[3] = (float)o->particle.scale[3] * (1.0f / 4096.0f);
    func_002DD0B0(o->dst40, m->vec);
    /* DEBT(ORDER): volatile stores preserve sw/sh/sh ordering */
    *(volatile u32 *)&o->flags = o->flags | 1U;
    h = m->h08;
    ((volatile Ovl9468Node *)o)->framesLeft = h;
    ((volatile Ovl9468Node *)o)->duration = h;
}
