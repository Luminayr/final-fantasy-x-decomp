#include "animated_particle_slot.h"
#include "ffx/oef2.h"

extern u32 D_00307F2C;
extern u8 D_01B0B2D0[];
extern Oef2Hdr D_01B10AB0;

extern float func_002B3DB0(float);
extern float func_002B3DF8(float);
extern ShapeAnimation **func_01B07948(void *, s32);
extern void func_01B08760(ShapePlayer *, ShapeAnimation *);
extern AnimatedParticleSlot *func_01B0AD18(void);

void func_01B013E0(float *pos) {
    AnimatedParticleSlot *p;
    ShapeAnimation *tex;

    p = func_01B0AD18();
    if (p == 0) {
        return;
    }

    tex = op_oef2_a_get(&D_01B10AB0, 9, 0);
    func_01B08760(&p->animation, tex);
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
    p->life = 0x20;
    p->colorDuration = 0x20;

    if ((D_00307F2C & 3) == 0) {
        p = func_01B0AD18();
        if (p != 0) {
            tex = *func_01B07948(D_01B0B2D0, 8);
            func_01B08760(&p->animation, tex);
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
}
