#include "p8_types.h"
/* Shared 09116-family fade task starter (68 B, 91 containers). */

typedef struct {
    u8 pad00[0x2C];
    int w2C;
    int w30;
} OvlFade;

extern P8Task *fn_ovl_alloc(P8TaskFn);
extern void fn_ovl_add(P8Task *);
extern void fn_ovl_cb(P8Task *);

void ovl_09116_6050(OvlFade *f, int frames)
{
    P8Task *t;
    f->w30 = frames;
    f->w2C = frames;
    t = fn_ovl_alloc(fn_ovl_cb);
    t->arg.work = f;
    t->group = 1;
    fn_ovl_add(t);
}
