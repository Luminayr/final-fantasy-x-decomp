#include "three_pass_mesh_state.h"

extern MeshEffect09206 *D_01B0C888;

void func_01B04528(void)
{
    MeshEffect09206 *w = D_01B0C888;
    w->poses[2].position.v.y = w->poses[1].position.v.y += 0.5f;
}

void func_01B04550(void)
{
    MeshEffect09206 *w = D_01B0C888;
    float v = w->restorePosition.v.y;
    w->poses[2].position.v.y = v;
    /* DEBT(ORDER): Keep the height stores in order. */
    __asm__ volatile("");
    w->poses[1].position.v.y = v;
}
