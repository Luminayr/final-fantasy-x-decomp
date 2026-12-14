#include "scene_objects.h"

SceneActor *func_01B04FD8(SceneActor *p, int n, int id)
{
    while (n--) {
        if (p->id == id) {
            return p;
        }
        p++;
    }
    return 0;
}
