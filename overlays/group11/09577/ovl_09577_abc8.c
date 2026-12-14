#include "p6_attach.h"

extern P6NodeVt D_01B05AC0;

typedef struct {
    P6RingNode ring;
    P6Node *src;        /* 0x38 */
} RingObj2;

typedef struct {
    RingObj2 *obj;      /* 0x00 */
    P6Node *parent;     /* 0x04 */
    u8 *buf;            /* 0x08 */
    u16 cap;            /* 0x0C */
    u16 stride;         /* 0x0E */
    P6Node *src;        /* 0x10 */
} ArgABC8;

void func_01B0ABC8(ArgABC8 *a)
{
    P6AttachNode(&a->obj->ring.node, a->parent, &D_01B05AC0);
    a->obj->ring.capacity = a->cap;
    a->obj->src = a->src;
    a->obj->ring.storage = a->buf;
    a->obj->ring.stride = a->stride;
    a->obj->ring.readIndex = 0;
    a->obj->ring.usedCount = 0;
    /* DEBT(ORDER): Clear the write index after the used count. */
    __asm__ volatile("");
    a->obj->ring.writeIndex = 0;
}
