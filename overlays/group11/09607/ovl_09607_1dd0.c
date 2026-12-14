#include "particle_draw_setup.h"

extern ParticleScene9607 *D_01B0BC98;
extern void func_01B08D28(int);
extern ParticleMeshTransform *func_01B09058(int);
extern void func_002DD128(void *);
extern void func_002DD318(void *, void *, float);

void func_01B01DD0(void)
{
    ParticleScene9607 *scene = D_01B0BC98;
    ParticleMeshTransform *obj;

    func_01B08D28(0);
    obj = func_01B09058(0);
    obj->active = 1;
    func_002DD128(obj->matrix);
    func_002DD318(obj->matrix, obj->matrix, scene->heading);
    MMI_COPY_LQ_A3(obj->matrix[3], scene->start);
    MMI_COPY_SQ_A3(obj->matrix[3]);
}

void func_01B01E40(void)
{
    InitParticleDraw(&D_01B0BC98->draw);
}
extern void func_01B060A0(void *, void *);

void func_01B01EE0(MeshModel *mesh, float *matrix)
{
    float result[4][4];
    float left[4][4];
    float right[4][4];
    OpMdDrawReq *draw;

    func_01B060A0(left, right);
    func_002DCE38(result, right, matrix);
    func_002DCE38(result, left, result);
    draw = mdcRequest(&D_01B0BC98->draw);
    draw->matrix = result;
    func_002B7B20(mesh, draw);
}
