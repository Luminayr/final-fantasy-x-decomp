#include "three_pass_mesh_state.h"

extern MeshEffect09206 *D_01B0C888;

void func_01B04528(void)
{
    MeshEffect09206 *w = D_01B0C888;
    w->v9A0.v.y = w->v980.v.y += 0.5f;
}

void func_01B04550(void)
{
    MeshEffect09206 *w = D_01B0C888;
    float v = w->v9F0.v.y;
    w->v9A0.v.y = v;
    /* DEBT(ORDER): Keep the height stores in order. */
    __asm__ volatile("");
    w->v980.v.y = v;
}
