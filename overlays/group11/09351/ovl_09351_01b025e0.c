#include "model_particle_scene.h"

extern u8 D_01B0D6B8[];
extern ParticleModel D_01B0DF50;
extern ParticleScene9351 *D_01B0E828;

extern void func_00118098(int, int);
extern void func_01B08B18(void *, void *, int, int, int, int, float);
extern void func_01B0A690(void);
extern void func_01B0CA38(ParticleTransition *, int, int, float, float);

void func_01B025E0(void)
{
    func_01B0A690();
}

void func_01B025E8(void)
{
    func_00118098(0, 0x10000);
    func_00118098(1, 0x20000);
    func_01B0CA38(&D_01B0E828->transitions[0], 30, 0, 1.0f, 0.5f);
}

void func_01B02638(void)
{
    ParticleScene9351 *s = D_01B0E828;

    s->velocity[0] = 0;
    s->velocity[1] = -6.0f;
    s->velocity[2] = 0;
    s->velocity[3] = 0;
    s->acceleration[0] = 0;
    s->acceleration[1] = 0.1f;
    s->acceleration[2] = 0;
    s->acceleration[3] = 0;
}

void func_01B02678(void)
{
    ParticleScene9351 *s = D_01B0E828;

    s->velocity[1] += s->acceleration[1];
    s->transform[3][1] += s->velocity[1];
}

void func_01B026A0(void)
{
    ParticleScene9351 *s = D_01B0E828;

    s->velocity[1] = -2.0f;
    s->acceleration[1] = 0.066666603f;
    s->velocity[0] = 0;
    s->transform[3][1] = s->front[1] - 60.0f;
    s->velocity[2] = 0;
    s->velocity[3] = 0;
    s->acceleration[0] = 0;
    s->acceleration[2] = 0;
    /* DEBT(ORDER): Keep the W store after the Z reset. */
    __asm__ volatile("" : : "m"(s->acceleration[2]));
    s->acceleration[3] = 0;
}

void func_01B026F8(void)
{
    ParticleScene9351 *s = D_01B0E828;
    ParticleModel *o = &D_01B0DF50;

    func_01B08B18(D_01B0D6B8, o, 7, 0, 0, 0, 0.12f);
    __asm__ volatile("lq       $7, 0(%1)\n"
                     "sq       $7, 0(%0)"
                     :
                     : "r"(o->position), "r"(s->front)
                     : "$7", "memory");
    o->heading = s->heading;
    o->position[1] -= 1.0f;
}
