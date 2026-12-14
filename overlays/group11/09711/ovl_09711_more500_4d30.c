#include "scene_objects.h"

int func_001CE050(int, int);

void func_01B04D30(SceneActor *p, int a)
{
    if (p->id != 255) {
        p->motion = a;
        p->counter = 0;
        p->motionResult = func_001CE050(p->id, a);
    }
}
