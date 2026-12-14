#include "scene.h"

extern s32 D_01B00590[];

extern float func_01B03200(s32);
extern s32 func_001AF358(void);
extern void func_01B03B68(void *);
extern void func_01B00C70(void *);

void func_01B01958(void) {
    float v[4];
    SceneWork *s = D_01B093A8;
    s32 id;
    s32 *p;
    s32 res;
    s32 idx;

    func_01B03328(-1, s->origin, 0);
    s->initialYaw = func_01B03200(-1);
    id = func_001AF358();
    res = -1;
    p = D_01B00590;
    idx = 0;
    while (*p != -1) {
        if (*p == id) {
            res = idx;
            break;
        }
        p++;
        idx++;
    }
    if (res < 0) {
        func_01B03B68(s->center);
    } else {
        func_01B03328(0, s->center, 4);
    }
    s->center[1] = s->origin[1];
    func_01B06978(v, s->origin, s->center);
    {
        /* DEBT(ORDER): Read yaw before initializing the scene counters. */
        float y = *(volatile float *)&v[1];
        /* DEBT(ORDER): Preserve the three state stores before the yaw update. */
        *(volatile s32 *)&s->turnFrames = 0x10;
        *(volatile s32 *)&s->characterKey = -1;
        *(volatile s32 *)&s->ready = 0;
        {
            /* DEBT(REG): Pass the state pointer in $4 while storing the target yaw. */
            register SceneState *q __asm__("$4") = &D_01B09388;
            s->targetYaw = y;
            q->word14 = 1;
            func_01B00C70(q);
        }
    }
}
