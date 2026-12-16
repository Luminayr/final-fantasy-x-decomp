#include "common.h"
#include "vu0.h"

static inline void copy_vec(void *dst, void *src) {
    __asm__ volatile("lq       $7, 0(%1)\n"
                     "sq       $7, 0(%0)"
                     :
                     : "r"(dst), "r"(src)
                     : "$7", "memory");
}

extern u8 *D_01B0A480;

extern void func_01B04A20(s32, void *);
extern void func_01B04FA0(s32, void *, void *);
extern void func_01B044E8(s32, s32);

void func_01B03158(void) {
    u8 *s = D_01B0A480;
    u8 *pb90 = s + 0xB90;

    func_01B04A20(2, pb90);
    copy_vec(s + 0xCB0, s + 0xC70);
    copy_vec(s + 0xCC0, s + 0xC80);
    func_01B04FA0(2, pb90, s + 0xCB0);
    func_01B044E8(2, 0);
}
