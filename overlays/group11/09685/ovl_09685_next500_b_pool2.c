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

void func_01B02EB8(AnimatedParticlePool *p, AnimatedParticle *items, int n)
{
    int i;
    func_002EF0D0(p, 0, sizeof(*p));
    p->count = n;
    p->items = items;
    p->gravity_on = 0;
    p->drag_on = 0;
    p->matrix_on = 0;
    for (i = 0; i < n; i++, items++) {
        func_01B02CA0(items);
    }
}

void func_01B02F30(AnimatedParticlePool *p)
{
    int i;
    AnimatedParticle *q;
    q = p->items;
    for (i = 0; i < p->count; i++, q++) {
        if (q->active != 0) {
            if (func_01B02CD0(q)==0) {
                func_01B02CA0(q);
            } else {
                ApplyParticleForces(p, q);
            }
        }
    }
}

AnimatedParticle *func_01B03068(AnimatedParticlePool *p, ShapeAnimation *a)
{
    int i;
    AnimatedParticle *q = p->items;
    for (i = 0; i < p->count; i++, q++) {
        if (q->active == 0) {
            func_01B02C40(q, a);
            return q;
        }
    }
    return 0;
}

void *func_01B030C8(AnimatedParticlePool *p, ShapeDrawParams *draw, void *packet, float depth)
{
    int i;
    AnimatedParticle *q = p->items;
    for (i = 0; i < p->count; i++, q++) {
        if (q->active != 0) {
            UpdateParticlePosition(p, q);
            packet = func_01B02A50(&q->anim, draw, packet, depth);
        }
    }
    return packet;
}

void func_01B031A0(AnimatedParticlePool *p, float *matrix, float gravity, float drag)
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
