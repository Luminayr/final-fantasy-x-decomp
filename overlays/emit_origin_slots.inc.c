#include "animated_particle_slot.h"
#include "model_particle_scene.h"

extern ParticleScene9607 *EFFECT;
extern P8PppMgr RESOURCES[];

extern AnimatedParticleSlot *ALLOC_SLOT(void);
extern ShapeAnimation **GET_ANIMATION(P8PppMgr *, s32);
extern void PLAY_SHAPE(ShapePlayer *, ShapeAnimation *);
extern void func_002DD128(float (*)[4]);
extern float func_002B3DB0(float);
extern float func_002B3DF8(float);
extern void func_002DD318(float (*)[4], float (*)[4], float);
extern void func_002DCE08(float *, float (*)[4], float *);

void EMIT_ORIGIN(void) {
    float mat[4][4];
    float offset[4];
    float radial[4];
    float *origin = EFFECT->origin;
    s32 i;

    radial[0] = 0.0f;
    radial[1] = 0.0f;
    radial[3] = 1.0f;
    for (i = 0; i < 3; i++) {
        AnimatedParticleSlot *p = ALLOC_SLOT();
        if (p == 0) {
            break;
        }
        PLAY_SHAPE(&p->animation, *GET_ANIMATION(RESOURCES, 5));
        func_002DD128(mat);
        func_002DD318(mat, mat, func_002B3DB0(3.1415927f));
        radial[2] = func_002B3DB0(100.0f);
        func_002DCE08(offset, mat, radial);

        VU0_LQC2(1, 0, origin);
        VU0_LQC2(2, 0, offset);
        VU0_OP("vadd.xyz $vf1, $vf1, $vf2");
        VU0_SQC2(1, 0, p->pos);

        p->pos[1] += func_002B3DB0(30.0f) + 10.0f;
        p->velocity[0] = func_002B3DB0(0.1f);
        p->velocity[1] = -func_002B3DF8(0.1f);
        p->velocity[2] = func_002B3DB0(0.1f);
        p->angle = func_002B3DB0(3.1415927f);
        p->acceleration[0] = 0.0f;
        p->acceleration[1] = p->velocity[1] * -0.01f;
        p->acceleration[2] = 0.0f;
        p->accelerationScale = 1.0f;
        {
            float sc = (func_002B3DB0(0.2f) + 1.0f) * 0.1f;
            p->colorDuration = 0x10;
            p->colorFrame = -0x10;
            p->scaleFactor = 0.0f;
            p->scaleDuration = 0x20;
            p->baseScale = sc;
            p->scaleFrame = 0;
            p->life = 0x20;
            p->endColor.rgba[3] = 0;
        }
    }
}
