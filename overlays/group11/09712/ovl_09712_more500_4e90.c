#include "scene_objects.h"

void func_01B04E90(SceneActor *p, float x, float y, float z)
{
    p->position.pos[0] = x;
    p->position.pos[1] = y;
    p->position.pos[2] = z;
    p->position.pos[3] = 1.0f;
}
