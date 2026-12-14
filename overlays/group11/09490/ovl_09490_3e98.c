#include "seeded_trail.h"

extern void func_01B08760(ShapePlayer *, ShapeAnimation *);

void func_01B03E98(SeededTrail *trail, ShapeAnimation *data)
{
    func_01B08760(&trail->animation, data);
    ResetSeededTrail(trail);
}
