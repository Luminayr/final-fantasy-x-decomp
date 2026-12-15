#include "particle_draw_setup.h"

extern ParticleScene9649 *D_01B0B1F8;

extern u8 *D_01B0B200;
extern void func_01B05768(void *, void *);

void func_01B01AE0(MeshModel *mesh, float *matrix)
{
    float result[4][4];
    float left[4][4];
    float right[4][4];
    OpMdDrawReq *draw;

    func_01B05768(left, right);
    func_002DCE38(result, right, matrix);
    func_002DCE38(result, left, result);
    draw = mdcRequest(&D_01B0B1F8->draw);
    draw->packet = D_01B0B200;
    draw->matrix = result;
    draw->secondMatrix = 0;
    D_01B0B200 = func_002B7B20(mesh, draw);
}
