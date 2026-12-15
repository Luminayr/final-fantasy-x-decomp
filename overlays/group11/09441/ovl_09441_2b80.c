#include "scene.h"

static inline void copy_vec(void *dst, void *src) {
    __asm__ volatile("lq       $7, 0(%1)\n"
                     "sq       $7, 0(%0)"
                     :
                     : "r"(dst), "r"(src)
                     : "$7", "memory");
}

extern void func_01B061E8(P8PObj *);

void func_01B02B80(void) {
    SceneWork *s = D_01B093A8;
    P8PObj *obj;
    ColorTrack *p;
    /* DEBT(REG): Keep the shared scale in $f20 across the two object initializers. */
    register float c04 __asm__("$f20") = 0.04f;

    func_01B060B8(&D_01B092E0, &s->objects[0]);

    obj = &s->objects[1];
    func_01B05C48(&D_01B092E0, obj, c04, 1, 0, 0, 0);
    copy_vec(s->objects[1].trans.f, s->center);
    obj->rot.v.y = s->targetYaw;
    *(obj->trans.f + 1) -= 0.5f;

    obj = &s->objects[3];
    func_01B05C48(&D_01B092E0, obj, c04, 3, 0, 0, func_01B061E8);
    copy_vec(s->objects[3].trans.f, s->center);
    obj->rot.v.y = s->targetYaw;
    *(obj->trans.f + 1) -= 0.5f;

    p = &s->colors[0];
    p->start[2] = 0xFF;
    p->start[1] = 0xFF;
    p->start[0] = 0xFF;
    p->start[3] = 0x80;
    p->end[0] = 0xFF;
    p->end[1] = 0xFF;
    p->end[2] = 0xFF;
    p->end[3] = 0;
    p->delay = 0;
    p->blend = 0x48;
    p->fix = 0;
    func_01B08C48(p, 0x1E);
}
