#include "scene_camera.h"

extern int D_01B0B420;
extern SceneCamera D_01B0B430[];

SceneCamera *func_01B025B8(int i)
{
    if (i == -1) {
        i = D_01B0B420;
    }
    return &D_01B0B430[i];
}
