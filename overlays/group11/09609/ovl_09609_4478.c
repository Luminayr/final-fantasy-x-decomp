#include "scene.h"
#include "vu0.h"

extern s32 D_01B00B58[];
extern s32 D_01B00B68[];
extern void D_01B0A4D8(P8PObj *);
extern u8 D_01B17DF0;
extern u8 D_01C03DD0;

extern s32 func_01B073A8(s32);
extern void func_01B09608(void *, s32, void *, s32);
extern void func_01B098A8(void *, s32, s32);

void func_01B04478(TrailFlight *item, float *rot, s32 idx) {
    P8PObj *sub = &item->impact;
    void *dst;

    func_01B09F18(&D_01B0DEB0, sub, D_01B00B58[idx], 0, 0, &D_01B0A4D8, 0.2f);
    dst = &sub->trans;
    __asm__ volatile("lq       $7, 0(%1)\n"
                     "sq       $7, 0(%0)"
                     :
                     : "r"(dst), "r"(item->end)
                     : "$7", "memory");
    *sub->rot.f = rot[0];
    *(sub->rot.f + 1) = rot[1];
    sub->param.chr = func_01B073A8(item->target);
    if (item->unk51C == 0) {
        func_01B09608(&D_01C03DD0, D_01B00B68[idx], dst, 0x100);
    }
    func_01B098A8(&D_01B17DF0, 1, 1);
}
