#include "common.h"

typedef struct Pool {
    int count;
    struct Particle *items;
    u8 pad08[8];
    int gravity_on;
    float gravity;
    int drag_on;
    float drag;
    int matrix_on;
    u8 pad24[12];
    float matrix[16];
} Pool;

extern void func_002DD0C0(void *, void *);

void func_01B04540(Pool *pool, void *matrix, float gravity, float drag)
{
    float *destination = pool->matrix;
    register void *source __asm__("$6") = matrix;
    register float zero __asm__("$f0") = 0.0f;

    if (gravity != zero) {
        pool->gravity_on = 1;
        pool->gravity = gravity;
    } else {
        pool->gravity_on = 0;
        __asm__ volatile("" : : : "$f0");
        zero = 0.0f;
    }

    /* Allow the COP1 zero transfer to complete before the drag comparison. */
    __asm__ volatile("nop");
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
