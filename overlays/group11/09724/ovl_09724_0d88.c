#include "p8_types.h"
/* 09724 main update (236 B). */

extern int g_ovl_52fc;
extern void *g_ovl_ptr_5310;
extern float g_ovl_ang;
extern u8 g_ovl_mgr[];
extern void *g_ovl_ptr_7964;

extern void fn_ovl_09d0(P8Task *);
extern int fn_ovl_3d50(void *, void *);
extern void fn_ovl_4758(void *);

static inline void add_angle(float *p, float d)
{
    float ang = *p + d;
    if (ang > 3.1415927410125732f) {
        ang -= 6.2831854820251465f;
    } else if (ang < -3.1415927410125732f) {
        ang += 6.2831854820251465f;
    }
    *p = ang;
}

void ovl_09724_0d88(P8Task *task)
{
    add_angle(&g_ovl_ang, 0.15707963705062866f);
    fn_ovl_4758(g_ovl_ptr_5310);
    if (fn_ovl_3d50(g_ovl_mgr, g_ovl_ptr_7964) == 1 && g_ovl_52fc <= 0) {
        task->arg.value = 3;
        task->top->fn = fn_ovl_09d0;
    }
}
