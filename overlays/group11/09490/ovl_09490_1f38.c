#include "trail_scene.h"
#include "vu0.h"

extern s32 func_00116068(void);
extern void func_002DD128(P9Vec *);

static inline void copy_vec(void *dst, void *src) {
    __asm__ volatile("lq       $7, 0(%1)\n"
                     "sq       $7, 0(%0)"
                     :
                     : "r"(dst), "r"(src)
                     : "$7", "memory");
}

void func_01B01F38(P8Task *arg0) {
    P9Vec mat[4];
    float pos[4];
    TrailFlight *item = arg0->arg.work;
    TrailGroup *blk = &D_01B0B398->group;
    SeededTrail *trail = &item->trail;
    s32 i;

    if (item->remaining > 0) {
        if (func_00116068() != 0) {
            item->remaining--;
        }
    }

    if (item->remaining >= 0) {
        float t = (float)item->remaining / (float)item->duration;
        for (i = 0; i < 3; i++) {
            pos[i] = item->end[i] * (1.0f - t) + item->start[i] * t;
        }
        pos[3] = 1.0f;

        if (func_00116068() != 0) {
            func_01B01B58(blk->mode, pos);
        }
        func_01B04478(item->angles, pos, 0x80);
        __asm__ volatile("lq       $7, 0(%0)\n"
                         "sq       $7, 0(%1)"
                         :
                         : "r"(pos), "r"(item->moving.trans.f)
                         : "$7", "memory");

        if (item->remaining == 0) {
            func_01B01E90(item, item->angles, blk->mode);
            if (blk->mode != 0) {
                func_01B07828(&D_01B0B2D0, &item->moving);
                blk->completed++;
                func_01B07080(arg0);
                return;
            }
            item->remaining--;
        }
    } else {
        if (trail->steps > 0) {
            if (func_00116068() != 0) {
                trail->steps--;
            }
            __asm__ volatile("lq       $7, 0(%1)\n"
                             "sq       $7, 0(%0)"
                             :
                             : "r"(pos), "r"(item->end)
                             : "$7", "memory");
        } else {
            blk->completed++;
            func_01B07080(arg0);
            return;
        }
    }

    if (blk->mode == 0) {
        func_002DD128(mat);
        mat[2].z = 0.2f;
        mat[1].y = 0.2f;
        mat[0].x = 0.2f;
        func_01B03F18(trail, mat, pos);
    }
}
