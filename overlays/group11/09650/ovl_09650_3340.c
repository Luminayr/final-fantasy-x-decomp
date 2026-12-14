#include "blur_track.h"
#include "color_track.h"
#include "p8_types.h"

extern u8 *D_01B0A478;
extern void func_01B02A08(P8Task *);
extern void func_01B098B0(ColorTrack *, s32);
extern void func_01B09A20(BlurTrack *, s32);
extern P8Task *func_01B05EA0(P8TaskFn);
extern void func_01B06068(P8Task *);

void func_01B03340(void) {
    u8 *base = D_01B0A478;
    ColorTrack *p = (ColorTrack *)(base + 0x5BE0);
    BlurTrack *arr;
    P8Task *h;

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
    func_01B098B0(p, 0x18);

    arr = (BlurTrack *)(base + 0x5C9C);
    arr->onFinish = 0;
    arr->start = 0x50;
    arr->end = 0x14;
    arr->delay = 0;
    func_01B09A20(arr, 0x5A);

    *(s32 *)(base + 0x6284) = 0xC;
    h = func_01B05EA0(func_01B02A08);
    *(void **)(base + 0x6270) = h;
    func_01B06068(h);
}
