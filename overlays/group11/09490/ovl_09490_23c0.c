#include "trail_scene.h"

extern s32 D_01B00A30[];

extern void func_01B046A8(P8PObj *);

void func_01B023C0(TrailCommand *arg0) {
    TrailScene *s = D_01B0B398;
    TrailVolley *sub = &s->volley;
    s32 id = arg0->mode;
    s32 idx;
    P8PObj *w;

    sub->mode = id;
    idx = D_01B00A30[id];
    w = &s->objects[idx];
    func_01B07360(&D_01B0B2D0, w, idx, 0, 0, 0, 0.12f);
    sub->source = w;
    w->on_tick = func_01B046A8;
    *(w->rot.f + 1) = s->yaw;
}
