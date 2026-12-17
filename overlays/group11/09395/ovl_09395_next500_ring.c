/* Overlay 09395: ring helpers; ee-gcc 2.96 with period assembler. */
#include "timed_effect.h"

void *func_002EF0D0(void *, int, int);
#include "../../types/TtVec.h"

void func_01B04608(TtRing *r, TtEnt *tbl, int n)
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

int func_01B04688(TtRing *r)
{
#include "timed_effect_update.inc"
}

#define SHARED_FN func_01B047E8
#include "shared/func_01B034E0_09142.inc.c"
#undef SHARED_FN
