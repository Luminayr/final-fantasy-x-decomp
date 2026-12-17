#include "animated_particle.h"

/* Battle-effect overlay 09713: byte-exact C helpers and callbacks. */

void *func_01B02918(ParticleAnimation *, ShapeDrawParams *, void *, float);
void func_01B02B08(AnimatedParticle *, ShapeAnimation *);
void func_01B02B68(AnimatedParticle *);
int func_01B02B98(AnimatedParticle *);

void func_01B02D78(AnimatedParticle *p, float alpha)
{
    p->anim.alpha = alpha;
}

#define SHARED_FN func_01B02D80
#define SHARED_S1 func_01B02B68
#include "shared/func_01B023E0_09250.inc.c"
#undef SHARED_FN
#undef SHARED_S1

#define SHARED_FN func_01B02DF8
#define SHARED_S1 func_01B02B98
#define SHARED_S2 func_01B02B68
#include "shared/func_01B02458_09250.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2

#define SHARED_FN func_01B02F30
#define SHARED_S1 func_01B02B08
#include "shared/func_01B02590_09250.inc.c"
#undef SHARED_FN
#undef SHARED_S1

#define SHARED_FN func_01B02F90
#define SHARED_S1 func_01B02918
#include "shared/func_01B025F0_09250.inc.c"
#undef SHARED_FN
#undef SHARED_S1

#define SHARED_FN func_01B03068
#include "shared/func_01B026C8_09250.inc.c"
#undef SHARED_FN

int func_01B030D0(AnimatedParticlePool *p)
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
