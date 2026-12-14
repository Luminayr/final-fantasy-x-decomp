#include "../frame_particle.h"

extern FrameParticle D_01D01BC0[64];

void ovl_09228_0468(void)
{
    int i;

    for (i = 0; i < 64; i++) {
        D_01D01BC0[i].frame = -1;
    }
}
