#include "v6_runtime.h"

extern OvlR6Obj *D_0054D5EC;

/* 0x01B00658 */
void func_01B00658(void)
{
    OvlR6Obj *o = D_0054D5EC;
    int mask = *(volatile u32 *)0x10000000 & 0xFFFF; /* volatile: EE T0_COUNT (HW MMIO) */
    int w58;

    if (o->w58 != 0) {
        o->w54 = o->w58;
    } else {
        o->w54 = D_003F3944;
    }
    func_001A9EE0(D_004F3FD0);
    func_001AACA0(D_004F4010);
    func_00294CD8(1, 1);
    func_002AC750(1);
    w58 = o->w58;
    if (w58 == 0) {
        D_003F3944 = o->w54;
    }
    if (D_007649A0 != 0) {
        D_00551CA0 = *(volatile u32 *)0x10000000 - mask; /* volatile: EE T0_COUNT (HW MMIO) */
        if (o->heapBuffer != 0) {
            func_206C3F8(o->w54 - w58, o->wB0, 1);
            func_206C3F8(func_00293CD8(o->pA8), o->wAC, 2);
        }
    }
}

/* 0x01B00758 */
void func_01B00758(void)
{
}
