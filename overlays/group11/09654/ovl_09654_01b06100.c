#include "common.h"

extern u8 *g_state_db20;
typedef struct {
    float x, y, z;
} Vec3_6158;

extern Vec3_6158 g_vec_08e0[];

extern void *g_fn_b188(int);
extern void func_002DCF48(void *, void *);
extern void func_002DCE08(void *, void *, void *);

void func_01B06100(void *a0)
{
    u8 mat[0x40];
    u8 *st = g_state_db20;

    func_002DCF48(mat, g_fn_b188(0));
    func_002DCE08(a0, mat, st + 0xCB0);
}

void func_01B06158(void)
{
    float v[4];
    Vec3_6158 *p;

    func_01B06100(v);
    p = g_vec_08e0;
    p->x = v[0] + 5.9999f;
    p->y = v[1] - 15.0f;
    p->z = v[2] - 6.4552f;
    p++;
    p->x = v[0] + 5.9999f;
    p->y = v[1] - 40.0f;
    p->z = v[2] - 6.4552f;
}
