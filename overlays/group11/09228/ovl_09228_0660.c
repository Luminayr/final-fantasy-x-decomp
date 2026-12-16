#include "../frame_particle.h"
#include "vu0.h"

extern FrameParticle *func_01B004A8(void);

void func_01B00660(float *base, int n, float k0, float k1)
{
    int c = n - 1;
    FrameParticle *p;
    /* DEBT(REG): Keep the VU random result in $f2 for the X/Y/Z coordinates. */
    register float r __asm__("$f2");
    /* DEBT(REG): Keep the scaled offset in $f1 for the X/Y coordinates. */
    register float t1 __asm__("$f1");
    /* DEBT(REG): Keep the scaled offset in $f0 for the Z coordinate. */
    register float t0 __asm__("$f0");
    float r3;

    if (n == 0) {
        return;
    }
    do {
        p = func_01B004A8();
        if (p == 0) {
            return;
        }
        VU0_RAND_UNIT(r);
        r -= 0.5f;
        t1 = r * k0;
        p->position[0] = base[0] + t1;
        VU0_RAND_UNIT(r);
        t1 = r * k0;
        p->position[1] = base[1] - t1;
        VU0_RAND_UNIT(r);
        r -= 0.5f;
        t0 = r * k0;
        p->position[2] = base[2] + t0;
        p->position[3] = 1.0f;
        VU0_RAND_UNIT(r3);
        p->scale = (float)(((double)r3 + 1.0) * (double)k1);
        p->timer = 0;
        p->frame = 0;
    } while (--c != -1);
}
