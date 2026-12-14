#include "scene.h"

extern void func_01B069F0(void);

void func_01B058A0(void) {
    FlightScene *work = D_01B0DF78;
    BounceGroup *blk = &work->bounce;
    s32 cnt;

    if (blk->mode == 1) {
        func_01B069F0();
    }
    blk->delay = 0;
    blk->next = 0;
    cnt = work->current->count;
    blk->completed = 0;
    blk->count = cnt;
}
