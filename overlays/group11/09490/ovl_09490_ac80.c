#include "trail_scene.h"

extern s32 D_01B10474;
extern s32 D_01B10478;
extern s32 D_01B1047C;

P8Task *func_01B0AC80(AnimatedParticleSlot *slots, s32 count) {
    s32 i;
    P8Task *task;

    D_01B10470 = slots;
    for (i = 0; i < count; i++) {
        slots->active = 0;
        slots++;
    }
    D_01B10474 = 0;
    D_01B10478 = count;
    D_01B1047C = 0;
    task = func_01B07000(func_01B0ADC8);
    func_01B071C8(task);
    return task;
}
