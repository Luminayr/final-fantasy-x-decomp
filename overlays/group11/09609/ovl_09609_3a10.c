#include "animated_particle_slot.h"

extern u32 D_00307F2C;
extern u8 D_01B0DEB0[];
extern u8 D_01B17DF0[];

extern float func_002B3DB0(float);
extern float func_002B3DF8(float);
extern void *func_002B49A0(void *, s32, s32);
extern ShapeAnimation **func_01B0A4A8(void *, s32);
extern void func_01B0B458(ShapePlayer *, ShapeAnimation *);
extern AnimatedParticleSlot *func_01B0D948(void);

void func_01B03A10(float *pos) {
    AnimatedParticleSlot *p;
    ShapeAnimation *tex;

    p = func_01B0D948();
    if (p == 0) {
        return;
    }

    tex = func_002B49A0(D_01B17DF0, 9, 0);
    func_01B0B458(&p->animation, tex);
    p->pos[0] = pos[0] + func_002B3DB0(2.0f);
    p->pos[1] = pos[1];
    p->pos[2] = pos[2] + func_002B3DB0(2.0f);
    p->pos[3] = 1.0f;
    p->velocity[0] = func_002B3DB0(0.1f);
    p->velocity[1] = -func_002B3DF8(0.5f);
    p->velocity[2] = func_002B3DB0(0.1f);
    p->angle = func_002B3DB0(3.1415927f);
    p->acceleration[0] = 0.0f;
    p->acceleration[1] = 0.01f;
    p->acceleration[2] = 0.0f;
    p->accelerationScale = 1.0f;
    p->baseScale = (func_002B3DB0(0.2f) + 1.0f) * 0.025f;
    p->endColor.rgba[3] = 0;
    p->life = 32;
    p->colorDuration = 32;

    if ((D_00307F2C & 3) == 0) {
        p = func_01B0D948();
        if (p == 0) {
            return;
        }
        tex = *func_01B0A4A8(D_01B0DEB0, 6);
        func_01B0B458(&p->animation, tex);
        p->pos[0] = pos[0] + func_002B3DB0(2.0f);
        p->pos[1] = pos[1];
        p->pos[2] = pos[2] + func_002B3DB0(2.0f);
        p->pos[3] = 1.0f;
        p->velocity[0] = func_002B3DB0(0.25f);
        p->velocity[1] = -func_002B3DF8(0.25f);
        p->velocity[2] = func_002B3DB0(0.25f);
        p->angle = func_002B3DB0(3.1415927f);
        p->acceleration[0] = 0.0f;
        p->acceleration[1] = 0.01f;
        p->acceleration[2] = 0.0f;
        p->accelerationScale = 1.0f;
        p->baseScale = (func_002B3DB0(0.2f) + 1.0f) * 0.1f;
        p->life = -1;
        p->colorDuration = 0;
    }
}
