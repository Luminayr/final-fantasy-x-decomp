#define MESH_MODEL_TABLE D_01B0BB70
#define MESH_SCENE ParticleScene9607
#define MESH_WORK D_01B0BC98
#define MESH_PREPARE func_01B01E40
#define MESH_MODEL_ENTRY func_01B07870
#define MESH_ROTATE func_01B08248
#define MESH_SCALE func_01B082A0
#define MESH_DRAW func_01B01EE0
#define MESH_FIRST_MODEL 17
#include "draw_model_particles.h"

void ovl_09607_01b01f70(void)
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
