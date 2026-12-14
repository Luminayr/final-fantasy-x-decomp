#include "burst_controller.h"
extern BurstController g_7100;

extern void func_01B019B0(int, void *);
extern void func_01B06580(BurstController *, s32, float *, int, float, float, float);

void ovl_09294_13a8(void)
{
    float v[4];
    BurstController *obj;

    obj = &g_7100;
    func_01B019B0(-1, v);
    func_01B06580(obj, -1, v, 12, 0.25f, 0.5f, 0.75f);
    obj->wA8 = 19;
    obj->w14 = 1;
}
