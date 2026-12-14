#include "model_particle_scene.h"
#include "animated_particle_slot.h"
#include "vu0.h"

#define COPY_VEC(dst, src) { MMI_COPY_LQ_A3(dst, src); MMI_COPY_SQ_A3(dst); }

static inline void wrap_angle(float *dst, float delta)
{
    float a = *dst + delta;
    if (a > 3.1415927f) {
        a -= 6.2831855f;
    } else if (a < -3.1415927f) {
        a += 6.2831855f;
    }
    *dst = a;
}

extern ParticleScene9607 *D_01B0A988;
extern u8 D_01B0A860[];

extern ShapeAnimation **func_01B06678(void *a0, s32 a1);
extern float func_01B03C18(s32 a0);
extern void func_01B03C68(s32 a0, s32 a1, s32 a2, float *a3);
extern void func_002DD128(float (*m)[4]);
extern void func_01B07040(float (*m)[4], float *v);
extern void func_002DD270(float (*dst)[4], float (*src)[4], float a0);
extern void func_002DD318(float (*dst)[4], float (*src)[4], float a0);
extern void func_002DCE38(float (*dst)[4], float (*a1)[4], float (*a2)[4]);
extern void func_002DCE08(float *dst, float (*m)[4], float *src);
extern AnimatedParticleSlot *func_01B09EB8(void);
extern void func_01B074B0(ShapePlayer *, ShapeAnimation *);
extern float func_002B3DB0(float a0);

void func_01B02200(void)
{
    float m00[4][4];
    float v40[4];
    float v50[4];
    float v60[4];
    float v70[4];
    float pts[2][4];
    ParticleScene9607 *g = D_01B0A988;
    Emitter *sub = &g->emitter;
    ShapeAnimation *tex;
    float floor_y;
    float (*pt)[4];
    /* DEBT(REG): Keep i in $21 across particle allocation calls. */
    register s32 i __asm__("$21");

    func_01B03C68(-1, 0x11, 0, v40);
    func_01B03C68(-1, 0x37, 0, v50);

    VU0_LQC2_INPUTS(1, v40, v50, v60);
    VU0_LQC2(2, 0, v50);
    VU0_OP("vsub.xyz $vf1, $vf1, $vf2");
    VU0_SQC2(1, 0, v60);

    VU0_LQC2_INPUTS(1, v50, v60, sub->position);
    VU0_LQC2(2, 0, v60);
    VU0_OP("vadd.xyz $vf1, $vf1, $vf2");
    VU0_SQC2(1, 0, sub->position);

    sub->position[1] -= 3.0f;
    func_002DD128(sub->matrix);
    func_01B07040(sub->matrix, sub->rotation);
    sub->matrix[3][2] = -100.0f;
    wrap_angle(&sub->orbitAngle, 0.0017453293f);

    func_002DD128(m00);
    func_002DD270(m00, m00, sub->orbitAngle);
    func_002DCE38(sub->matrix, sub->matrix, m00);
    sub->matrix[3][2] = 0.0f;

    v70[0] = 0.0f;
    v70[1] = 0.0f;
    v70[2] = -40.0f;
    v70[3] = 1.0f;
    func_002DCE08(v70, sub->matrix, v70);

    VU0_LQC2(1, 0, sub->position);
    VU0_LQC2(2, 0, v70);
    VU0_OP("vadd.xyz $vf1, $vf1, $vf2");
    VU0_SQC2(1, 0, sub->position);

    tex = *func_01B06678(D_01B0A860, 9);
    floor_y = func_01B03C18(-1) - 1.0f;
    func_01B03C68(-1, 0x92, 0, pts[0]);
    func_01B03C68(-1, 0xA3, 0, pts[1]);

    v70[0] = 0.0f;
    v70[1] = 0.0f;
    v70[3] = 1.0f;
    pt = pts;
    for (i = 0; i < 1; pt++, i++) {
        AnimatedParticleSlot *p = func_01B09EB8();
        if (p == 0) {
            break;
        }
        func_01B074B0(&p->animation, tex);
        func_002DD128(m00);
        func_002DD318(m00, m00, func_002B3DB0(3.1415927f));
        v70[2] = func_002B3DB0(10.0f);
        func_002DCE08(v60, m00, v70);
        COPY_VEC(p->pos, *pt);
        p->pos[0] += v60[0];
        p->pos[1] += func_002B3DB0(1.0f);
        p->pos[2] += v60[2];
        p->velocity[0] = func_002B3DB0(0.2f);
        p->velocity[1] = func_002B3DB0(0.1f) + -0.3f;
        p->velocity[2] = func_002B3DB0(0.2f);
        p->angle = func_002B3DB0(3.1415927f);
        p->acceleration[0] = 0.0f;
        p->acceleration[1] = 0.0001f;
        p->acceleration[2] = 0.0f;
        p->accelerationScale = 1.0f;
        p->baseScale = (func_002B3DB0(0.2f) + 1.0f) * 0.35f;
        p->life = 0x20;
        p->colorDuration = 0x10;
        p->colorFrame = -0x10;
        p->startColor.rgba[3] = 0x40;
        p->endColor.rgba[3] = 0;
        p->delay = 0;
        if (p->pos[1] > floor_y) {
            p->pos[1] = floor_y - 1.0f;
        }
    }

    sub->countdown--;
    if (sub->countdown == 0) {
        s32 c1e = 0x1E;
        sub->phase = 1;
        sub->countdown = c1e;
        v60[0] = (g->origin[0] - sub->position[0]) / 29.0f;
        v60[1] = (g->origin[1] - 20.0f - sub->position[1]) / 29.0f;
        v60[2] = (g->origin[2] - sub->position[2]) / 29.0f;
        sub->velocity[0] = v60[0] + v60[0];
        sub->velocity[1] = v60[1] + v60[1];
        {
            float vz = v60[2];
            sub->velocity[2] = vz + vz;
        }
        sub->velocity[3] = 0.0f;
        {
            float vx = v60[0];
            sub->acceleration[0] = (vx * -2.0f) / 29.0f;
        }
        {
            float vy = v60[1];
            sub->acceleration[1] = (vy * -2.0f) / 29.0f;
        }
        {
            /* DEBT(REG): Keep vz2 in $f0 to preserve the EE register allocation. */
            register float vz2 __asm__("$f0") = v60[2];
            sub->acceleration[2] = (vz2 * -2.0f) / 29.0f;
        }
        sub->acceleration[3] = 0.0f;
        sub->velocity[1] += -5.5172415f;
        sub->acceleration[1] += 0.39408869f;
    }
}
