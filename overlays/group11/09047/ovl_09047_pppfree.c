#include "p6_overlay.h"
#include "particle_runtime.h"

/* F2 TU rank 136: P6PartObj destructor. Compiled with -O0. */

void func_01B0AAB8(P6PartRef *a);

void func_01B0AA50(P6PartRef *a)
{
    D_006A3924 = a->obj->heap;
    _pppAllFreePObject(&a->obj->particle);
    func_01B0AAB8(a);
}
