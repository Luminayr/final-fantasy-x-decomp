#include "trail_scene.h"

extern u8 D_01B0B378[];
extern s32 D_01B0B38C;

extern void func_01B03E70(void);
extern float func_01B04960(s32);
extern void func_01B04A88(s32, void *, s32);
extern void func_01B06770(void *, s32);

void func_01B03D78(void) {
    TrailScene *s = D_01B0B398;

    func_01B04A88(-1, s->origin.f, 0);
    s->yaw = func_01B04960(-1);
    s->sequenceState = 0;
    s->sequenceIndex = 0;
    s->sequenceDone = 0;
    D_01B0B38C = 1;
}

void func_01B03DD8(void) {
    func_01B06770(D_01B0B378, 0);
    func_01B03E70();
}
