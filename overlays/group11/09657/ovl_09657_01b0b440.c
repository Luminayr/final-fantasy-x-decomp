#include "controller.h"

typedef struct {
    void *object;
    union { void (*callback)(ControllerTask *); SceneController *controller; } arg;
    SceneController *work;
} Msg3_09657;

extern u8 D_01B00CD0[];
extern void func_01B19FF0(void *);
extern void func_01B1A3F8(void *);

void func_01B0B440(SceneController *o)
{
    Msg3_09657 m;
    m.object = o;
    m.arg.callback = func_01B0AA28;
    m.work = o;
    func_01B19FF0(&m);
    m.object = D_01B00CD0;
    m.arg.controller = o;
    func_01B1A3F8(&m);
    o->totalFrames = 0;
    o->state = 410;
}
