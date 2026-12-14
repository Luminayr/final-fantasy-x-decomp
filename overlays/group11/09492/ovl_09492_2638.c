#include "scene.h"

struct Chr;
extern void func_00297CE8(struct Chr *key);

void func_01B02638(void)
{
    TargetScene *w = D_01B09098;

    func_00297CE8((struct Chr *)w->character);
    w->character = -1;
}
