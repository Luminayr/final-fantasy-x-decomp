#include "scene.h"
#include "ovl_resident.h"

struct Chr;

void func_01B02638(void)
{
    TargetScene *w = D_01B09098;

    func_00297CE8((struct Chr *)w->character);
    w->character = -1;
}
