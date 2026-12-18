#include "animated_particle.h"

void func_01B04540(AnimatedParticlePool *pool, float *matrix, float gravity, float drag)
{
    float *destination = pool->matrix;
    /* DEBT(REG): Test the matrix in a2 while a1 retains the copy source. */
    float *source = matrix;
    /* DEBT(REG): Both comparisons use f0 across the gravity branch. */
    float zero = 0.0f;

    if (gravity != zero) {
        pool->gravity_on = 1;
        pool->gravity = gravity;
    } else {
        pool->gravity_on = 0;
        /* DEBT(ORDER): Reload zero on the disabled gravity path. */
        __asm__("" : "+f"(zero) :  : "$f0");
        zero = 0.0f;
    }

    /* DEBT(FAKE): Reproduce the explicit nop before the drag comparison. */
    __asm__ volatile("nop" : "+r"(source) : : "memory");
    if (drag != zero) {
        pool->drag_on = 1;
        pool->drag = drag;
    } else {
        pool->drag_on = 0;
    }

    if (source != 0) {
        pool->matrix_on = 1;
        func_002DD0C0(destination, matrix);
    } else {
        pool->matrix_on = 0;
    }
}
