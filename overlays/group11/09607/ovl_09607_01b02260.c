#include "model_particle_scene.h"

extern void func_01B06698(int, int, int, void *);

void func_01B02788(ParticleModel *model)
{
    func_01B06698(-1, model->arg.value, 0, model->position);
}
