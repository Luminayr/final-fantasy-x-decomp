#include "p8_effects.h"
/* Shared 09116-family fade color initializer & task starter (116 B, 91 containers). */

extern P8Task *fn_ovl_alloc(P8TaskFn);
extern void fn_ovl_add(P8Task *);
extern void fn_ovl_cb(P8Task *);

void ovl_09116_6098(P8Fade *f, float a, float b, int frames, int delay)
{
    P8Task *t;
    f->changeBackground = 0;
    f->start[2] = a;
    f->start[1] = a;
    f->start[0] = a;
    f->start[3] = 1.0f;
    f->end[2] = b;
    f->end[1] = b;
    f->end[0] = b;
    f->end[3] = 1.0f;
    f->delay = delay;
    f->duration = frames;
    f->remaining = frames;
    t = fn_ovl_alloc(fn_ovl_cb);
    t->arg.work = f;
    t->group = 1;
    fn_ovl_add(t);
}
