#include "animated_particle.h"

void func_01B034A8(ParticleAnimation *, ShapeAnimation *);

void func_01B03720(AnimatedParticle *p, ShapeAnimation *a)
{
    p->active = 1;
    p->remaining = 60;
    func_01B034A8(&p->anim, a);
    ResetParticleMotion(p);
}

void func_01B03780(AnimatedParticle *p)
{
    func_002EF0D0(p, 0, sizeof(*p));
    p->active = 0;
}
