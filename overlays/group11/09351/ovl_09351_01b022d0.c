#include "particle_draw_setup.h"

extern ParticleScene9351 *D_01B0E828;
extern void func_01B0A550(int);
extern ParticleMeshTransform *func_01B0A880(int);
extern void func_002DD128(void *);
extern void func_002DD318(void *, void *, float);

void func_01B022D0(void)
{
    ParticleScene9351 *scene = D_01B0E828;
    ParticleMeshTransform *obj;

    func_01B0A550(0);
    obj = func_01B0A880(0);
    obj->active = 1;
    func_002DD128(obj->matrix);
    func_002DD318(obj->matrix, obj->matrix, scene->heading);
    __asm__ volatile("lq       $7, 0(%1)\n"
                     "sq       $7, 0(%0)"
                     :
                     : "r"(obj->matrix[3]), "r"(scene->front)
                     : "$7", "memory");
}

void func_01B02340(void)
{
    InitParticleDraw(&D_01B0E828->draw);
}

extern u8 *D_01B0E830;
extern void func_01B078C8(void *, void *);

void func_01B023E0(MeshModel *mesh, float *matrix)
{
    float result[4][4];
    float left[4][4];
    float right[4][4];
    OpMdDrawReq *draw;

    func_01B078C8(left, right);
    func_002DCE38(result, right, matrix);
    func_002DCE38(result, left, result);
    draw = mdcRequest(&D_01B0E828->draw);
    draw->packet = D_01B0E830;
    draw->matrix = result;
    draw->secondMatrix = 0;
    D_01B0E830 = func_002B7B20(mesh, draw);
}
