#include "trail_flight.h"
#include "vu0.h"

extern P8PppMgr D_01B0B2D0;
extern TrailScene *D_01B0B398;

extern s32 func_00116068(void);
extern void func_002DD128(float *);
extern void func_01B01B58(s32, float *);
extern void func_01B03E00(float *);
extern void func_01B03E98(SeededTrail *, ShapeAnimation *);
extern void func_01B03F18(SeededTrail *, float *, float *);
extern void func_01B07080(P8Task *);
extern ShapeAnimation **func_01B07948(P8PppMgr *, s32);

static inline void copy_vec(void *dst, void *src) {
    MMI_COPY_LQ_A3(dst, src);
    MMI_COPY_SQ_A3(dst);
}

void func_01B01BB0(P8Task *arg0) {
    float mat[16];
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
            MMI_COPY_LQ_A3(pos, blk->lastPosition);
            MMI_COPY_SQ_A3(pos);
        } else {
            func_01B07080(arg0);
            return;
        }
    } else {
        if (func_00116068() != 0) {
            func_01B01B58(blk->mode, pos);
        }
        MMI_COPY_LQ_A3(blk->lastPosition, pos);
        MMI_COPY_SQ_A3(blk->lastPosition);
    }

    if (blk->mode == 0) {
        func_002DD128(mat);
        mat[10] = 0.2f;
        mat[5] = 0.2f;
        mat[0] = 0.2f;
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
