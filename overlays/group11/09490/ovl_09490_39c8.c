#include "trail_scene.h"

void func_01B039C8(TrailCommand *arg0) {
    TrailBurst *p = &D_01B0B398->burst;

    if (p->count == p->completed) {
        p->finished = 1;
        arg0->finished = 1;
    }
}
