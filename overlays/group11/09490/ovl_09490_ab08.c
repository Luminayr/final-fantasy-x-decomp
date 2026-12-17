#include "trail_scene.h"

extern int func_00116068(void);
extern void *func_002B2F30(u8 *p, u32 col, u8 a2, u8 a3);

void func_01B0AB08(P8Task *task) {
    TrailFlash *fade = task->arg.work;

    if (fade->delay > 0) {
        if (func_00116068() != 0) {
            fade->delay--;
        }
        return;
    }

    if (fade->remaining == 0) {
        if (fade->hold == 0) {
            func_01B07080(task);
            return;
        }
        if (func_00116068() != 0) {
            fade->hold--;
        }
    } else {
        if (func_00116068() != 0) {
            fade->remaining--;
        }
    }

    {
        ShapeColor col;
        u8 *rgba = col.rgba;

        rgba[0] = (fade->startColor.rgba[0] * fade->remaining + fade->endColor.rgba[0] * (fade->duration - fade->remaining)) / fade->duration;
        rgba[1] = (fade->startColor.rgba[1] * fade->remaining + fade->endColor.rgba[1] * (fade->duration - fade->remaining)) / fade->duration;
        rgba[2] = (fade->startColor.rgba[2] * fade->remaining + fade->endColor.rgba[2] * (fade->duration - fade->remaining)) / fade->duration;
        rgba[3] = (fade->startColor.rgba[3] * fade->remaining + fade->endColor.rgba[3] * (fade->duration - fade->remaining)) / fade->duration;
        func_002B2F30((u8 *)fade, col.packed, fade->drawArgs[0], fade->drawArgs[1]);
    }
}
