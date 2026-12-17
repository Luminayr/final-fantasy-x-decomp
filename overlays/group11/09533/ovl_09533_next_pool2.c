#include "animated_particle.h"

void *func_01B02CE8(ParticleAnimation *, ShapeDrawParams *, void *, float);
void func_01B02ED8(AnimatedParticle *, ShapeAnimation *);
void func_01B02F38(AnimatedParticle *);
int func_01B02F68(AnimatedParticle *);

void func_01B03148(AnimatedParticle *p, float alpha)
{
    p->anim.alpha = alpha;
}

#define SHARED_FN func_01B03150
#define SHARED_S1 func_01B02F38
#include "shared/func_01B023E0_09250.inc.c"
#undef SHARED_FN
#undef SHARED_S1

#define SHARED_FN func_01B031C8
#define SHARED_S1 func_01B02F68
#define SHARED_S2 func_01B02F38
#include "shared/func_01B02458_09250.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2

#define SHARED_FN func_01B03300
#define SHARED_S1 func_01B02ED8
#include "shared/func_01B02590_09250.inc.c"
#undef SHARED_FN
#undef SHARED_S1

#define SHARED_FN func_01B03360
#define SHARED_S1 func_01B02CE8
#include "shared/func_01B025F0_09250.inc.c"
#undef SHARED_FN
#undef SHARED_S1

#define SHARED_FN func_01B03438
#include "shared/func_01B026C8_09250.inc.c"
#undef SHARED_FN

int func_01B034A0(AnimatedParticlePool *p)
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
