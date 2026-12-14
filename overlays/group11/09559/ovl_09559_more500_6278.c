#include "scene_objects.h"

extern SceneSlot80 D_01B18BA0[256];

void func_01B06278(void)
{
    int i;
    SceneSlot80 *p = D_01B18BA0;
    for (i = 256; i != 0; i--, p++) {
        p->animation = 0;
    }
}
