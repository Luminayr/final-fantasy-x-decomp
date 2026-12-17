#include "animated_particle.h"

void *func_01B03980(ParticleAnimation *, ShapeDrawParams *, void *, float);
void func_01B03B70(AnimatedParticle *, ShapeAnimation *);
void func_01B03BD0(AnimatedParticle *);
int func_01B03C00(AnimatedParticle *);

void func_01B03DE0(AnimatedParticle *p, float alpha)
{
    p->anim.alpha = alpha;
}

#define SHARED_FN func_01B03DE8
#define SHARED_S1 func_01B03BD0
#include "shared/func_01B023E0_09250.inc.c"
#undef SHARED_FN
#undef SHARED_S1

#define SHARED_FN func_01B03E60
#define SHARED_S1 func_01B03C00
#define SHARED_S2 func_01B03BD0
#include "shared/func_01B02458_09250.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2

#define SHARED_FN func_01B03F98
#define SHARED_S1 func_01B03B70
#include "shared/func_01B02590_09250.inc.c"
#undef SHARED_FN
#undef SHARED_S1

#define SHARED_FN func_01B03FF8
#define SHARED_S1 func_01B03980
#include "shared/func_01B025F0_09250.inc.c"
#undef SHARED_FN
#undef SHARED_S1

#define SHARED_FN func_01B040D0
#include "shared/func_01B026C8_09250.inc.c"
#undef SHARED_FN

int func_01B04138(AnimatedParticlePool *p)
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
