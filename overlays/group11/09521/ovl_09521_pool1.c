#include "animated_particle.h"

void func_01B1A3E8(ParticleAnimation *, ShapeAnimation *);

void func_01B1A660(AnimatedParticle *p, ShapeAnimation *a)
{
    p->active = 1;
    p->remaining = 60;
    func_01B1A3E8(&p->anim, a);
    ResetParticleMotion(p);
}

void func_01B1A6C0(AnimatedParticle *p)
{
    func_002EF0D0(p, 0, sizeof(*p));
    p->active = 0;
}
