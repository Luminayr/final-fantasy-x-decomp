#include "scene_objects.h"

void func_001B5810(int);

void func_01B04C98(SceneActor *p)
{
    if (p->id != 255) {
        func_001B5810(p->id);
    }
}
