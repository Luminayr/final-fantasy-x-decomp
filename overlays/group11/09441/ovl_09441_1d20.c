#include "scene.h"

static inline void copy_vec(void *dst, void *src) {
    __asm__ volatile("lq       $7, 0(%1)\n"
                     "sq       $7, 0(%0)"
                     :
                     : "r"(dst), "r"(src)
                     : "$7", "memory");
}

/* DEBT(FAKE): This copy loads the center into $7 before preparing the stack destination. */
#define copy_vec_r(dst, src) do { \
    __asm__ volatile("lq $7, 0(%0)" : : "r"(src) : "$7", "memory"); \
    __asm__ volatile("sq $7, 0(%0)" : : "r"(dst) : "memory"); \
} while (0)

extern void func_01B03458(s32, float *);

void func_01B01D20(void) {
    float v0[4];
    float v1[4];
    float v2[4];
    SceneWork *s = D_01B093A8;
    /* DEBT(REG): Keep the center address across both vector copies. */
    register float *center __asm__("$20") = s->center;

    copy_vec(s->objects[0].trans.f, center);
    v1[0] = 0.0f;
    v1[1] = s->targetYaw;
    v1[2] = 0.0f;
    v1[3] = 0.0f;
    v2[0] = 0.0f;
    v2[1] = 0.0f;
    v2[2] = 130.0f;
    v2[3] = 1.0f;
    func_01B06A80(v1, s->objects[0].trans.f, v2);

    s->objects[0].on_tick = 0;
    copy_vec(s->destination, s->objects[0].trans.f);
    {
        /* DEBT(REG): Load the duration in $3 before copying the center. */
        register s32 c120 __asm__("$3") = 120;
        s->moveFrames = c120;
    }
    copy_vec_r(v0, center);
    v2[2] = 105.0f;
    v2[3] = 1.0f;
    {
        /* DEBT(REG): Prepare the output vector in $5 before zeroing the offset. */
        register float *a1 __asm__("$5") = v0;
        v2[0] = 0.0f;
        v2[1] = 0.0f;
        func_01B06A80(v1, a1, v2);
    }
    func_01B03458(-1, v0);
}
