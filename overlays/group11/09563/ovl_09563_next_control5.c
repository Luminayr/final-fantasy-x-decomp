#include "scene_camera.h"

SceneCamera *func_01B01DA0(int);

void func_01B03BB0(void)
{
    func_01B01DA0(0)->frame = 0;
}

int func_01B03BD0(void)
{
    return func_01B01DA0(0)->frame++;
}

int func_01B03C00(void)
{
    return func_01B01DA0(0)->frame;
}
