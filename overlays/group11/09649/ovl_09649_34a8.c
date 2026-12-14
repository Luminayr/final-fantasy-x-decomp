#include "model_particle_scene.h"

extern u8 D_01B0B130[];
extern ParticleScene9649 *D_01B0B1F8;
extern void func_01B066D8(P8Task *);
extern void func_01B06E28(void *, void *);

void func_01B034A8(void)
{
    ParticleScene9649 *w = D_01B0B1F8;
    if (w->updateTask != 0) {
        func_01B066D8(w->updateTask);
        w->updateTask = 0;
    }
    func_01B06E28(D_01B0B130, &w->model);
}
