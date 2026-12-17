#include "animated_particle.h"

void *func_01B1A470(ParticleAnimation *, ShapeDrawParams *, void *, float);
void func_01B1A660(AnimatedParticle *, ShapeAnimation *);
void func_01B1A6C0(AnimatedParticle *);
int func_01B1A6F0(AnimatedParticle *);

void func_01B1A8D0(AnimatedParticle *p, float alpha)
{
    p->anim.alpha = alpha;
}

#define SHARED_FN func_01B1A8D8
#define SHARED_S1 func_01B1A6C0
#include "shared/func_01B023E0_09250.inc.c"
#undef SHARED_FN
#undef SHARED_S1

#define SHARED_FN func_01B1A950
#define SHARED_S1 func_01B1A6F0
#define SHARED_S2 func_01B1A6C0
#include "shared/func_01B02458_09250.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2

#define SHARED_FN func_01B1AA88
#define SHARED_S1 func_01B1A660
#include "shared/func_01B02590_09250.inc.c"
#undef SHARED_FN
#undef SHARED_S1

#define SHARED_FN func_01B1AAE8
#define SHARED_S1 func_01B1A470
#include "shared/func_01B025F0_09250.inc.c"
#undef SHARED_FN
#undef SHARED_S1

#define SHARED_FN func_01B1ABC0
#include "shared/func_01B026C8_09250.inc.c"
#undef SHARED_FN

int func_01B1AC28(AnimatedParticlePool *p)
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
