#include "three_pass_mesh_state.h"

extern MeshEffect09630 *D_01B0C0B0;

void func_01B041E8(void)
{
    MeshEffect09630 *p = D_01B0C0B0;
    float f = p->restorePosition.v.y;
    p->poses[0].position.v.y = f;
    p->poses[1].position.v.y = f;
}
