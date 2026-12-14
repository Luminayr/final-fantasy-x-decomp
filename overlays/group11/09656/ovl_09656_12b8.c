#include "model_particle_scene.h"

extern ParticleScene9607 *D_01B0A988;
extern u32 D_01B0A97C;

extern void func_01B037C8(s32, void *, s32);
extern s32 func_01B03EF8(void *);
extern float func_01B03C18(s32);
extern void func_01B06E18(void *, void *, void *);
extern void func_01B04A38(s32, void *);
extern void func_01B04FB8(s32, void *, void *);
extern void func_01B06F20(void *, void *, void *);
extern void func_01B013D8(void);
extern void func_01B01628(void);

#define COPY_VEC(dst, src) do { \
    __asm__ volatile("lq $7, 0(%0)" : : "r"(src), "r"(dst) : "$7", "memory"); \
    __asm__ volatile("sq $7, 0(%0)" : : "r"(dst) : "memory"); \
} while (0)

void func_01B012B8(void) {
    float v0[4];
    float v1[4];
    float v2[4];
    ParticleScene9607 *scene = D_01B0A988;
    float *start = scene->start;
    float *ground;

    func_01B037C8(-1, v0, 0);
    COPY_VEC(start, v0);

    ground = scene->ground;
    scene->ground[1] = func_01B03C18(func_01B03EF8(ground));

    func_01B06E18(v1, v0, ground);
    v1[0] = 0.0f;
    COPY_VEC(scene->facing, v1);
    {
        float *source = scene->source;
        COPY_VEC(source, v0);
    }

    {
        u8 *transform = scene->transform;
        /* DEBT(REG): Load the actor selector into a0 before setting up the transform argument. */
        register s32 actor __asm__("$4") = -1;
        /* DEBT(ORDER): Keep the a1 move in the call delay slot. */
        __asm__("" : "+r"(transform), "+r"(actor));
        func_01B04A38(actor, transform);
        func_01B04FB8(-1, transform, v1);
    }

    scene->heading = v1[1];
    {
        float *offsetPoint = scene->offsetPoint;
        float f_neg60 = -60.0f;
        float f_one = 1.0f;
        v2[2] = f_neg60;
        v2[3] = f_one;
        v2[0] = 0.0f;
        v2[1] = 0.0f;
        COPY_VEC(offsetPoint, start);
        func_01B06F20(v1, offsetPoint, v2);
    }

    scene->updateTask = 0;
    scene->finished = 0;
    D_01B0A97C = 1;
    func_01B013D8();
    func_01B01628();
}
