#include "model_particle_scene.h"

extern PARTICLE_SCENE *PARTICLE_EFFECT;

static inline float advance_angle(float spin, float current)
{
    float angle = current + spin;
    if (angle > 3.1415927f) angle -= 6.2831855f;
    else if (angle < -3.1415927f) angle += 6.2831855f;

    return angle;
}

/* The EE compiler keeps the velocity field as an induction pointer. */
#define PARTICLE_FROM_VELOCITY(v) ((Particle *)((u8 *)(v) - offsetof(Particle, velocity)))
#define ANGLE(v, i) (PARTICLE_FROM_VELOCITY(v)->angles[i])
#define SPIN(v, i) (PARTICLE_FROM_VELOCITY(v)->spin[i])

void PARTICLE_UPDATE(void)
{
    Particle *p = PARTICLE_EFFECT->emitter.particles;
    float *position = p->position, *velocity = p->velocity;
    const int stride = sizeof(Particle) / sizeof(float);
    int i;
    for (i = 17; i >= 0; position += stride, velocity += stride, i--, p++) {
        /* The original aligns this loop entry to eight bytes. */
        /* DEBT(FAKE): Handwritten template uses .align to control the emitted instructions. */
        __asm__ volatile(".align 3");
        EMITTER_ADD_VECTOR(velocity, p->acceleration);
        EMITTER_ADD_VECTOR(position, velocity);
        {
            /* DEBT(REG): Keep angle in $f0 for the assignment from ANGLE(velocity, 0). */
            /* DEBT(REG): Keep spin in $f1 for the assignment from SPIN(velocity, 0). */
            register float angle __asm__("$f0"), spin __asm__("$f1");
            float next;
            angle = ANGLE(velocity, 0);
            spin = SPIN(velocity, 0);
            next = advance_angle(spin, angle);
            ANGLE(velocity, 0) = next;
        }
        {
            float *dst;
            /* DEBT(REG): Keep angle in $f0 for the assignment from ANGLE(velocity, 1). */
            /* DEBT(REG): Keep spin in $f1 for the assignment from SPIN(velocity, 1). */
            register float angle __asm__("$f0"), spin __asm__("$f1");
            float next;
            dst = &p->angles[1];
            angle = ANGLE(velocity, 1);
            spin = SPIN(velocity, 1);
            next = advance_angle(spin, angle);
            *dst = next;
        }
        {
            float *dst = &p->angles[2];
            /* DEBT(REG): Keep angle in $f0 for the assignment from ANGLE(velocity, 2). */
            /* DEBT(REG): Keep spin in $f1 for the assignment from SPIN(velocity, 2). */
            register float angle __asm__("$f0"), spin __asm__("$f1");
            float next;
            spin = SPIN(velocity, 2);
            angle = ANGLE(velocity, 2);
            next = advance_angle(spin, angle);
            *dst = next;
        }
    }
}
