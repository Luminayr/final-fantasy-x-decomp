#include "animated_particle.h"

void *func_01B014A8(ParticleAnimation *, ShapeDrawParams *, void *, float);
void func_01B01698(AnimatedParticle *, ShapeAnimation *);
void func_01B016F8(AnimatedParticle *);
int func_01B01728(AnimatedParticle *);

void func_01B01908(AnimatedParticle *p, float alpha)
{
    p->anim.alpha = alpha;
}

#define SHARED_FN func_01B01910
#define SHARED_S1 func_01B016F8
#include "shared/func_01B023E0_09250.inc.c"
#undef SHARED_FN
#undef SHARED_S1

#define SHARED_FN func_01B01988
#define SHARED_S1 func_01B01728
#define SHARED_S2 func_01B016F8
#include "shared/func_01B02458_09250.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2

#define SHARED_FN func_01B01AC0
#define SHARED_S1 func_01B01698
#include "shared/func_01B02590_09250.inc.c"
#undef SHARED_FN
#undef SHARED_S1

#define SHARED_FN func_01B01B20
#define SHARED_S1 func_01B014A8
#include "shared/func_01B025F0_09250.inc.c"
#undef SHARED_FN
#undef SHARED_S1

#define SHARED_FN func_01B01BF8
#include "shared/func_01B026C8_09250.inc.c"
#undef SHARED_FN

int func_01B01C60(AnimatedParticlePool *p)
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
