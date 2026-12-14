#include "animated_particle_slot.h"
#include "vu0.h"

typedef struct Ovl09607Sub {
    u8 pad00[0x6C0];
    float vel[4];
    float acc[4];
    float mat[16];
    u8 pad720[0x40];
    float pos[4];
    float unk770[4];
    float ang;
    u8 pad784[0x1C];
    s32 timer;
    s32 state;
} Ovl09607Sub;

typedef struct Ovl09607Work {
    u8 pad00[0x2B40];
    float target[4];
    u8 pad2B50[0x370];
    Ovl09607Sub sub;
} Ovl09607Work;

extern Ovl09607Work *D_01B0BC98;
extern u8 D_01B0BB70[];

extern float func_002B3DB0(float);
extern void func_002DCE08(float *, float *, float *);
extern void func_002DCE38(float *, float *, float *);
extern void func_002DD128(float *);
extern void func_002DD270(float *, float *, float);
extern void func_002DD318(float *, float *, float);

extern float func_01B04E20(s32);
extern void func_01B04E70(s32, s32, s32, float *);
extern ShapeAnimation **func_01B07880(void *, s32);
extern void func_01B08248(float *, float *);
extern void func_01B086B8(ShapePlayer *, ShapeAnimation *);
extern AnimatedParticleSlot *func_01B0B1C8(void);

static __inline__ void wrap_ang_9607(float *p, float d) {
    float v = *p + d;
    if (v > 3.1415927f) {
        v -= 6.2831855f;
    } else if (v < -3.1415927f) {
        v += 6.2831855f;
    }
    *p = v;
}

void func_01B03428(void) {
    float mat[16];
    float v0[4];
    float v1[4];
    float diff[4];
    float tmp[4];
    float pts[2][4];
    Ovl09607Work *work = D_01B0BC98;
    Ovl09607Sub *sub = &work->sub;
    ShapeAnimation *tex;
    float baseY;
    s32 i;
    AnimatedParticleSlot *elem;
    float *pdiff;

    func_01B04E70(-1, 0x11, 0, v0);
    func_01B04E70(-1, 0x37, 0, v1);

    pdiff = diff;
    VU0_LQC2(1, 0, v0);
    VU0_LQC2(2, 0, v1);
    VU0_OP("vsub.xyz $vf1, $vf1, $vf2");
    VU0_SQC2(1, 0, pdiff);

    {
        float *p = sub->pos;
        VU0_LQC2(1, 0, v1);
        VU0_LQC2(2, 0, pdiff);
        VU0_OP("vadd.xyz $vf1, $vf1, $vf2");
        VU0_SQC2(1, 0, p);
    }

    sub->pos[1] -= 3.0f;

    func_002DD128(sub->mat);
    func_01B08248(sub->mat, sub->unk770);
    sub->mat[14] = -100.0f;

    wrap_ang_9607(&sub->ang, 0.0017453293f);

    func_002DD128(mat);
    func_002DD270(mat, mat, sub->ang);
    func_002DCE38(sub->mat, sub->mat, mat);

    sub->mat[14] = 0.0f;
    tmp[0] = 0.0f;
    tmp[1] = 0.0f;
    tmp[2] = -40.0f;
    tmp[3] = 1.0f;
    func_002DCE08(tmp, sub->mat, tmp);

    VU0_LQC2(1, 0, sub->pos);
    VU0_LQC2(2, 0, tmp);
    VU0_OP("vadd.xyz $vf1, $vf1, $vf2");
    VU0_SQC2(1, 0, sub->pos);

    tex = *func_01B07880(D_01B0BB70, 9);
    baseY = func_01B04E20(-1) - 1.0f;

    func_01B04E70(-1, 0x92, 0, pts[0]);
    func_01B04E70(-1, 0xA3, 0, pts[1]);

    tmp[0] = 0.0f;
    tmp[1] = 0.0f;
    tmp[3] = 1.0f;

    for (i = 0; i < 2; i++) {
        elem = func_01B0B1C8();
        if (elem == 0) {
            break;
        }
        func_01B086B8(&elem->animation, tex);
        func_002DD128(mat);
        func_002DD318(mat, mat, func_002B3DB0(3.1415927f));
        tmp[2] = func_002B3DB0(10.0f);
        func_002DCE08(pdiff, mat, tmp);

        MMI_COPY_LQ_A3(elem->pos, pts[i]);
        MMI_COPY_SQ_A3(elem->pos);
        elem->pos[0] += diff[0];
        elem->pos[1] += func_002B3DB0(1.0f);
        elem->pos[2] += diff[2];

        elem->velocity[0] = func_002B3DB0(0.2f);
        elem->velocity[1] = func_002B3DB0(0.1f) + -0.3f;
        elem->velocity[2] = func_002B3DB0(0.2f);
        elem->angle = func_002B3DB0(3.1415927f);

        elem->acceleration[0] = 0.0f;
        elem->acceleration[1] = 0.0001f;
        elem->acceleration[2] = 0.0f;
        elem->accelerationScale = 1.0f;

        elem->baseScale = (func_002B3DB0(0.2f) + 1.0f) * 0.35f;
        elem->life = 0x20;
        elem->colorDuration = 0x10;
        elem->colorFrame = -0x10;
        elem->startColor.rgba[3] = 0x40;
        elem->endColor.rgba[3] = 0;
        elem->delay = 0;

        if (elem->pos[1] > baseY) {
            elem->pos[1] = baseY - 1.0f;
        }
    }

    if (--sub->timer == 0) {
        s32 thirty = 30;
        s32 one = 1;
        float tx = work->target[0];
        sub->state = one;
        sub->timer = thirty;
        diff[0] = (tx - sub->pos[0]) / 29.0f;
        diff[1] = ((work->target[1] - 20.0f) - sub->pos[1]) / 29.0f;
        diff[2] = (work->target[2] - sub->pos[2]) / 29.0f;

        sub->vel[0] = diff[0] * 2.0f;
        sub->vel[1] = diff[1] * 2.0f;
        {
            float dz = diff[2];
            sub->vel[2] = dz * 2.0f;
        }
        sub->vel[3] = 0.0f;

        {
            float ax = diff[0];
            sub->acc[0] = (ax * -2.0f) / 29.0f;
        }
        {
            /* DEBT(REG): Keep ay in $f1 to preserve the EE register allocation. */
            register float ay __asm__("$f1") = diff[1];
            sub->acc[1] = (ay * -2.0f) / 29.0f;
        }
        sub->acc[2] = (diff[2] * -2.0f) / 29.0f;
        sub->acc[3] = 0.0f;

        sub->vel[1] += -5.5172415f;
        sub->acc[1] += 0.39408869f;
    }
}
