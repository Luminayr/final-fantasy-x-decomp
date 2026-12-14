#include "trail_scene.h"

extern s32 D_01B00958[];
extern float D_01B00968[];

void func_01B02170(TrailFlight *item, s32 mode) {
    func_01B07360(&D_01B0B2D0, &item->moving, D_01B00958[mode], 0, 0, 0, D_01B00968[mode]);
}
