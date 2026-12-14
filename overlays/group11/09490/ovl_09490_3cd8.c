#include "trail_scene.h"

extern void func_0010D380(struct Chr *, s32, s32);
extern void func_0010D3A8(struct Chr *, s32, s32);
extern void func_002A7308(void *buffer, struct Chr *chr, s32 mode, s32 work);
extern struct Chr *func_01B04908(s32, s32);

struct Chr *func_01B03CD8(void) {
    return func_01B04908(-1, 0);
}

void func_01B03CF8(void) {
    struct Chr *ch = func_01B03CD8();

    func_0010D380(ch, -1, 0x3C00);
    func_0010D3A8(ch, -1, 0x2EE0);
    func_002A7308(D_01B0B39C, ch, 1, 0);
    func_0010D380(ch, -1, -1);
    func_0010D3A8(ch, -1, -1);
}
