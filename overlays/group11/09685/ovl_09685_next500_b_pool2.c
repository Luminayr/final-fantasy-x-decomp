#include "animated_particle.h"

/* Battle-effect overlay 09685: byte-exact C helpers and callbacks. */

void *func_01B02A50(ParticleAnimation *, ShapeDrawParams *, void *, float);
void func_01B02C40(AnimatedParticle *, ShapeAnimation *);
void func_01B02CA0(AnimatedParticle *);
int func_01B02CD0(AnimatedParticle *);

void func_01B02EB0(AnimatedParticle *p, float alpha)
{
    p->anim.alpha = alpha;
}

#define SHARED_FN func_01B02EB8
#define SHARED_S1 func_01B02CA0
#include "shared/func_01B023E0_09250.inc.c"
#undef SHARED_FN
#undef SHARED_S1

#define SHARED_FN func_01B02F30
#define SHARED_S1 func_01B02CD0
#define SHARED_S2 func_01B02CA0
#include "shared/func_01B02458_09250.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2

#define SHARED_FN func_01B03068
#define SHARED_S1 func_01B02C40
#include "shared/func_01B02590_09250.inc.c"
#undef SHARED_FN
#undef SHARED_S1

#define SHARED_FN func_01B030C8
#define SHARED_S1 func_01B02A50
#include "shared/func_01B025F0_09250.inc.c"
#undef SHARED_FN
#undef SHARED_S1

#define SHARED_FN func_01B031A0
#include "shared/func_01B026C8_09250.inc.c"
#undef SHARED_FN

int func_01B03208(AnimatedParticlePool *p)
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
