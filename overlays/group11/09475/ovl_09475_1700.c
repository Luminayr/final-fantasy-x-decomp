#include "triangle_scene.h"

extern s32 D_01B0A05C;
extern s32 D_01B0A03C;

extern void func_01B039A8(s32, void *, s32);
extern float func_01B03880(s32);

void func_01B01700(void) {
    TriangleScene *s = D_01B0A068;
    float y;

    func_01B039A8(-1, s->origin, 0);
    y = func_01B03880(-1);
    s->ready = 0;
    s->yaw = y;
    s->triangleTask = 0;
    s->modelTask = 0;
    D_01B0A03C = 1;
    D_01B0A05C = 1;
}
