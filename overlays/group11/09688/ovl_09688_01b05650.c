#include "scene.h"
#include "vu0.h"

#define COPY_VEC(dst, src) { MMI_COPY_LQ_A3(dst, src); MMI_COPY_SQ_A3(dst); }

extern void D_01B05230(P8Task *);
extern void D_01B05608(P8PObj *);

extern void func_01B066A0(float *dst);
extern float func_002B3DB0(float a0);
extern void func_01B0ABF8(float *dst, float *a1, float *a2);
extern void func_01B07328(s32 a0, float *a1, s32 a2);
extern void func_01B0AAF0(float *a0, float *a1, float *a2);
extern float func_01B0AC98(float *a0, float *a1);
extern P8Task *func_01B098E8(P8TaskFn);
extern void func_01B09AB0(P8Task *);
extern s32 func_001ACEA0(void);

void func_01B05650(P9Vm *a0)
{
    float v00[4];
    float v10[4];
    float v20[4];
    Scene9688 *g = D_01B0DCA8;
    BurstGroup *subC = &g->subC;
    SceneMotion *ent;
    s32 target;
    s32 frames;
    P8Task *t;

    if (subC->delay > 0) {
        subC->delay--;
        return;
    }

    if (subC->mode == 0) {
        COPY_VEC(v00, g->origin);
    } else {
        func_01B066A0(v00);
    }

    ent = &subC->entries[subC->next];
    v10[0] = 0.0f;
    v10[1] = g->heading;
    v10[2] = 0.0f;
    v10[3] = 0.0f;
    v20[0] = 0.0f;
    v20[1] = 0.0f;
    v20[2] = 0.0f;
    v20[3] = 1.0f;
    if (subC->mode == 0) {
        v20[0] = func_002B3DB0(5.0f);
        v20[1] = func_002B3DB0(2.0f) + -16.0f;
        func_01B0ABF8(v10, v00, v20);
    }

    {
        /* DEBT(REG): Retain the entry vector in s3 across transform calls. */
        register float *v260 __asm__("$19") = ent->start;
        COPY_VEC(v260, v00);
        target = g->cur_slot->targets[subC->next];
        func_01B07328(target, ent->end, 4);
        if (subC->mode == 0) {
            ent->end[0] += func_002B3DB0(4.0f);
            ent->end[1] += func_002B3DB0(4.0f);
            ent->end[2] += func_002B3DB0(4.0f);
        }

        func_01B0AAF0(ent->rotation, v260, ent->end);
        frames = (s32)(func_01B0AC98(v260, ent->end) / 10.0f) + 1;
    }
    ent->remaining = frames;
    if (frames < 0) {
        ent->remaining = 1;
    }
    ent->duration = ent->remaining;
    ent->target = target;
    t = func_01B098E8(D_01B05230);
    t->arg.work = ent;
    func_01B09AB0(t);

    subC->delay = (func_001ACEA0() % 8) + 4;
    subC->next++;
    if (subC->next >= subC->count) {
        P8PObj *it = &g->items[15];
        it->on_tick = D_01B05608;
        it->param.countdown = 0x3C;
        a0->state = P9_RUNNING;
    }
}

void func_01B058D0(P9Vm *a0)
{
    BurstGroup *subC = &D_01B0DCA8->subC;
    if (subC->count == subC->completed) {
        subC->done = 1;
        a0->state = P9_RUNNING;
    }
}
