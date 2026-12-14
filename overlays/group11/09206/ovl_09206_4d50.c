#include "three_pass_mesh_state.h"

extern P8PppMgr D_01B0C700;
extern MeshEffect09206 *D_01B0C888;

extern void func_00118098(s32, s32);
extern void func_01B082F0(void *, void *);

void func_01B04D50(void)
{
    MeshEffect09206 *s2 = D_01B0C888;
    P8PObj *s0 = &s2->objects[4];
    s32 i;

    s2->poses[3].position.v.y -= 30.0f;
    for (i = 0; i < 3; i++) {
        func_01B082F0(&D_01B0C700, s0);
        s0++;
    }
    s2->emissionFrames = 0x14;
    func_00118098(0, 0x10000);
    func_00118098(1, 0x8000);
}
