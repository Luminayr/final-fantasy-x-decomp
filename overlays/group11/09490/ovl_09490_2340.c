#include "trail_scene.h"
#include "vu0.h"

void func_01B02340(void) {
    TrailScene *s = D_01B0B398;
    P8PObj *w = &s->objects[17];
    /* DEBT(REG): keep the translation address in a0 for the quadword copy. */
    register P8Vec *dst __asm__("$4");
    /* DEBT(REG): use v1 for the high scene offset after the copy. */
    register u32 off __asm__("$3");

    func_01B07360(&D_01B0B2D0, w, 0x11, 0, 0, 0, 0.1f);
    dst = &w->trans;
    MMI_COPY_LQ_A3(dst, &s->origin);
    MMI_COPY_SQ_A3(dst);
    /* DEBT(FAKE): form the 0x8000 base here to reach scene yaw at 0xEC00. */
    __asm__("ori %0, $0, 0x8000" : "=r"(off));
    w->rot.v.y = *(float *)((u8 *)s + off + 0x6C00);
}
