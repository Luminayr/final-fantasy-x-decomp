#include "animated_particle.h"

void *func_01B06530(ParticleAnimation *, ShapeDrawParams *, void *, float);
void func_01B06720(AnimatedParticle *, ShapeAnimation *);
void func_01B06780(AnimatedParticle *);
int func_01B067B0(AnimatedParticle *);

void func_01B06990(AnimatedParticle *p, float alpha)
{
    p->anim.alpha = alpha;
}

#define SHARED_FN func_01B06998
#define SHARED_S1 func_01B06780
#include "shared/func_01B023E0_09250.inc.c"
#undef SHARED_FN
#undef SHARED_S1

#define SHARED_FN func_01B06A10
#define SHARED_S1 func_01B067B0
#define SHARED_S2 func_01B06780
#include "shared/func_01B02458_09250.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2

#define SHARED_FN func_01B06B48
#define SHARED_S1 func_01B06720
#include "shared/func_01B02590_09250.inc.c"
#undef SHARED_FN
#undef SHARED_S1

#define SHARED_FN func_01B06BA8
#define SHARED_S1 func_01B06530
#include "shared/func_01B025F0_09250.inc.c"
#undef SHARED_FN
#undef SHARED_S1

#define SHARED_FN func_01B06C80
#include "shared/func_01B026C8_09250.inc.c"
#undef SHARED_FN

int func_01B06CE8(AnimatedParticlePool *p)
{
    int i;
    int n = 0;
    AnimatedParticle *q = p->items;
    for (i = 0; i < p->count; i++, q++) {
        if (q->active != 0) {
            n++;
        }
    }
    return n;
}
