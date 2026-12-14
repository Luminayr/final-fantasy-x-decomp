#include "p6_overlay.h"

/* F2 TU rank 54: P6PartObj control messages. Compiled with -O0. */

typedef struct P6PartColArg {
    P6PartObj *obj;
    P6Vec *v;               /* 0x04 */
    u16 time;               /* 0x08 */
} P6PartColArg;

void func_01B0AB00(register P6PartControl *a)
{
    P6PartObj *obj = a->obj;

    obj->delay = a->val;
}

void func_01B0AB38(register P6PartControl *a)
{
    P6PartObj *obj = a->obj;

    if (a->val) {
        obj->flags &= ~2;
    } else {
        obj->flags |= 2;
    }
}

void func_01B0ABA8(register P6PartColArg *a)
{
    P6PartObj *obj = a->obj;
    float k = 1.0f / 4096.0f;

    obj->startColor.x = obj->particle.scale[0] * k;
    obj->startColor.y = obj->particle.scale[1] * k;
    obj->startColor.z = obj->particle.scale[2] * k;
    obj->startColor.w = obj->particle.scale[3] * k;
    func_002DD0B0(&obj->targetColor, a->v);
    obj->remaining = obj->duration = a->time;
    obj->flags |= 1;
}
