#include "model_particle_scene.h"

extern u8 D_01B0B130[];
extern ParticleScene9649 *D_01B0B1F8;
extern s32 func_01B069B8(void *, ParticleModel *, int, int, int, ParticleModelUpdate, float);

void func_01B023F0(void)
{
    ParticleScene9649 *scene = D_01B0B1F8;
    ParticleModel *model = &scene->originModel;

    func_01B069B8(D_01B0B130, model, 6, 0, 0, 0, 0.180000007f);
    __asm__ volatile("lq       $7, 0(%1)\n"
                     "sq       $7, 0(%0)"
                     :
                     : "r"(model->position), "r"(scene->origin)
                     : "$7", "memory");
    model->heading = scene->heading;
}
