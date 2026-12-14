#include "scene_camera.h"

SceneCamera *func_GET(int);
void func_SET(SceneCamera *, float, float, int);

void func_01B03F48(float a0, float a1, int a2) {
    func_SET(func_GET(0), a0, a1, a2 - func_GET(0)->frame);
}
