#include "model_particle_scene.h"

extern ParticleScene9351 *D_01B0E828;
extern void func_002DD068(float *, float *, float);
extern void func_01B0C650(ParticleTimer *, int);
extern void func_01B03778(float *);

#define ADD_IN_PLACE(dst, src) do { \
    VU0_LQC2(1, 0, dst); \
    VU0_LQC2(2, 0, src); \
    VU0_OP("vadd.xyz $vf1, $vf1, $vf2"); \
    VU0_SQC2(1, 0, dst); \
} while (0)

void func_01B03800(ParticleModel *model)
{
    ParticleScene9351 *effect = D_01B0E828;
    ParticleModelMotion *motion = &effect->motion;
    float scale;
    float *velocity;

    if (motion->remaining > 0) {
        float t = (float)motion->remaining / 43.0f;
        scale = (1.0f - t) * 0.05f + t * 0.0f;
        if (--motion->remaining == 0) {
            ParticleTimer *timer;
            int duration;

            func_002DD068(motion->acceleration, motion->acceleration, 10.0f);
            timer = &effect->beamTimer;
            duration = 60;
            /* Materialize the duration before initializing the timer. */
            /* DEBT(ORDER): Require duration at this point to constrain instruction scheduling. */
            __asm__("" : : "r"(duration));
            /* DEBT(ORDER): Clear the phase with an integer store so zero need not survive the call in an FPR. */
            __builtin_memset(&timer->phase, 0, sizeof(timer->phase));
            timer->duration = duration;
            timer->delay = 0;
            timer->mode = 0;
            func_01B0C650(timer, 20);
        }
        func_01B03778(model->position);
    } else {
        scale = 0.05f;
    }
    velocity = motion->velocity;
    model->modelScale[0] = model->modelScale[1] = model->modelScale[2] = model->modelScale[3] = scale;
    ADD_IN_PLACE(velocity, motion->acceleration);
    ADD_IN_PLACE(model->position, velocity);
}
