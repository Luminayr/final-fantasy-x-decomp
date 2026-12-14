#include "model_particle_scene.h"

extern ParticleScene9649 *D_01B0B1F8;
extern ParticleObjectConfig D_01B008F0;
extern void D_01B01D38(P8Task *);

extern void func_01B04098(s32, float *, s32);
extern float func_01B044E8(s32);
extern float func_002B3DB0(float);
extern float func_01B07890(float *, float *);
extern void func_01B076E8(float *, float *, float *);
extern float func_01B03F70(s32);
extern void func_01B05308(s32, void *);
extern void func_01B051B8(s32, s32);
extern P8Task *func_01B06658(P8TaskFn);
extern void func_01B06820(P8Task *);

void func_01B02198(void) {
    float position[4];
    float angles[4];
    ParticleScene9649 *scene = D_01B0B1F8;
    ParticleTarget *target = scene->targets;
    ParticleTarget *first = target;
    s32 count = D_01B008F0.count;
    float maxDistance = 0.0f;
    s32 i;
    P8Task *obj;

    for (i = 0; i < count; i++) {
        float dist, angle, speed;

        target->motion.done = 1;
        func_01B04098(i, position, 0);
        func_01B044E8(i);
        target->position[1] = position[1];
        func_002B3DB0(5.0f);
        target->position[1] = func_002B3DB0(5.0f) + -130.0f + position[1];
        position[1] = scene->ground[1];
        dist = func_01B07890(position, scene->ground);
        if (maxDistance < dist) {
            maxDistance = dist;
        }
        target->startRadius = dist;
        target->endRadius = dist;
        func_01B076E8(angles, scene->ground, position);

        angle = angles[1];
        speed = 0.034906585f;
        target->velocity[0] = 0;
        target->velocity[1] = 0;
        target->velocity[2] = 0;
        target->velocity[3] = 0;
        target->acceleration[0] = 0;
        target->acceleration[1] = 0;
        target->acceleration[2] = 0;
        target->acceleration[3] = 0;
        target->rotation[0] = 0;
        target->angle = angle;
        target->angularVelocity = speed;

        {
            float yaw = func_01B03F70(i);
            float scale = 0.75f;
            s32 index = i;
            void *matrix;
            /* DEBT(ORDER): Keep mode and rotation resets before the timer stores. */
            volatile ParticleTarget *state = target;
            /* DEBT(ORDER): Keep scale, index live at this point to preserve instruction scheduling. */
            __asm__ volatile("" : "+f"(scale), "+r"(index));
            state->mode = 1;
            matrix = target->matrix;
            state->rotation[2] = 0;
            state->rotation[3] = 0;
            state->remaining = 0;
            state->delay = 0;
            state->slowRotation = 1;
            target->finished = 0;
            target->rotation[1] = yaw;
            target->scale[2] = target->scale[1] = target->scale[0] = scale;
            func_01B05308(index, matrix);
        }

        target++;
        func_01B051B8(i, 0);
    }

    if (35.0f < maxDistance) {
        ParticleObjectConfig *p = &D_01B008F0;
        s32 n;
        /* DEBT(ORDER): Keep p live at this point to preserve instruction scheduling. */
        __asm__ volatile("" : "+r"(p));
        maxDistance = 35.0f / maxDistance;
        /* DEBT(ORDER): Keep maxDistance, p live at this point to preserve instruction scheduling. */
        __asm__ volatile("" : "+f"(maxDistance) : "r"(p));
        n = p->count;
        target = first;
        for (i = 0; i < n; i++) {
            target->endRadius *= maxDistance;
            target++;
        }
    }

    obj = func_01B06658(D_01B01D38);
    func_01B06820(obj);
    scene->targetTask = obj;
}
