#include "three_pass_mesh_state.h"

extern MeshEffect09630 *D_01B0C0B0;
extern void func_01B05E98(int, int);
extern P8Task *func_01B07368(P8TaskFn);
extern void func_01B07530(P8Task *);
extern void func_01B03D10(P8Task *);

void func_01B04088(void)
{
    MeshEffect09630 *s0 = D_01B0C0B0;
    P8Task *h;

    s0->blend.finalWeight = 0;
    s0->blend.overlayWeight = 0;
    s0->blend.stage = 0;
    s0->blend.remaining = 0xA0;
    func_01B05E98(-1, 1);
    func_01B05E98(1, 1);
    s0->mesh.rotation.vectors.overlay[1] = 0;
    s0->mesh.rotation.vectors.overlay[0] = -0.9424779f;
    s0->mesh.rotation.vectors.overlay[2] = 1.5707964f;
    h = func_01B07368(func_01B03D10);
    func_01B07530(h);
    s0->drawTask = h;
}
