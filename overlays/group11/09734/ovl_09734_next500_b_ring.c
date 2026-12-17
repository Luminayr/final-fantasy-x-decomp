/* Battle-effect overlay 09734: byte-exact C helpers and callbacks. */
#include "timed_effect.h"

void *func_002EF0D0(void *, int, int);
#include "../../types/TtVec.h"

void func_01B02938(TtRing *r, TtEnt *tbl, int n)
{
    int i;

    func_002EF0D0(r, 0, sizeof(*r));
    r->entries = tbl;
    r->count = n;
    r->active = n;
    for (i = 0; i < n; i++) {
        r->slot[i].enabled = 1;
    }
}

int func_01B029B8(TtRing *r)
{
#include "timed_effect_update.inc"
}

#define SHARED_FN func_01B02B10
#include "shared/func_01B034E0_09142.inc.c"
#undef SHARED_FN
