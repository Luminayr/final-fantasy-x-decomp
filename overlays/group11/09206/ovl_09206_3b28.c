#include "p9_camera.h"
#include "three_pass_mesh_state.h"

static inline void copy_vec(void *dst, void *src) {
    __asm__ volatile("lq $7, 0(%0)" : : "r"(src), "r"(dst) : "$7", "memory");
    __asm__ volatile("sq $7, 0(%0)" : : "r"(dst) : "memory");
}

extern MeshEffect09206 *D_01B0C888;
extern void func_01B098B8(int);
extern P9Camera *func_01B09BE8(int);
extern void func_002DD128(void *);
extern void func_002DD318(void *, void *, float);

void func_01B03B28(void)
{
    MeshEffect09206 *w = D_01B0C888;
    P9Camera *o;
    func_01B098B8(0);
    o = func_01B09BE8(0);
    o->useTransform = 1;
    func_002DD128(o);
    func_002DD318(o, o, w->heading);
    copy_vec(&o->transform.m[3], &w->poses[0].position);
}
