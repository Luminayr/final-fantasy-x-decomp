#include "p9_camera.h"
#include "vu0.h"

P9Track *func_01B0A0D0(P9Camera *a0, s32 a1);

void func_01B09C10(P9Camera *a0, s32 a1, void *a2, void *a3, s32 t0)
{
    P9Track *p = func_01B0A0D0(a0, a1);

    __asm__ volatile("lq $7, 0(%1)" : : "r"(&p->from), "r"(a2) : "$7", "memory");
    __asm__ volatile("sq $7, 0(%0)" : : "r"(&p->from) : "memory");
    __asm__ volatile("lq $7, 0(%1)" : : "r"(&p->to), "r"(a3) : "$7", "memory");
    __asm__ volatile("sq $7, 0(%0)" : : "r"(&p->to) : "memory");
    p->pos = 0;
    p->type = 1;
    p->to.w = 1.0f;
    p->from.w = 1.0f;
    p->step = 1.0f / (float)t0;
}

void func_01B09C98(P9Camera *a0, s32 a1, void *a2, void *a3, s32 t0)
{
    P9Track *p = func_01B0A0D0(a0, a1);
    float z;

    __asm__ volatile("lq $7, 0(%1)" : : "r"(&p->from), "r"(a2) : "$7", "memory");
    __asm__ volatile("sq $7, 0(%0)" : : "r"(&p->from) : "memory");
    __asm__ volatile("lq $7, 0(%1)" : : "r"(&p->to), "r"(a3) : "$7", "memory");
    __asm__ volatile("sq $7, 0(%0)" : : "r"(&p->to) : "memory");
    z = 0.0f;
    p->total = t0;
    p->to.w = z;
    p->from.w = z;
    p->type = 2;
}
