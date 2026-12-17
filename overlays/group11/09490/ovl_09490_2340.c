#include "trail_scene.h"
#include "vu0.h"

void func_01B02340(void) {
    TrailScene *s = D_01B0B398;
    P8PObj *w = &s->objects[17];
    /* DEBT(REG): keep the translation address in a0 for the quadword copy. */
    /* DEBT(REG): use v1 for the high scene offset after the copy. */

    func_01B07360(&D_01B0B2D0, w, 0x11, 0, 0, 0, 0.1f);
    __asm__ volatile("lq       $7, 0(%1)\n"
                     "sq       $7, 0(%0)"
                     :
                     : "r"((&w->trans)), "r"(&s->origin)
                     : "$7", "memory");
    w->rot.v.y = *(float *)((u8 *)s + 0x8000 + (offsetof(TrailScene, yaw) - 0x8000));
}
