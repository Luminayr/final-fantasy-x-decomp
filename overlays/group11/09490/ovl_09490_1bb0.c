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

void func_01B01BB0(P8Task *arg0) {
    P9Vec mat[4];
    float pos[4];
    TrailGroup *blk = &D_01B0B398->group;
    SeededTrail *trail;

    if (blk->remaining > 0) {
        if (func_00116068() != 0) {
            blk->remaining--;
        }
    }

    trail = &blk->trail;
    func_01B03E00(pos);

    if (blk->remaining <= 0) {
        if (blk->mode == 0 && trail->steps > 0) {
            if (func_00116068() != 0) {
                trail->steps--;
            }
            __asm__ volatile("lq       $7, 0(%1)\n"
                             "sq       $7, 0(%0)"
                             :
                             : "r"(pos), "r"(blk->lastPosition)
                             : "$7", "memory");
        } else {
            func_01B07080(arg0);
            return;
        }
    } else {
        if (func_00116068() != 0) {
            func_01B01B58(blk->mode, pos);
        }
        __asm__ volatile("lq       $7, 0(%1)\n"
                         "sq       $7, 0(%0)"
                         :
                         : "r"(blk->lastPosition), "r"(pos)
                         : "$7", "memory");
    }

    if (blk->mode == 0) {
        func_002DD128(mat);
        mat[2].z = 0.2f;
        mat[1].y = 0.2f;
        mat[0].x = 0.2f;
        func_01B03F18(trail, mat, pos);
    }
}

void func_01B01CE8(SeededTrail *arg0) {
    func_01B03E98(arg0, *func_01B07948(&D_01B0B2D0, 9));
    arg0->steps = 0x10;
    arg0->spacing = 1.0f;
    arg0->endScale = 0.5f;
    arg0->startColor.rgba[3] = 0x40;
}
