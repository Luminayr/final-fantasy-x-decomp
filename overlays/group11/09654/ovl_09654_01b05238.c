#include "p8_particle_setup.h"
#include "animated_particle_slot.h"

typedef struct {
    float x, y, z, w;
} __attribute__((aligned(16))) Vec7A08;

extern u8 g_sym_67a0[];
extern void g_fn_8d70(int, void *, int);
extern AnimatedParticleSlot *g_fn_f728(void);
extern void g_fn_cfb8(ShapePlayer *, ShapeAnimation *);

extern float func_002B3DB0(float);

void func_01B05238(int a0, int a1, float f12)
{
    Vec7A08 pos;
    int i;

    g_fn_8d70(a0, &pos, 0);
    pos.y = f12;
    i = 0;
    do {
        AnimatedParticleSlot *p = g_fn_f728();
        if (p == 0) {
            break;
        }
        g_fn_cfb8(&p->animation, func_002B49A0(g_sym_67a0, 9, 1));
        {
            /* DEBT(REG): Keep q in $7 for the position lq/sq pair. */
            register u_long128 q __asm__("$7") = *(u_long128 *)&pos;
            *(u_long128 *)&p->pos = q;
        }
        /* DEBT(ORDER): Keep the vector copy ahead of the following updates. */
        __asm__ volatile("");
        {
            float f20 = -0.01f;
            float f23 = 0.01f;
            float f24 = 1.0f;
            p->pos[0] += func_002B3DB0(2.0f);
            p->pos[1] += func_002B3DB0(2.0f);
            p->pos[2] += func_002B3DB0(2.0f);
            p->velocity[0] = func_002B3DB0(0.1f);
            p->velocity[1] = func_002B3DB0(0.1f);
            p->velocity[2] = func_002B3DB0(0.1f);
            p->angle = func_002B3DB0(3.1415927f);
            p->acceleration[0] = p->velocity[0] * f20;
            p->acceleration[1] = f23;
            p->acceleration[2] = p->velocity[2] * f20;
            p->accelerationScale = f24;
            p->baseScale = func_002B3DB0(0.025f) + 0.15f;
            p->endColor.rgba[3] = a1;
            p->colorDuration = 0;
            p->life = 0x20;

            p = g_fn_f728();
            if (p == 0) {
                break;
            }
            g_fn_cfb8(&p->animation, func_002B49A0(g_sym_67a0, 9, 2));
            {
                /* DEBT(REG): Keep q in $7 for the position lq/sq pair. */
                register u_long128 q __asm__("$7") = *(u_long128 *)&pos;
                *(u_long128 *)&p->pos = q;
            }
            /* DEBT(ORDER): Keep the vector copy ahead of the following updates. */
            __asm__ volatile("");
            i++;
            p->pos[0] += func_002B3DB0(2.0f);
            p->pos[1] += func_002B3DB0(2.0f);
            p->pos[2] += func_002B3DB0(2.0f);
            p->velocity[0] = func_002B3DB0(0.5f);
            p->velocity[1] = func_002B3DB0(0.1f);
            p->velocity[2] = func_002B3DB0(0.5f);
            p->angle = func_002B3DB0(3.1415927f);
            p->acceleration[0] = p->velocity[0] * f20;
            p->acceleration[1] = f23;
            p->acceleration[2] = p->velocity[2] * f20;
            p->accelerationScale = f24;
            {
                float s = func_002B3DB0(0.025f) + 0.15f;
                p->life = 0x1B;
                p->endColor.rgba[3] = a1;
                p->baseScale = s;
                /* DEBT(ORDER): Keep the scale store before the color duration reset. */
                __asm__ volatile("");
                p->colorDuration = 0;
            }
        }
    } while (i <= 0);
}
