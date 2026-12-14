#include "sprite_emitter.h"

extern P6NodeVt D_01B04FA8;
extern void func_002DD0B0(void *, void *);

void func_01B07048(SpriteEmitterInit *a0)
{
    P6NodeVt *vt = &D_01B04FA8;
    SpriteEmitter *n = a0->node;
    P6Node *p = a0->parent;

    a0->capacity = sizeof(n->particles) / sizeof(n->particles[0]);
    a0->storage = n->particles;
    a0->stride = sizeof(n->particles[0]);

    P6AttachNode(&n->ring.node, p, vt);

    {
        SpriteEmitter *m = a0->node;
        void *direction = a0->direction;
        m->ring.capacity = a0->capacity;
        m->ring.storage = (u8 *)a0->storage;
        m->ring.stride = a0->stride;
        m->ring.readIndex = 0;
        m->ring.usedCount = 0;
        m->ring.writeIndex = 0;
        func_002DD0B0(n->v40, direction);
    }

    n->age = 0;
    n->cooldown = 0;
}
