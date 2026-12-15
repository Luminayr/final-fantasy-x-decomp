#include "particle_draw_setup.h"

extern ParticleScene9649 *D_01B0B1F8;
extern void func_01B083F0(int);
extern ParticleMeshTransform *func_01B08720(int);
extern void func_002DD128(void *);
extern void func_002DD318(void *, void *, float);

void func_01B019D0(void)
{
    ParticleScene9649 *scene = D_01B0B1F8;
    ParticleMeshTransform *obj;

    func_01B083F0(0);
    obj = func_01B08720(0);
    obj->active = 1;
    func_002DD128(obj->matrix);
    func_002DD318(obj->matrix, obj->matrix, scene->heading);
    __asm__ volatile("lq       $7, 0(%1)\n"
                     "sq       $7, 0(%0)"
                     :
                     : "r"(obj->matrix[3]), "r"(scene->front)
                     : "$7", "memory");
}
