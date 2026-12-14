#include "model_particle_scene.h"

extern ParticleScene9351 *D_01B0E828;
extern void func_01B0CA38(ParticleTransition *, int, int, float, float);

void func_01B05D80(void)
{
    func_01B0CA38(&D_01B0E828->transitions[1], 0x1E, 0, 0.5f, 1.0f);
}
