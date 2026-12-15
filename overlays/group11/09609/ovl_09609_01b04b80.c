#include "scene.h"
#include "vu0.h"

extern void func_01B04A88(TrailFlight *, float *, s32);
extern void func_01B06FA8(float *, float *, s32);

void func_01B04B80(P8Task *task) {
    float pos[4];
    TrailFlight *item = task->arg.work;
    TrailVolley *blk = &D_01B0DF78->volley;
    /* DEBT(REG): Keep the angle vector in s2 across interpolation and impact calls. */
    register float *p280 __asm__("$18");
    float t;
    float u;
    s32 i;

    if (item->remaining > 0) {
        item->remaining--;
    }
    t = (float)item->remaining / (float)item->duration;
    u = 1.0f - t;
    p280 = item->angles;
    for (i = 0; i < 3; i++) {
        pos[i] = item->end[i] * u + item->start[i] * t;
    }
    pos[3] = 1.0f;
    func_01B06FA8(p280, pos, 0x80);
    __asm__ volatile("lq       $7, 0(%1)\n"
                     "sq       $7, 0(%0)"
                     :
                     : "r"(item->moving.trans.f), "r"(pos)
                     : "$7", "memory");
    if (item->remaining <= 0) {
        func_01B04A88(item, p280, blk->mode);
        func_01B0A388(&D_01B0DEB0, &item->moving);
        blk->completed++;
        func_01B09C38(task);
    }
}
