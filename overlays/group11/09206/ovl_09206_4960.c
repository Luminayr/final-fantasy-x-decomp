#include "three_pass_mesh_state.h"

extern MeshEffect09206 *D_01B0C888;
extern void func_01B07BA0(P8Task *);

void func_01B04960(void)
{
    MeshEffect09206 *w = D_01B0C888;
    if (w->meshTask != 0) {
        func_01B07BA0(w->meshTask);
        w->meshTask = 0;
    }
}
