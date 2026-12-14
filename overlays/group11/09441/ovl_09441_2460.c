#include "scene.h"

extern void func_01B04598(s32, void *);
extern void func_01B04448(s32, s32);
extern void func_002DD128(float (*)[4]);
extern void func_002DD318(float (*)[4], float (*)[4], float);
extern void func_002DCE08(float *, float (*)[4], float *);
extern void func_002DD998(void *, void *, float);

static inline void add_angle(float *dst, float delta) {
    float a = *dst + delta;
    if (a > 3.1415927f) {
        a -= 6.2831855f;
    } else if (a < -3.1415927f) {
        a += 6.2831855f;
    }
    *dst = a;
}

void func_01B02460(P8Task *task) {
    float mat[4][4];
    float v0[4];
    float v1[4];
    TargetMotion *p = D_01B093A8->motion;
    s32 i;

    v0[0] = 0.0f;
    v0[1] = 0.0f;
    v0[3] = 0.0f;

    for (i = 0; i < D_01B007C0.count; i++, p++) {
        float ratio;
        float r;

        if (p->delay > 0) {
            p->delay -= 1;
            continue;
        }
        if (p->frames <= 0) {
            continue;
        }
        ratio = (float)(p->frames) / 500.0f;
        r = p->endRadius * (1.0f - ratio) + p->startRadius * ratio;
        p->frames -= 1;

        p->velocity[1] += p->acceleration[1];
        p->position[1] += p->velocity[1];
        p->angularVelocity += p->angularAcceleration;
        if (p->angularVelocity < -0.12566371f) {
            p->angularVelocity = -0.12566371f;
        }

        add_angle(&p->angle, p->angularVelocity);

        if (p->frames == 0) {
            func_01B04598(i, 0);
            func_01B04448(i, 1);
        }

        add_angle(&p->rotation[0], 0.31415927f);
        add_angle(&p->rotation[1], -0.31415927f);

        v0[2] = -r;
        func_002DD128(mat);
        func_002DD318(mat, mat, p->angle);
        func_002DCE08(v1, mat, v0);
        func_01B04B18(i, p->matrix, p->rotation);
        func_002DD998(p->matrix[0], p->matrix[0], p->scale[0]);
        func_002DD998(p->matrix[1], p->matrix[1], p->scale[1]);
        func_002DD998(p->matrix[2], p->matrix[2], p->scale[2]);
        p->matrix[3][0] = p->position[0];
        p->matrix[3][1] = p->position[1];
        p->matrix[3][2] = p->position[2];
    }
}
