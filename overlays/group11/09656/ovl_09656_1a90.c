#include "particle_draw_setup.h"

extern ParticleScene9607 *D_01B0A988;
extern void func_01B07B20(int);
extern ParticleMeshTransform *func_01B07E50(int);
extern void func_002DD128(void *);
extern void func_002DD318(void *, void *, float);

void func_01B01A90(void)
{
    ParticleScene9607 *scene = D_01B0A988;
    ParticleMeshTransform *obj;

    func_01B07B20(0);
    obj = func_01B07E50(0);
    obj->active = 1;
    func_002DD128(obj->matrix);
    func_002DD318(obj->matrix, obj->matrix, scene->heading);
    __asm__ volatile("lq       $7, 0(%1)\n"
                     "sq       $7, 0(%0)"
                     :
                     : "r"(obj->matrix[3]), "r"(scene->start)
                     : "$7", "memory");
}
