#define MESH_MODEL_TABLE D_01B0D6B8
#define MESH_SCENE ParticleScene9351
#define MESH_WORK D_01B0E828
#define MESH_PREPARE func_01B02340
#define MESH_MODEL_ENTRY func_01B09098
#define MESH_ROTATE func_01B09A70
#define MESH_SCALE func_01B09AC8
#define MESH_DRAW func_01B023E0
#define MESH_FIRST_MODEL 26
#include "draw_model_particles.h"

void ovl_09351_01b02488(void)
{
    float mtx[4][4];
    float rotatedCenter[4];
    MESH_SCENE *scene;
    Particle *particle;
    s32 i;
    MeshModelEntry *entry;
    float *displacement;

    MESH_PREPARE();
    scene = MESH_WORK;
#include "draw_model_particles.inc"
}
