#include "animated_particle.h"

void *func_01B06530(ParticleAnimation *, ShapeDrawParams *, void *, float);
void func_01B06720(AnimatedParticle *, ShapeAnimation *);
void func_01B06780(AnimatedParticle *);
int func_01B067B0(AnimatedParticle *);

void func_01B06990(AnimatedParticle *p, float alpha)
{
    p->anim.alpha = alpha;
}

void func_01B06998(AnimatedParticlePool *p, AnimatedParticle *items, int n)
{
    int i;
    func_002EF0D0(p, 0, sizeof(*p));
    p->count = n;
    p->items = items;
    p->gravity_on = 0;
    p->drag_on = 0;
    p->matrix_on = 0;
    for (i = 0; i < n; i++, items++) {
        func_01B06780(items);
    }
}

void func_01B06A10(AnimatedParticlePool *p)
{
    int i;
    AnimatedParticle *q;
    q = p->items;
    for (i = 0; i < p->count; i++, q++) {
        if (q->active != 0) {
            if (func_01B067B0(q)==0) {
                func_01B06780(q);
            } else {
                ApplyParticleForces(p, q);
            }
        }
    }
}

AnimatedParticle *func_01B06B48(AnimatedParticlePool *p, ShapeAnimation *a)
{
    int i;
    AnimatedParticle *q = p->items;
    for (i = 0; i < p->count; i++, q++) {
        if (q->active == 0) {
            func_01B06720(q, a);
            return q;
        }
    }
    return 0;
}

void *func_01B06BA8(AnimatedParticlePool *p, ShapeDrawParams *draw, void *packet, float depth)
{
    int i;
    AnimatedParticle *q = p->items;
    for (i = 0; i < p->count; i++, q++) {
        if (q->active != 0) {
            UpdateParticlePosition(p, q);
            packet = func_01B06530(&q->anim, draw, packet, depth);
        }
    }
    return packet;
}

void func_01B06C80(AnimatedParticlePool *p, float *matrix, float gravity, float drag)
{
    if (gravity != 0.0f) {
        p->gravity_on = 1;
        p->gravity = gravity;
    } else {
        p->gravity_on = 0;
    }
    if (drag != 0.0f) {
        p->drag_on = 1;
        p->drag = drag;
    } else {
        p->drag_on = 0;
    }
    if (matrix != 0) {
        p->matrix_on = 1;
        func_002DD0C0(p->matrix, matrix);
    } else {
        p->matrix_on = 0;
    }
}

int func_01B06CE8(AnimatedParticlePool *p)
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
