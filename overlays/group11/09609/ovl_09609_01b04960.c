#include "scene.h"
#include "vu0.h"

void func_01B04960(void) {
    FlightScene *work = D_01B0DF78;
    P8PObj *sub = &work->objects[16];
    /* DEBT(REG): Pass the translation address in a0 to the quadword copy. */
    register float *dst __asm__("$4");
    float *src;
    /* DEBT(REG): Keep the high scene offset in v1 across the origin copy. */
    register s32 off __asm__("$3");

    func_01B09F18(&D_01B0DEB0, sub, 0x10, 0, 0, 0, 0.1f);
    dst = sub->trans.f;
    src = work->origin.f;
    __asm__ volatile("lq       $7, 0(%1)\n"
                     "sq       $7, 0(%0)"
                     :
                     : "r"(dst), "r"(src)
                     : "$7", "memory");
    off = 0x8000;
    sub->rot.v.y = *(float *)((u8 *)work + off + (offsetof(FlightScene, yaw) - 0x8000));
}
