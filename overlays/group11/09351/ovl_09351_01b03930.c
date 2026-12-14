#include "model_particle_scene.h"

extern u8 D_01B0D6B8[];
extern ParticleModel D_01B0E080[];
extern ParticleScene9351 *D_01B0E828;
extern void D_01B037E0(ParticleModel *);
extern void D_01B03800(ParticleModel *);

extern void func_01B08B18(void *, ParticleModel *, s32, s32, s32, s32, float);
extern void func_002DCE08(void *, void *, void *);
extern void func_01B0C650(ParticleTimer *, s32);

void func_01B03930(void)
{
    ParticleScene9351 *scene = D_01B0E828;
    ParticleModel *model = D_01B0E080;
    ParticleModelMotion *motion;
    ParticleTimer *timer;

    func_01B08B18(D_01B0D6B8, model, 8, 0, 0, 0, 0.04f);
    model->pitch = scene->facing[0];
    model->update = D_01B037E0;
    model->heading = scene->facing[1];

    model++;
    func_01B08B18(D_01B0D6B8, model, 9, 0xF, 0, 0, 0.0f);
    model->pitch = scene->facing[0];
    model->update = D_01B03800;
    model->heading = scene->facing[1];

    motion = &scene->motion;
    scene->motion.acceleration[0] = 0.0f;
    motion->acceleration[1] = 0.0f;
    motion->acceleration[2] = -125.0f;
    motion->acceleration[3] = 0.0f;
    func_002DCE08(motion->acceleration, scene->transform, motion->acceleration);

    /* DEBT(ORDER): Preserve the countdown and velocity store sequence before starting the timer. */
    {
        volatile ParticleModelMotion *state = motion;
        state->remaining = 43;
        state->velocity[3] = 0.0f;
        state->velocity[0] = 0.0f;
        state->velocity[1] = 0.0f;
        state->velocity[2] = 0.0f;
    }
    timer = &scene->phaseTimer;
    /* DEBT(ORDER): Use an integer store for the timer reset after the motion update. */
    __builtin_memset(&timer->phase, 0, sizeof(timer->phase));
    {
        s32 delay = 60;
        timer->duration = 40;
        timer->delay = delay;
    }
    timer->mode = 0;
    func_01B0C650(timer, 0x2B);
}
