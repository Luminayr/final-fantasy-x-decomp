#include "scene.h"

extern s32 D_01B0DF6C;

extern void func_01B020B0(void);
extern float func_01B074D0(s32);
extern void func_01B075F8(s32, float *, s32);

void func_01B06920(void) {
    FlightScene *work = D_01B0DF78;
    float f;

    func_01B075F8(-1, work->origin.f, 0);
    f = func_01B074D0(-1);
    work->done = 0;
    work->state = 0;
    work->next = 0;
    work->yaw = f;
    D_01B0DF6C = 1;
    func_01B020B0();
}
