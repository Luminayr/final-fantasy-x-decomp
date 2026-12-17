/* Shared 09145-family color fade spawner (76 B). */

#include "../../types/OvlFade.h"
#include "../../types/Ovl09145Task.h"

extern Ovl09145Task *fn_ovl_33f0(void *);
extern void fn_ovl_35b8(Ovl09145Task *);
extern void fn_ovl_4508(void);

void ovl_09145_44b8(OvlFade *f)
{
    Ovl09145Task *t;

    f->flags = 0;
    f->r1 = 1.0f;
    f->g1 = 1.0f;
    f->b1 = 1.0f;
    t = fn_ovl_33f0((void *)fn_ovl_4508);
    t->arg = f;
    fn_ovl_35b8(t);
}
