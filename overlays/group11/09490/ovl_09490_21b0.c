#include "trail_scene.h"
#include "vu0.h"

extern s32 D_01B00D2C;
extern void D_01B01F38(P8Task *);

extern void func_01B080C8(void *, float *, float *);
extern float func_01B08270(float *, float *);

void func_01B021B0(void) {
    float pos[4];
    TrailGroup *blk = &D_01B0B398->group;
    TrailFlight *item = blk->items;
    s32 count = D_01B00D2C;
    s32 i;

    func_01B03E00(pos);

    for (i = 0; i < count; i++, item++) {
        P8Task *task;
        __asm__ volatile("lq       $7, 0(%1)\n"
                         "sq       $7, 0(%0)"
                         :
                         : "r"(item->start), "r"(pos)
                         : "$7", "memory");
        func_01B04A88(i, item->end, 4);
        func_01B080C8(item->angles, item->start, item->end);
        item->remaining = (s32)(func_01B08270(item->start, item->end) / 6.0f);
        if (item->remaining < 0) {
            item->remaining = 1;
        }
        item->duration = item->remaining;
        {
            s32 kind = blk->mode;
            if (kind == 0) {
                func_01B01CE8(&item->trail);
            } else {
                func_01B02170(item, kind);
                __asm__ volatile("lq       $7, 0(%1)\n"
                                 "sq       $7, 0(%0)"
                                 :
                                 : "r"(item->moving.rot.f), "r"(item->angles)
                                 : "$7", "memory");
            }
        }
        item->target = i;
        task = func_01B07000(D_01B01F38);
        task->arg.work = item;
        func_01B071C8(task);
    }

    blk->count = count;
    blk->completed = 0;
    func_01B03E48();
}
