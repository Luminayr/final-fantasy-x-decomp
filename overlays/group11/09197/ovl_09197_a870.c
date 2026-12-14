#include "anchor_emitter.h"

extern P6NodeVt D_01B08C30;

void func_01B0A870(AnchorEmitterInit *a)
{
    AnchorEmitterInit *ap = a;
    P6NodeVt *vt = &D_01B08C30;
    AnchorEmitter *o = ap->object;
    u16 maxParticles = sizeof(o->particles) / sizeof(o->particles[0]);
    P6Node *p = ap->parent;
    u16 particleSize = sizeof(o->particles[0]);

    ap->storage = o->particles;
    ap->capacity = maxParticles;
    ap->stride = particleSize;

    P6AttachNode(&o->ring.node, p, vt);

    {
        P6RingNode *ring = &ap->object->ring;
        u16 capacity = ap->capacity;
        SpriteAnchor *transform = ap->transform;
        /* DEBT(REG): Hold the storage pointer in a0 until stride and origin are loaded. */
        register SpriteParticle *storage __asm__("$4");
        u16 stride;
        /* DEBT(REG): Keep the origin in a1 across the ring stores. */
        register SpriteOrigin *origin __asm__("$5");
        /* DEBT(ORDER): Load the transform before publishing capacity. */
        __asm__ volatile("" : "+r"(transform));
        ring->capacity = capacity;
        storage = ap->storage;
        /* DEBT(ORDER): Load storage before the stride and origin. */
        __asm__ volatile("" : "+r"(storage));
        stride = ap->stride;
        origin = ap->origin;
        ring->storage = (u8 *)storage;
        ring->stride = stride;
        ring->writeIndex = 0;
        /* DEBT(ORDER): Reset the write index before storing the anchors. */
        __asm__ volatile("");
        o->origin = origin;
        o->transform = transform;
        o->age = 0.0f;
        ring->readIndex = 0;
        /* DEBT(ORDER): Reset the read index before the count. */
        __asm__ volatile("");
        ring->usedCount = 0;
    }
}
