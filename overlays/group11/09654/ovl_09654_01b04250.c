#include "paired_scene.h"
#include "p9_camera.h"
#include "vu0.h"

extern Scene9654 *g_state_db20;
extern void g_fn_ae58(int);
extern P9Camera *g_fn_b188(int);
extern void func_002DD128(void *);
extern void func_002DD318(void *, void *, float);

void func_01B04250(void)
{
    Scene9654 *st = g_state_db20;
    P9Camera *obj;
    u8 *dst;
    float *src;

    g_fn_ae58(0);
    obj = g_fn_b188(0);
    obj->useTransform = 1;
    func_002DD128(obj);
    func_002DD318(obj, obj, st->scene.heading);
    dst = (u8 *)obj->transform.m[3];
    src = st->scene.poses[0].position.f;
    __asm__ volatile("lq       $7, 0(%1)\n"
                     "sq       $7, 0(%0)"
                     :
                     : "r"(dst), "r"(src)
                     : "$7", "memory");
}
