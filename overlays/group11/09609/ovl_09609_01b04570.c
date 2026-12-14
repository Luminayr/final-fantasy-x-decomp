#include "trail_flight.h"
#include "vu0.h"

extern P8PppMgr D_01B0DEB0;
extern TrailScene *D_01B0DF78;

extern void func_002DD128(float (*)[4]);
extern void func_01B04188(s32, float *);
extern void func_01B04478(TrailFlight *, float *, s32);
extern void func_01B06AC0(SeededTrail *, float (*)[4], float *);
extern void func_01B06FA8(float *, float *, s32);
extern void func_01B09C38(P8Task *);
extern int func_01B0A388(P8PppMgr *, P8PObj *);

void func_01B04570(P8Task *task) {
    float mat[4][4];
    float pos[4];
    TrailFlight *item = task->arg.work;
    TrailGroup *blk = &D_01B0DF78->group;
    SeededTrail *sub = &item->trail;

    if (item->remaining > 0) {
        item->remaining--;
    }
    if (item->remaining >= 0) {
        float t = (float)item->remaining / (float)item->duration;
        float u = 1.0f - t;
        /* DEBT(REG): Keep the angle vector in s5 across transfer and impact calls. */
        register float *p280 __asm__("$21");
        s32 i;

        for (i = 0; i < 3; i++) {
            pos[i] = item->end[i] * u + item->start[i] * t;
        }
        pos[3] = 1.0f;
        func_01B04188(blk->mode, pos);
        p280 = item->angles;
        func_01B06FA8(p280, pos, 0x80);
        MMI_COPY_LQ_A3(item->moving.trans.f, pos);
        MMI_COPY_SQ_A3(item->moving.trans.f);
        if (item->remaining == 0) {
            s32 mode;
            func_01B04478(item, p280, blk->mode);
            func_01B0A388(&D_01B0DEB0, &item->moving);
            mode = blk->mode;
            if (mode != 0) {
                blk->completed++;
                func_01B09C38(task);
                return;
            }
            item->remaining--;
        }
    } else {
        if (sub->steps <= 0) {
            blk->completed++;
            func_01B09C38(task);
            return;
        }
        sub->steps--;
        MMI_COPY_LQ_A3(pos, item->end);
        MMI_COPY_SQ_A3(pos);
    }

    if (blk->mode == 0) {
        func_002DD128(mat);
        mat[2][2] = 0.2f;
        mat[1][1] = 0.2f;
        mat[0][0] = 0.2f;
        func_01B06AC0(sub, mat, pos);
    }
}
