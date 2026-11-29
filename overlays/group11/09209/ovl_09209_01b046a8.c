#include "common.h"

typedef struct {
    float x, y, z;
} Vec3_46A8;

extern Vec3_46A8 g_sym_09a0[2];

extern void func_01B04610(Vec3_46A8 *out);

void ovl_09209_01b046a8(void)
{
    Vec3_46A8 v;
    Vec3_46A8 *p;
    float x, y;

    func_01B04610(&v);
    p = g_sym_09a0;
    x = v.x - 0.3558f;
    y = v.y - 20.0f;
    p->x = x;
    p->y = y;
    p->z = v.z + 47.7333984375f;
    p++;
    p->x = x;
    p->y = y;
    p->z = v.z + 3.7334f;
}
