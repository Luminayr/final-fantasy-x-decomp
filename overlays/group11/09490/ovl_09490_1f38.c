#include "trail_flight.h"
#include "vu0.h"

extern P8PppMgr D_01B0B2D0;
extern TrailScene *D_01B0B398;

extern s32 func_00116068(void);
extern void func_002DD128(float *);
extern void func_01B01B58(s32, float *);
extern void func_01B01E90(TrailFlight *, float *, s32);
extern void func_01B03F18(SeededTrail *, float *, float *);
extern void func_01B04478(void *, float *, s32);
extern void func_01B07080(P8Task *);
extern int func_01B07828(P8PppMgr *, P8PObj *);

static inline void copy_vec(void *dst, void *src) {
    MMI_COPY_LQ_A3(dst, src);
    MMI_COPY_SQ_A3(dst);
}

void func_01B01F38(P8Task *arg0) {
    float mat[16];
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
        MMI_COPY_LQ_A3(pos, pos);
        MMI_COPY_SQ_A3(item->moving.trans.f);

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
            MMI_COPY_LQ_A3(pos, item->end);
            MMI_COPY_SQ_A3(pos);
        } else {
            blk->completed++;
            func_01B07080(arg0);
            return;
        }
    }

    if (blk->mode == 0) {
        func_002DD128(mat);
        mat[10] = 0.2f;
        mat[5] = 0.2f;
        mat[0] = 0.2f;
        func_01B03F18(trail, mat, pos);
    }
}
