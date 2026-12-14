#include "p8_effects.h"
/* Shared 09116-family fade task starter (68 B, 91 containers). */

extern P8Task *fn_ovl_alloc(P8TaskFn);
extern void fn_ovl_add(P8Task *);
extern void fn_ovl_cb(P8Task *);

void ovl_09116_6050(P8Fade *f, int frames)
{
    P8Task *t;
    f->duration = frames;
    f->remaining = frames;
    t = fn_ovl_alloc(fn_ovl_cb);
    t->arg.work = f;
    t->group = 1;
    fn_ovl_add(t);
}
