#include "trail_scene.h"

extern void func_01B03E00(float *);

void func_01B03500(void) {
    TrailScene *work = D_01B0B398;
    P8PObj *sub = &work->objects[2];

    func_01B07360(&D_01B0B2D0, sub, 2, 0, 0, 0, 0.1f);
    func_01B03E00(sub->trans.f);
    sub->rot.v.x = 0.031415928f;
    sub->rot.v.y = work->yaw;
    sub->offset.v.y = 4.0f;
}
