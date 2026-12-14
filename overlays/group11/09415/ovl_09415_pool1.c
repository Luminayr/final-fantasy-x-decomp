#include "animated_particle.h"

void func_01B01D48(ParticleAnimation *, ShapeAnimation *);

void func_01B01FC0(AnimatedParticle *p, ShapeAnimation *a)
{
    p->active = 1;
    p->remaining = 60;
    func_01B01D48(&p->anim, a);
    ResetParticleMotion(p);
}

void func_01B02020(AnimatedParticle *p)
{
    func_002EF0D0(p, 0, sizeof(*p));
    p->active = 0;
}
