#include "p9_camera.h"
#include "scene.h"

static __inline__ void copy_vec4_a3(void *dst, void *src)
{
    __asm__ volatile("lq $7, 0(%0)" : : "r"(src) : "$7", "memory");
    __asm__ volatile("sq $7, 0(%0)" : : "r"(dst) : "memory");
}

extern Scene9642 *D_01B09148;

extern void func_002DD128(void *);
extern void func_002DD318(void *, void *, float);
extern void func_01B06430(int);
extern P9Camera *func_01B06760(int);

void func_01B01358(void)
{
    Scene9642 *w = D_01B09148;
    P9Camera *o;

    func_01B06430(0);
    o = func_01B06760(0);
    o->useTransform = 1;
    func_002DD128(o);
    func_002DD318(o, o, w->heading);
    copy_vec4_a3(o->transform.m[3], w->poses[0].position.f);
}
