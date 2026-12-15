#include "trail_scene.h"
#include "vu0.h"

extern s32 func_00116068(void);
extern s32 func_001ACEA0(void);
extern float func_002B3DB0(float);
extern void func_01B02CD0(P8Task *);
extern void func_01B03080(P8PObj *);
extern void func_01B080C8(void *, void *, void *);
extern void func_01B081D0(void *, void *, void *);
extern float func_01B08270(void *, void *);

void func_01B030C8(P9Vm *arg0) {
    P8Vec v0;
    P9Vec v1;
    P9Vec v2;
    TrailScene *s;
    BounceGroup *sub;
    BounceFlight *obj;
    P9Vec *destinationPtr;
    /* DEBT(REG): preserve the position pointer in s3 across vector calls. */
    register P9Vec *positionPtr __asm__("$19");
    P8Task *task;

    s = D_01B0B398;
    sub = &s->bounce;

    if (sub->delay > 0) {
        if (func_00116068() != 0) {
            sub->delay--;
        }
        return;
    }

    if (sub->mode == 0) {
        __asm__ volatile("lq       $7, 0(%1)\n"
                         "sq       $7, 0(%0)"
                         :
                         : "r"(&v0), "r"(&s->origin)
                         : "$7", "memory");
    } else {
        func_01B03E00(v0.f);
    }

    v1.x = 0.0f;
    obj = &sub->items[sub->next];
    v1.y = s->yaw;
    v1.z = 0.0f;
    v1.w = 0.0f;
    v2.x = 0.0f;
    v2.y = 0.0f;
    v2.z = 0.0f;
    v2.w = 1.0f;

    if (sub->mode == 0) {
        v2.x = func_002B3DB0(5.0f);
        v2.y = func_002B3DB0(2.0f) + -16.0f;
        func_01B081D0(&v1, &v0, &v2);
    }

    positionPtr = &obj->position;
    __asm__ volatile("lq       $7, 0(%1)\n"
                     "sq       $7, 0(%0)"
                     :
                     : "r"(positionPtr), "r"(&v0)
                     : "$7", "memory");

    destinationPtr = &obj->motion.destination;
    func_01B04A88(0, &destinationPtr->x, 4);
    if (sub->mode == 0) {
        obj->motion.destination.x += func_002B3DB0(4.0f);
        obj->motion.destination.y += func_002B3DB0(4.0f);
        obj->motion.destination.z += func_002B3DB0(4.0f);
    }

    func_01B080C8(&obj->angles, positionPtr, destinationPtr);
    obj->remaining = (s32)(func_01B08270(positionPtr, destinationPtr) / 6.0f);
    if (obj->remaining < 0) {
        obj->remaining = 1;
    }
    obj->duration = obj->remaining;
    obj->target = 0;

    task = func_01B07000(func_01B02CD0);
    task->arg.work = obj;
    func_01B071C8(task);

    sub->delay = (func_001ACEA0() % 8) + 4;
    sub->next++;
    if (sub->next >= sub->count) {
        P8PObj *w = &s->objects[16];
        w->on_tick = func_01B03080;
        w->param.countdown = 0x3C;
        arg0->state = P9_RUNNING;
    }
}
