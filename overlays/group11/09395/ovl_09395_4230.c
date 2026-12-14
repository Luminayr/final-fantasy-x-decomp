#include "animated_particle.h"

void *func_01B03DB0(ParticleAnimation *, ShapeDrawParams *, void *, float);
void func_01B03FA0(AnimatedParticle *, ShapeAnimation *);
void func_01B04000(AnimatedParticle *);
int func_01B04030(AnimatedParticle *);

void func_01B04230(AnimatedParticle *p, float alpha)
{
    p->anim.alpha = alpha;
}

void func_01B04238(AnimatedParticlePool *p, AnimatedParticle *items, int n)
{
    int i;
    func_002EF0D0(p, 0, sizeof(*p));
    p->count = n;
    p->items = items;
    p->gravity_on = 0;
    p->drag_on = 0;
    p->matrix_on = 0;
    for (i = 0; i < n; i++, items++) {
        func_01B04000(items);
    }
}

void func_01B042B8(AnimatedParticlePool *p)
{
    int i;
    AnimatedParticle *q;
    q = p->items;
    for (i = 0; i < p->count; i++, q++) {
        if (q->active != 0) {
            if (func_01B04030(q) == 0) {
                func_01B04000(q);
            } else {
                ApplyParticleForces(p, q);
            }
        }
    }
}

AnimatedParticle *func_01B04400(AnimatedParticlePool *p, ShapeAnimation *a)
{
    int i;
    AnimatedParticle *q = p->items;
    for (i = 0; i < p->count; i++, q++) {
        if (q->active == 0) {
            func_01B03FA0(q, a);
            return q;
        }
    }
    return 0;
}

void *func_01B04460(AnimatedParticlePool *p, ShapeDrawParams *draw, void *packet, float depth)
{
    int i;
    AnimatedParticle *q = p->items;
    for (i = 0; i < p->count; i++, q++) {
        if (q->active != 0) {
            UpdateParticlePosition(p, q);
            packet = func_01B03DB0(&q->anim, draw, packet, depth);
        }
    }
    return packet;
}
