/* 09411 particle burst spawn (596 B). */

#include "vu0.h"
#include "shape_particle.h"

typedef unsigned int u128 __attribute__((mode(TI)));

typedef struct {
    ShapeParticle base;
    u8 pad4C[4];
    s16 h50;
} OvlPart7650;

extern u8 g_ovl_res[];
extern int func_002EFD78(void);
extern void *func_002B49A0(void *, int, int);
extern float func_002B3DB0(float);
extern float func_002B3DF8(float);
extern OvlPart7650 *fn_ovl_7650(void);
extern void fn_ovl_52d0(OvlPart7650 *, void *);

void ovl_09411_0f10(u128 *src)
{
    int i;
    int n = func_002EFD78() % 3 + 1;
    OvlPart7650 *p;

    for (i = 0; i < n; i++) {
        p = fn_ovl_7650();
        if (p == 0) {
            return;
        }
        fn_ovl_52d0(p, func_002B49A0(g_ovl_res, 9, 0));
        __asm__ volatile("lq       $7, 0(%1)\n"
                         "sq       $7, 0(%0)"
                         :
                         : "r"(&p->base.position), "r"(src)
                         : "$7", "memory");
        p->base.velocity[0] = func_002B3DB0(0.4f);
        p->base.velocity[1] = func_002B3DB0(0.4f);
        p->base.velocity[2] = func_002B3DB0(0.4f);
        p->base.angle = func_002B3DB0(6.2831855f);
        {
            float t = (func_002B3DF8(0.5f) + 1.0f) * 0.1f;
            p->base.f34 = -10.0f;
            p->base.life = -1;
            p->base.colorDuration = 0;
            p->base.endColor.rgba[3] = 0x20;
            p->h50 = 1;
            p->base.scale = t;
        }
    }

    for (i = 0; i < 3; i++) {
        p = fn_ovl_7650();
        if (p == 0) {
            return;
        }
        fn_ovl_52d0(p, func_002B49A0(g_ovl_res, 9, 1));
        __asm__ volatile("lq       $7, 0(%1)\n"
                         "sq       $7, 0(%0)"
                         :
                         : "r"(&p->base.position), "r"(src)
                         : "$7", "memory");
        p->base.velocity[0] = func_002B3DB0(2.0f);
        p->base.velocity[1] = 2.0f;
        p->base.velocity[2] = func_002B3DB0(2.0f);
        p->base.angle = func_002B3DB0(6.2831855f);
        {
            float t = (func_002B3DF8(0.5f) + 1.0f) * 0.005f;
            p->base.f34 = -10.0f;
            p->base.life = 0x10;
            p->base.colorDuration = 0x10;
            p->base.endColor.rgba[3] = 0;
            p->h50 = 1;
            p->base.scale = t;
        }
    }
}
