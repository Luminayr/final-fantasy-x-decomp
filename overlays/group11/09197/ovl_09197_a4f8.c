#include "p6_attach.h"

extern P6NodeVt D_01B08C10;

typedef struct {
    P6RingNode *obj;
    u16 n;
    u16 out_n1;
    u16 out_n2;
    u16 pad0A;
    u8 *out_p1;
    u8 *out_p2;
} ArgA588;

void func_01B0A4F8(P6RingInit *a)
{
    P6AttachRing(a, &D_01B08C10);
}

void func_01B0A588(ArgA588 *a)
{
    P6RingNode *o = a->obj;
    u16 n = a->n;
    u16 widx;
    u16 end;

    if (n > o->capacity) {
        a->out_n1 = 0;
        return;
    }

    widx = o->writeIndex;
    /* DEBT(ORDER): Read the write index before loading stride and storage. */
    __asm__("" : "+r"(widx));
    {
        u32 st = o->stride;
        /* DEBT(REG): Keep storage in v1 while computing the first output address. */
        register u8 *bs __asm__("$3") = o->storage;
        a->out_p1 = bs + widx * st;
    }
    end = widx + n;

    if (end <= o->capacity) {
        a->out_n1 = n;
        a->out_n2 = 0;
        if (end == o->capacity) {
            o->writeIndex = 0;
        } else {
            o->writeIndex = end;
        }
    } else {
        u16 tmp1 = o->capacity - widx;
        u16 tmp2 = n - (o->capacity - widx);
        a->out_n1 = tmp1;
        a->out_n2 = tmp2;
        a->out_p2 = o->storage;
        o->writeIndex = end - o->capacity;
    }

    if (o->usedCount < o->capacity) {
        o->usedCount += a->n;
        if (o->usedCount > o->capacity) {
            o->usedCount = o->capacity;
        }
    } else {
        o->readIndex = o->writeIndex;
    }

    {
        u32 r0 = o->readIndex;
        u32 stride2 = o->stride;
        u8 *base2 = o->storage;
        /* DEBT(REG): Pass the truncated read end in a3 to the wrap comparison. */
        register u32 sum16 __asm__("$7");
        /* DEBT(REG): Use a0 for the wrap condition before splitting the segments. */
        register int cmp __asm__("$4");
        /* DEBT(REG): Truncate the index sum in v0 before comparing against capacity. */
        register u16 tmp __asm__("$2");
        o->segments[0] = base2 + r0 * stride2;
        tmp = o->readIndex + o->usedCount;
        sum16 = tmp;
        cmp = ((u16)sum16 > o->capacity);
        if (cmp) {
            o->lengths[0] = o->capacity - o->readIndex;
            o->lengths[1] = o->usedCount - (o->capacity - o->readIndex);
            o->segments[1] = base2;
        } else {
            o->lengths[0] = o->usedCount;
            o->lengths[1] = 0;
            o->segments[1] = o->usedCount * stride2 + base2;
        }
    }
}
