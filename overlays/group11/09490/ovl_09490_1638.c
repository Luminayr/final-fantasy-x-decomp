#include "animated_particle_slot.h"

extern s32 D_00307F2C;
extern u8 D_01B0B2D0;

extern float func_002B3DB0(float);
extern float func_002B3DF8(float);
extern ShapeAnimation **func_01B07948(void *, s32);
extern void func_01B08760(ShapePlayer *, ShapeAnimation *);
extern AnimatedParticleSlot *func_01B0AD18(void);

void func_01B01638(float *arg0) {
    ShapeAnimation *val;
    AnimatedParticleSlot *p;

    val = *func_01B07948(&D_01B0B2D0, 0);
    p = func_01B0AD18();
    if (p != 0) {
        func_01B08760(&p->animation, val);
        p->pos[0] = arg0[0] + func_002B3DB0(2.0f);
        p->pos[1] = arg0[1];
        p->pos[2] = arg0[2] + func_002B3DB0(2.0f);
        p->pos[3] = 1.0f;
        p->velocity[0] = func_002B3DB0(0.1f);
        p->velocity[1] = -(func_002B3DF8(0.1f) + 0.2f);
        p->velocity[2] = func_002B3DB0(0.1f);
        p->angle = func_002B3DB0(3.1415927f);
        p->acceleration[0] = 0.0f;
        p->acceleration[1] = 0.01f;
        p->acceleration[2] = 0.0f;
        p->accelerationScale = 1.0f;
        p->baseScale = (func_002B3DB0(0.2f) + 1.0f) * 0.2f;
        p->life = -1;
        p->colorDuration = 0;
        p->endColor.rgba[0] = 0x8C;
        p->endColor.rgba[1] = 0x96;
        p->endColor.rgba[2] = 0xB4;
        p->endColor.rgba[3] = 0x18;

        if ((D_00307F2C & 7) == 0) {
            p = func_01B0AD18();
            if (p != 0) {
                val = *func_01B07948(&D_01B0B2D0, 10);
                func_01B08760(&p->animation, val);
                p->pos[0] = arg0[0] + func_002B3DB0(2.0f);
                p->pos[1] = arg0[1];
                p->pos[2] = arg0[2] + func_002B3DB0(2.0f);
                p->pos[3] = 1.0f;
                p->velocity[0] = func_002B3DB0(0.25f);
                p->velocity[1] = -func_002B3DF8(0.5f);
                p->velocity[2] = func_002B3DB0(0.25f);
                p->angle = func_002B3DB0(3.1415927f);
                p->acceleration[0] = 0.0f;
                p->acceleration[1] = 0.025f;
                p->acceleration[2] = 0.0f;
                p->accelerationScale = 1.0f;
                p->baseScale = (func_002B3DB0(0.2f) + 1.0f) * 0.02f;
                p->life = -1;
                p->colorDuration = 0;
            }
        }
    }
}

void func_01B018B8(float *arg0) {
    AnimatedParticleSlot *p;
    ShapeAnimation *val;

    if ((D_00307F2C & 3) == 0) {
        p = func_01B0AD18();
        if (p != 0) {
            val = *func_01B07948(&D_01B0B2D0, 14);
            func_01B08760(&p->animation, val);
            p->pos[0] = arg0[0] + func_002B3DB0(2.0f);
            p->pos[1] = arg0[1];
            p->pos[2] = arg0[2] + func_002B3DB0(2.0f);
            p->pos[3] = 1.0f;
            p->velocity[0] = func_002B3DB0(0.25f);
            p->velocity[1] = -(func_002B3DF8(0.5f) + 0.5f);
            p->velocity[2] = func_002B3DB0(0.25f);
            p->angle = func_002B3DB0(3.1415927f);
            p->acceleration[0] = 0.0f;
            p->acceleration[1] = 0.05f;
            p->acceleration[2] = 0.0f;
            p->accelerationScale = 1.0f;
            p->baseScale = (func_002B3DB0(0.2f) + 1.0f) * 0.08f;
            p->endColor.rgba[3] = 0;
            p->startColor.rgba[3] = 0xA0;
            p->life = 0x20;
            p->colorDuration = 0x20;

            p = func_01B0AD18();
            if (p != 0) {
                val = *func_01B07948(&D_01B0B2D0, 15);
                func_01B08760(&p->animation, val);
                p->pos[0] = arg0[0] + func_002B3DB0(2.0f);
                p->pos[1] = arg0[1];
                p->pos[2] = arg0[2] + func_002B3DB0(2.0f);
                p->pos[3] = 1.0f;
                p->velocity[0] = func_002B3DB0(0.1f);
                p->velocity[1] = -(func_002B3DF8(0.3f) + 0.2f);
                p->velocity[2] = func_002B3DB0(0.1f);
                p->angle = func_002B3DB0(3.1415927f);
                p->acceleration[0] = 0.0f;
                p->acceleration[1] = 0.01f;
                p->acceleration[2] = 0.0f;
                p->accelerationScale = 1.0f;
                p->baseScale = (func_002B3DB0(0.2f) + 1.0f) * 0.1f;
                p->colorDuration = 0;
                p->life = -1;
                p->endColor.rgba[0] = 0xA0;
                p->endColor.rgba[1] = 0xC8;
                p->endColor.rgba[2] = 0xB4;
                p->endColor.rgba[3] = 0x40;
            }
        }
    }
}
