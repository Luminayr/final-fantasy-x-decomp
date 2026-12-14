#include "seeded_trail.h"

extern void func_01B059F8(ShapePlayer *, ShapeAnimation *);

void func_01B01298(SeededTrail *trail, ShapeAnimation *data)
{
    func_01B059F8(&trail->animation, data);
    ResetSeededTrail(trail);
}
