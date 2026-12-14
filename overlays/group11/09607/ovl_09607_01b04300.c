#include "animated_particle_slot.h"
#include "vu0.h"

typedef struct {
    u8 pad00[0x2B40];
    float v2B40[4];
} Work4300;

extern Work4300 *D_01B0BC98;
extern u8 D_01B0BB70[];

extern AnimatedParticleSlot *func_01B0B1C8(void);
extern ShapeAnimation **func_01B07880(void *, s32);
extern void func_01B086B8(ShapePlayer *, ShapeAnimation *);

extern void func_002DD128(float *);
extern void func_002DD318(float *, float *, float);
extern void func_002DCE08(float *, float *, float *);
extern float func_002B3DB0(float);
extern float func_002B3DF8(float);

void ovl_09607_01b04300(void)
{
    float mat[4][4];
    float out[4];
    float vec[4];
    float *base = D_01B0BC98->v2B40;
    AnimatedParticleSlot *p;
    s32 i;

    vec[0] = 0.0f;
    vec[1] = 0.0f;
    vec[3] = 1.0f;

    i = 0;
    while (i < 3) {
        p = func_01B0B1C8();
        if (p == 0) {
            break;
        }
        func_01B086B8(&p->animation, *func_01B07880(D_01B0BB70, 5));
        func_002DD128(&mat[0][0]);
        func_002DD318(&mat[0][0], &mat[0][0], func_002B3DB0(3.14159274f));
        vec[2] = func_002B3DB0(100.0f);
        func_002DCE08(out, &mat[0][0], vec);
        {
            VU0_LQC2(1, 0, base);
            VU0_LQC2(2, 0, out);
            VU0_OP("vadd.xyz $vf1, $vf1, $vf2");
            VU0_SQC2(1, 0, p->pos);
        }
        i++;
        p->pos[1] += func_002B3DB0(30.0f) + 10.0f;
        p->velocity[0] = func_002B3DB0(0.1f);
        p->velocity[1] = -func_002B3DF8(0.1f);
        p->velocity[2] = func_002B3DB0(0.1f);
        p->angle = func_002B3DB0(3.14159274f);
        p->acceleration[0] = 0.0f;
        p->acceleration[1] = p->velocity[1] * -0.01f;
        p->acceleration[2] = 0.0f;
        p->accelerationScale = 1.0f;
        p->baseScale = (func_002B3DB0(0.2f) + 1.0f) * 0.1f;
        p->colorDuration = 16;
        p->colorFrame = -16;
        p->endColor.rgba[3] = 0;
        p->scaleFactor = 0.0f;
        p->scaleDuration = 32;
        p->scaleFrame = 0;
        /* DEBT(ORDER): Keep the scale frame store at this point in particle setup. */
        __asm__ volatile("" : : "m"(p->scaleFrame));
        p->life = 32;
    }
}
