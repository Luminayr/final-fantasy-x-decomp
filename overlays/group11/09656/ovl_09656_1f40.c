#include "model_particle_scene.h"
#include "animated_particle_slot.h"

extern ParticleScene9607 *D_01B0A988;
extern u8 D_01B0A860[];

extern ShapeAnimation **func_01B06678(void *, s32);
extern float func_01B03C18(s32);
extern void func_002DD0C0(void *, void *);
extern void func_01B07098(void *, float);
extern AnimatedParticleSlot *func_01B09EB8(void);
extern void func_01B074B0(ShapePlayer *, ShapeAnimation *);
extern void func_002DCE08(void *, void *, void *);
extern float func_002B3DB0(float);
extern float func_002B3DF8(float);
extern void func_01B05E08(P8Task *);

static inline void copy_vec(void *dst, void *src) {
    __asm__ volatile("lq $7, 0(%0)" : : "r"(src), "r"(dst) : "$7", "memory");
    __asm__ volatile("sq $7, 0(%0)" : : "r"(dst) : "memory");
}

void func_01B01F40(P8Task *task) {
    float sp0[12];
    float sp30[4];
    s32 mask = task->arg.half[1] <= 0x59 ? 0xF : 1;
    s32 c = (u16)task->arg.half[0] + 1;

    task->arg.half[0] = c;
    if ((mask & c) == 0) {
        ParticleScene9607 *scene = D_01B0A988;
        void *s6 = *func_01B06678(D_01B0A860, 9);
        Particle *source = scene->emitter.particles;
        float fs0f = func_01B03C18(-1) - 1.0f;
        s32 i, j;

        func_002DD0C0(sp0, scene->emitter.matrix);
        copy_vec(sp30, scene->emitter.position);
        func_01B07098(sp0, 0.045f);

        for (i = 0; i < 18; source++, i++) {
            for (j = 0; j < 1; j++) {
                AnimatedParticleSlot *p = func_01B09EB8();
                if (p == 0) {
                    break;
                }
                func_01B074B0(&p->animation, s6);
                func_002DCE08(p->pos, sp0, source->offset);
                p->pos[0] += func_002B3DB0(10.0f);
                p->pos[1] += func_002B3DB0(4.0f) - 5.0f;
                p->pos[2] += func_002B3DB0(10.0f);
                p->velocity[0] = func_002B3DB0(0.2f);
                p->velocity[1] = func_002B3DB0(0.1f) + -0.3f;
                p->velocity[2] = func_002B3DB0(0.2f);
                p->angle = func_002B3DB0(3.1415927f);
                p->acceleration[0] = 0.0f;
                p->acceleration[2] = 0.0f;
                p->accelerationScale = 1.0f;
                p->acceleration[1] = 0.0001f;
                p->baseScale = (func_002B3DF8(0.5f) + 1.0f) * 0.35f;
                p->life = 0x20;
                p->colorDuration = 0x10;
                p->colorFrame = -0x10;
                p->startColor.rgba[3] = 0x40;
                p->endColor.rgba[3] = 0;
                p->delay = 0;
                if (fs0f < p->pos[1]) {
                    p->pos[1] = fs0f - 1.0f;
                }
            }
        }
    }

    task->arg.half[1] += 1;
    if (task->arg.half[1] >= 0x60) {
        func_01B05E08(task);
    }
}
