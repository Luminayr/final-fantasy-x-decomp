#include "model_particle_scene.h"

#define COPY_VEC(dst, src) { MMI_COPY_LQ_A3(dst, src); MMI_COPY_SQ_A3(dst); }

extern u8 D_01B0D6B8[];
extern ParticleModel D_01B0DE20[];
extern ParticleScene9351 *D_01B0E828;

extern void func_01B0C4E0(ColorTrack *, s32);
extern void func_01B0C650(ParticleTimer *, s32);
extern void func_01B0C758(ParticleShake *, s32);
extern void func_01B08B18(void *, ParticleModel *, s32, s32, s32, s32, float);

void func_01B02DA8(void)
{
    ParticleScene9351 *scene = D_01B0E828;
    ColorTrack *color = &scene->colors[0];
    ParticleShake *shake = &scene->shakes[0];
    float *ground = scene->ground;
    ParticleTimer *timer;
    ParticleModel *model;

    color->start[2] = 0xFF;
    color->start[1] = 0xFF;
    color->start[0] = 0xFF;
    color->start[3] = 0x80;
    color->end[0] = 0xFF;
    color->end[1] = 0xFF;
    color->end[2] = 0xFF;
    color->end[3] = 0;
    color->delay = 0;
    color->blend = 0x48;
    color->fix = 0;
    func_01B0C4E0(color, 0x18);

    timer = &scene->phaseTimer;
    timer->duration = 100;
    timer->mode = 3;
    timer->phase = 0.0f;
    timer->delay = 0;
    func_01B0C650(timer, 100);

    func_01B0C758(shake, 0x30);
    shake->curve[0][0] = 4.0f;
    shake->curve[0][1] = 2.0f;
    shake->curve[0][2] = 0;
    shake->curve[1][0] = 4.0f;
    shake->curve[1][1] = 2.0f;
    shake->curve[1][2] = 0;
    shake->flags |= 3;

    model = &D_01B0DE20[0];
    func_01B08B18(D_01B0D6B8, model, 6, 0, 0, 0, 0.2f);
    {
        /* DEBT(REG): Keep the model position in v1 for the quadword store. */
        register float *v1 __asm__("$3") = model->position;
        COPY_VEC(v1, ground);
    }
    model->heading = scene->heading;
    model->position[1] -= 10.0f;

    model = &D_01B0DE20[6];
    func_01B08B18(D_01B0D6B8, model, 12, 1, 0, 0, 0.11f);
    {
        /* DEBT(REG): Keep the model position in v1 for the quadword store. */
        register float *v1 __asm__("$3") = model->position;
        COPY_VEC(v1, ground);
    }
    model->heading = scene->heading;
    model->position[1] -= 1.0f;
}
