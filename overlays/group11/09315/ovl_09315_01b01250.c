#include "haze_scene.h"

extern void func_01B021B0(int, int, float *, void *);

void func_01B01250(HazeParticle *particle)
{
    float v[4];

    v[0] = -2000.0f;
    v[1] = 0.0f;
    v[2] = 0.0f;
    v[3] = 1.0f;
    func_01B021B0(-1, 0x18, v, particle->control[0].f);
}
