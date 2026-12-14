#include "scene.h"

void func_01B02CC8(void) {
    SceneWork *s = D_01B093A8;
    ColorTrack *p = &s->colors[1];

    p->end[2] = 0xFF;
    p->end[1] = 0xFF;
    p->end[0] = 0xFF;
    p->end[3] = 0x80;
    p->opacity = 0x48;
    p->start[3] = 0;
    p->start[2] = 0;
    p->start[1] = 0;
    p->start[0] = 0;
    p->flags = 0;
    p->step = 0;
    func_01B08C48(p, 0x1E);
    p->mode = 1;

    p = &s->colors[2];
    p->start[2] = 0xFF;
    p->start[1] = 0xFF;
    p->start[0] = 0xFF;
    p->start[3] = 0x80;
    p->opacity = 0x48;
    p->end[3] = 0;
    p->end[2] = 0;
    p->end[1] = 0;
    p->end[0] = 0;
    p->step = 0;
    p->flags = 0x1F;
    func_01B08C48(p, 0x3C);
}
