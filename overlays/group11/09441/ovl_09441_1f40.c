#include "scene.h"

extern s32 func_0011ABB8(void);
extern float func_002B3DF8(float);
extern float func_002B3DB0(float);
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

void func_01B01F40(P8Task *task) {
    float mat[4][4];
    float v0[4];
    float v1[4];
    SceneWork *base;
    TargetMotion *p;
    s32 i;

    if (func_0011ABB8() != 0) {
        return;
    }

    base = D_01B093A8;
    p = base->motion;
    v0[0] = 0.0f;
    v0[1] = 0.0f;
    v0[3] = 0.0f;

    i = 0;
    if (D_01B007C0.count > 0) {
        float *center = base->center;
        do {
            float r;

        if (p->delay > 0) {
            p->delay -= 1;
            goto next;
        }
        if (p->frames > 0) {
            float ratio = (float)(p->frames) / 500.0f;
            r = p->endRadius * (1.0f - ratio) + p->startRadius * ratio;
            p->frames -= 1;

            p->velocity[1] += p->acceleration[1];
            p->position[1] += p->velocity[1];
            p->angularVelocity += p->angularAcceleration;
            if (p->angularVelocity < -0.12566371f) {
                p->angularVelocity = -0.12566371f;
            }
            add_angle(&p->angle, p->angularVelocity);
        } else {
            r = p->endRadius;
        }

        add_angle(&p->rotation[0], func_002B3DF8(0.015707964f) + 0.015707964f);
        add_angle(&p->rotation[1], -(func_002B3DB0(0.015707964f) + 0.09424778f));

        v0[2] = -r;
        func_002DD128(mat);
        func_002DD318(mat, mat, p->angle);
        func_002DCE08(v1, mat, v0);
        func_01B04B18(i, p->matrix, p->rotation);
        func_002DD998(p->matrix[0], p->matrix[0], p->scale[0]);
        func_002DD998(p->matrix[1], p->matrix[1], p->scale[1]);
        func_002DD998(p->matrix[2], p->matrix[2], p->scale[2]);

        {
            float *dst = p->matrix[3];
            __asm__ volatile("lqc2     $vf1, 0(%0)\n"
                             "lqc2     $vf2, 0(%1)\n"
                             "vadd.xyz $vf1, $vf1, $vf2\n"
                             "sqc2     $vf1, 0(%2)"
                             :
                             : "r"(center), "r"(v1), "r"(dst)
                             : "memory");
        }
        p->matrix[3][1] = p->position[1];
        next:
            p++;
            i++;
        } while (i < D_01B007C0.count);
    }
}
