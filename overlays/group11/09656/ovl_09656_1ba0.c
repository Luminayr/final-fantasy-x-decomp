#include "particle_draw_setup.h"

extern ParticleScene9607 *D_01B0A988;
extern void func_01B04E98(void *, void *);

void func_01B01BA0(MeshModel *mesh, float *matrix)
{
    float result[4][4];
    float left[4][4];
    float right[4][4];
    OpMdDrawReq *draw;

    func_01B04E98(left, right);
    func_002DCE38(result, right, matrix);
    func_002DCE38(result, left, result);
    draw = mdcRequest(&D_01B0A988->draw);
    draw->matrix = result;
    func_002B7B20(mesh, draw);
}
