#include "model_particle_scene.h"

extern ParticleScene9607 *D_01B0BC98;

void *func_01B09058(int a0);
void func_002DCF48(void *a0, void *a1);
void func_002DCE08(void *a0, void *a1, void *a2);

void func_01B044F8(float *out)
{
    float m[4][4];
    ParticleScene9607 *scene = D_01B0BC98;

    func_002DCF48(m, func_01B09058(0));
    func_002DCE08(out, m, scene->ground);
}
