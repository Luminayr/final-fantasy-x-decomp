#include "animated_particle.h"

void func_01B064A8(ParticleAnimation *, ShapeAnimation *);

void func_01B06720(AnimatedParticle *p, ShapeAnimation *a)
{
    p->active = 1;
    p->remaining = 60;
    func_01B064A8(&p->anim, a);
    ResetParticleMotion(p);
}

void func_01B06780(AnimatedParticle *p)
{
    func_002EF0D0(p, 0, sizeof(*p));
    p->active = 0;
}
