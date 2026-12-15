#include "model_particle_scene.h"

extern ParticleObjectConfig D_01B008F0;
extern ParticleScene9649 *D_01B0B1F8;

extern float func_002B3DB0(float);
extern float func_002B3DF8(float);
extern void func_002DCE08(float *, float *, float *);
extern void func_002DD128(float *);
extern void func_002DD318(float *, float *, float);
extern void func_002DD998(float *, float *, float);

extern void func_01B05888(s32, float *, float *);
extern s32 func_01B05B38(P8Motion *);

static __inline__ void wrap_ang_9649(float *p, float d) {
    float v = *p + d;
    if (v > 3.1415927f) {
        v -= 6.2831855f;
    } else if (v < -3.1415927f) {
        v += 6.2831855f;
    }
    *p = v;
}

static __inline__ void wrap_ang_9649_f1(float *p, float d) {
    float v = *p;
    v += d;
    if (v > 3.1415927f) {
        v -= 6.2831855f;
    } else if (v < -3.1415927f) {
        v += 6.2831855f;
    }
    *p = v;
}

void func_01B01D38(P8Task *task) {
    float mat[16];
    float v0[4];
    float v1[4];
    ParticleScene9649 *work = D_01B0B1F8;
    ParticleTarget *elem = work->targets;
    s32 allDone = 1;
    s32 i;
    float dist;

    v0[0] = 0.0f;
    v0[1] = 0.0f;
    v0[3] = 0.0f;

    for (i = 0; i < D_01B008F0.count; i++, elem++) {
        if (func_01B05B38(&elem->motion) == 0) {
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
            /* DEBT(REG): Keep the updated velocity in $f5 through the position update. */
            register float velocityY __asm__("$f5");
            /* DEBT(REG): Load acceleration in $f0 before the radius interpolation. */
            register float accelerationY __asm__("$f0");
            /* DEBT(REG): Use $f2 for the vertical position while $f5 holds velocity. */
            register float positionY __asm__("$f2");
            /* DEBT(REG): Preserve the angular step in $f4 across both motion stores. */
            register float angularStep __asm__("$f4");
            /* DEBT(REG): Keep the end radius in $f3 for the weighted sum. */
            register float endRadius __asm__("$f3");
            float one;
            t = (float)elem->remaining;
            sixty = 60.0f;
            t /= sixty;
            elem->remaining--;
            velocityY = elem->velocity[1];
            accelerationY = elem->acceleration[1];
            angularStep = elem->angularVelocity;
            /* DEBT(ORDER): Load the angular step before updating velocity. */
            __asm__("" : "+f"(angularStep));
            velocityY += accelerationY;
            elem->velocity[1] = velocityY;
            positionY = elem->position[1];
            positionY += velocityY;
            elem->position[1] = positionY;
            one = 1.0f;
            endRadius = elem->endRadius;
            dist = endRadius * (one - t) + elem->startRadius * t;
            wrap_ang_9649_f1(&elem->angle, angularStep);
        } else {
            dist = elem->endRadius;
        }

        if (elem->mode == 1) {
            if (elem->slowRotation == 0) {
                wrap_ang_9649(&elem->rotation[0], func_002B3DF8(0.015707964f) + 0.015707964f);
                wrap_ang_9649(&elem->rotation[1], func_002B3DB0(0.015707964f) + 0.09424778f);
            } else {
                wrap_ang_9649(&elem->rotation[0], 0.003141593f);
                wrap_ang_9649(&elem->rotation[1], 0.015707964f);
            }
        } else {
            wrap_ang_9649(&elem->rotation[0], 0.31415927f);
            wrap_ang_9649(&elem->rotation[1], 0.31415927f);
            wrap_ang_9649(&elem->rotation[2], 0.31415927f);
        }

        v0[2] = -dist;
        func_002DD128(mat);
        func_002DD318(mat, mat, elem->angle);
        {
            /* DEBT(REG): Keep the transformed vector address in $18 across matrix calls. */
            register float *pv1 __asm__("$18") = v1;
            func_002DCE08(pv1, mat, v0);
            func_01B05888(i, elem->matrix, elem->rotation);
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
