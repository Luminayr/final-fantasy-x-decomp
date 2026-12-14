#include "../09688/scene.h"

extern s32 D_01B0DC9C;

extern void func_01B02070(void);
extern float func_01B07200(s32);
extern void func_01B07328(s32, float *, s32);

void func_01B06618(void) {
    Scene9688 *work = D_01B0DCA8;
    float f;

    func_01B07328(-1, work->origin, 0);
    f = func_01B07200(-1);
    work->done = 0;
    work->state = 0;
    work->slot_idx = 0;
    work->heading = f;
    D_01B0DC9C = 1;
    func_01B02070();
}
