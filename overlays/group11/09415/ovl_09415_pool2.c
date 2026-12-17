#include "animated_particle.h"

void *func_01B01DD0(ParticleAnimation *, ShapeDrawParams *, void *, float);
void func_01B01FC0(AnimatedParticle *, ShapeAnimation *);
void func_01B02020(AnimatedParticle *);
int func_01B02050(AnimatedParticle *);

void func_01B02230(AnimatedParticle *p, float alpha)
{
    p->anim.alpha = alpha;
}

#define SHARED_FN func_01B02238
#define SHARED_S1 func_01B02020
#include "shared/func_01B023E0_09250.inc.c"
#undef SHARED_FN
#undef SHARED_S1

#define SHARED_FN func_01B022B0
#define SHARED_S1 func_01B02050
#define SHARED_S2 func_01B02020
#include "shared/func_01B02458_09250.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2

#define SHARED_FN func_01B023E8
#define SHARED_S1 func_01B01FC0
#include "shared/func_01B02590_09250.inc.c"
#undef SHARED_FN
#undef SHARED_S1

#define SHARED_FN func_01B02448
#define SHARED_S1 func_01B01DD0
#include "shared/func_01B025F0_09250.inc.c"
#undef SHARED_FN
#undef SHARED_S1

#define SHARED_FN func_01B02520
#include "shared/func_01B026C8_09250.inc.c"
#undef SHARED_FN

int func_01B02588(AnimatedParticlePool *p)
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
