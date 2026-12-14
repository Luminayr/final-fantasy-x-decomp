#include "scene.h"

extern u8 *D_01B00628;
u8 *MsGetTargetSortList(int, int *, int);

void func_01B00BA8(int a, int b)
{
    SceneTargets *p = &D_01B00620;
    p->order = MsGetTargetSortList(a, &p->count, b);
}

int func_01B00BE0(int i)
{
    int result;
    if (i == -1) {
        result = D_01B00620.caster;
    } else {
        result = D_01B00628[i];
    }
    return result;
}

struct Chr *func_01B00C08(int i)
{
    SceneTargets *p = &D_01B00620;
    if (i == -1) {
        return p->casterObj;
    }
    return p->byId.objects[p->order[i]];
}
