#include "paired_scene.h"

extern Scene9478 *D_01B102F0;
extern int func_01B0A338(int);

int func_01B05B10(void)
{
    return func_01B0A338(D_01B102F0->resourceId) == 1;
}
