#include "../frame_particle.h"
#include "../particle_random.h"

extern FrameParticle *func_01B004A8(void);

void func_01B00660(float *base, int n, float k0, float k1)
{
    int c = n - 1;
    FrameParticle *p;
    /* DEBT(REG): Keep the VU result in $f2 for the X coordinate. */
    register float r __asm__("$f2");
    /* DEBT(REG): Keep the VU result in $f2 for the Y coordinate. */
    register float r1 __asm__("$f2");
    /* DEBT(REG): Keep the VU result in $f2 for the Z coordinate. */
    register float r2 __asm__("$f2");
    float r3;
    float b0, b1, b2;
    /* DEBT(REG): Keep the scaled offset in $f1 for the X coordinate. */
    register float ta __asm__("$f1");
    /* DEBT(REG): Keep the scaled offset in $f1 for the Y coordinate. */
    register float tb __asm__("$f1");
    /* DEBT(REG): Keep the scaled offset in $f0 for the Z coordinate. */
    register float tc __asm__("$f0");

    if (n == 0) {
        return;
    }
    do {
        p = func_01B004A8();
        if (p == 0) {
            return;
        }
        PARTICLE_RANDOM_FLOAT(r);
        b0 = base[0];
        /* DEBT(ORDER): Load the base coordinate before scaling the offset. */
        __asm__ volatile("" : "+f"(b0));
        r = r - 0.5f;
        ta = r * k0;
        p->position[0] = b0 + ta;
        PARTICLE_RANDOM_FLOAT(r1);
        b1 = base[1];
        /* DEBT(ORDER): Load the base coordinate before scaling the offset. */
        __asm__ volatile("" : "+f"(b1));
        tb = r1 * k0;
        p->position[1] = b1 - tb;
        PARTICLE_RANDOM_FLOAT(r2);
        b2 = base[2];
        /* DEBT(ORDER): Load the base coordinate before scaling the offset. */
        __asm__ volatile("" : "+f"(b2));
        r2 = r2 - 0.5f;
        tc = r2 * k0;
        p->position[2] = b2 + tc;
        p->position[3] = 1.0f;
        PARTICLE_RANDOM_FLOAT(r3);
        p->scale = (float)(((double)r3 + 1.0) * (double)k1);
        p->timer = 0;
        p->frame = 0;
    } while (--c != -1);
}
