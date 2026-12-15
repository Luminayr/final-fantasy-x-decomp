#include "model_particle_scene.h"
#include "vu0.h"

typedef struct Ovl09351Cfg {
    s32 unk00;
    s32 count;
} Ovl09351Cfg;

extern Ovl09351Cfg D_01B011F0;
extern ParticleScene9351 *D_01B0E828;

extern float func_002B3DB0(float);
extern float func_002B3DF8(float);
extern void func_002DCE08(float *, float *, float *);
extern void func_002DD128(float *);
extern void func_002DD318(float *, float *, float);
extern void func_002DD998(float *, float *, float);

extern void func_01B079E8(s32, float *, float *);
extern s32 func_01B07C98(P8Motion *);

static __inline__ void wrap_ang_9351(float *p, float d) {
    float v = *p + d;
    if (v > 3.1415927f) {
        v -= 6.2831855f;
    } else if (v < -3.1415927f) {
        v += 6.2831855f;
    }
    *p = v;
}

static __inline__ void wrap_ang_9351_f1(float *p, float d) {
    float v = *p;
    v += d;
    if (v > 3.1415927f) {
        v -= 6.2831855f;
    } else if (v < -3.1415927f) {
        v += 6.2831855f;
    }
    *p = v;
}

void func_01B02F58(P8Task *task) {
    float mat[16];
    float v0[4];
    float v1[4];
    ParticleScene9351 *work = D_01B0E828;
    ParticleTarget *elem = work->targets;
    s32 allDone = 1;
    s32 i;
    float dist;

    v0[0] = 0.0f;
    v0[1] = 0.0f;
    v0[3] = 0.0f;

    for (i = 0; i < D_01B011F0.count; i++, elem++) {
        if (func_01B07C98(&elem->motion) == 0) {
            allDone = 0;
        }
        if (elem->finished == 0) {
            allDone = 0;
        }
        if (elem->delay > 0) {
            elem->delay--;
            continue;
        }
        if (elem->remaining > 0) {
            float t;
            float sixty;
            /* DEBT(REG): Keep vertical velocity in $f5 while integrating the height. */
            register float verticalSpeed __asm__("$f5");
            /* DEBT(REG): Load vertical acceleration into $f0 before the velocity update. */
            register float verticalAccel __asm__("$f0");
            /* DEBT(REG): Reuse $f2 for the vertical position after computing the time fraction. */
            register float height __asm__("$f2");
            /* DEBT(REG): Keep angular velocity in $f4 across the radius interpolation. */
            register float angularSpeed __asm__("$f4");
            /* DEBT(REG): Hold the end radius in $f3 for the weighted sum. */
            register float endRadius __asm__("$f3");
            float one;
            t = (float)elem->remaining;
            sixty = 60.0f;
            t /= sixty;
            elem->remaining--;
            verticalSpeed = elem->velocity[1];
            verticalAccel = elem->acceleration[1];
            angularSpeed = elem->angularVelocity;
            /* DEBT(ORDER): Load angular velocity before the height update. */
            __asm__("" : "+f"(angularSpeed));
            verticalSpeed += verticalAccel;
            elem->velocity[1] = verticalSpeed;
            height = elem->position[1];
            height += verticalSpeed;
            elem->position[1] = height;
            one = 1.0f;
            endRadius = elem->endRadius;
            dist = endRadius * (one - t) + elem->startRadius * t;
            wrap_ang_9351_f1(&elem->angle, angularSpeed);
        } else {
            dist = elem->endRadius;
        }

        if (elem->mode == 1) {
            if (elem->slowRotation == 0) {
                wrap_ang_9351(&elem->rotation[0], func_002B3DF8(0.015707964f) + 0.015707964f);
                wrap_ang_9351(&elem->rotation[1], func_002B3DB0(0.015707964f) + 0.09424778f);
            } else {
                wrap_ang_9351(&elem->rotation[0], 0.003141593f);
                wrap_ang_9351(&elem->rotation[1], 0.015707964f);
            }
        } else {
            wrap_ang_9351(&elem->rotation[0], 0.31415927f);
            wrap_ang_9351(&elem->rotation[1], 0.31415927f);
            wrap_ang_9351(&elem->rotation[2], 0.31415927f);
        }

        v0[2] = -dist;
        func_002DD128(mat);
        func_002DD318(mat, mat, elem->angle);
        {
            /* DEBT(REG): Preserve the rotated offset address in s2 across matrix calls. */
            register float *pv1 __asm__("$18") = v1;
            func_002DCE08(pv1, mat, v0);
            func_01B079E8(i, elem->matrix, elem->rotation);
            func_002DD998(&elem->matrix[0], &elem->matrix[0], elem->scale[0]);
            func_002DD998(&elem->matrix[4], &elem->matrix[4], elem->scale[1]);
            func_002DD998(&elem->matrix[8], &elem->matrix[8], elem->scale[2]);

            if (elem->mode == 1) {
                float *dst = &elem->matrix[12];
                __asm__ volatile("lqc2     $vf1, 0(%0)\n"
                                 "lqc2     $vf2, 0(%1)\n"
                                 "vadd.xyz $vf1, $vf1, $vf2\n"
                                 "sqc2     $vf1, 0(%2)"
                                 :
                                 : "r"(work->ground), "r"(pv1), "r"(dst)
                                 : "memory");
            } else {
                elem->matrix[12] = elem->position[0];
                elem->matrix[14] = elem->position[2];
            }
            elem->matrix[13] = elem->position[1];
        }
    }

    if (allDone == 1) {
        work->finished = 1;
    }
}
