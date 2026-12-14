#include "animated_particle_slot.h"
#include "vu0.h"

extern u8 *D_01B0A988;
extern u8 D_01B0A860[];

extern AnimatedParticleSlot *func_01B09EB8(void);
extern ShapeAnimation **func_01B06678(void *, s32);
extern void func_01B074B0(ShapePlayer *, ShapeAnimation *);
extern void func_002DD128(float (*)[4]);
extern float func_002B3DB0(float);
extern float func_002B3DF8(float);
extern void func_002DD318(float (*)[4], float (*)[4], float);
extern void func_002DCE08(float *, float (*)[4], float *);

void func_01B03138(void) {
    float mat[4][4];
    float v1[4];
    float v2[4];
    u8 *s4 = D_01B0A988 + 0x2B40;
    s32 i;

    v2[0] = 0.0f;
    v2[1] = 0.0f;
    v2[3] = 1.0f;
    for (i = 0; i < 3; i++) {
        AnimatedParticleSlot *p = func_01B09EB8();
        if (p == 0) {
            break;
        }
        func_01B074B0(&p->animation, *func_01B06678(D_01B0A860, 5));
        func_002DD128(mat);
        func_002DD318(mat, mat, func_002B3DB0(3.1415927f));
        v2[2] = func_002B3DB0(100.0f);
        func_002DCE08(v1, mat, v2);

        VU0_LQC2(1, 0, s4);
        VU0_LQC2(2, 0, v1);
        VU0_OP("vadd.xyz $vf1, $vf1, $vf2");
        VU0_SQC2(1, 0, p);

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
