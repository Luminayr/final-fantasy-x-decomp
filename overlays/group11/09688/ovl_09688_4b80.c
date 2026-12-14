#include "scene.h"
#include "ffx/chr_shade.h"
#include "vu0.h"

static inline void copy_vec(void *dst, void *src)
{
    MMI_COPY_LQ_A3(dst, src);
    MMI_COPY_SQ_A3(dst);
}

#define COPY_VEC(dst, src) do { MMI_COPY_LQ_A3(dst, src); MMI_COPY_SQ_A3(dst); } while (0)

static inline void wrap_angle(float *dst, float delta)
{
    float a = *dst + delta;
    if (a > 3.1415927f) {
        a -= 6.2831855f;
    } else if (a < -3.1415927f) {
        a += 6.2831855f;
    }
    *dst = a;
}

extern P8PppMgr D_01B0DBE0;
extern u8 D_01B17B30[];
extern u8 D_01BFC030[];
extern s32 D_01B00DB0[];
extern float D_01B00DC8[];
extern u8 D_01B0DC88[];
extern u8 D_01B00FB8[];

void func_01B066A0(void *a0);
void func_01B07328(u32 a0, void *a1, s32 a2);
void func_01B0AAF0(void *a0, void *a1, void *a2);
float func_01B0AC98(void *a0, void *a1);
void func_01B04B40(void *a0, s32 a1);
void func_01B04A10(P8Task *);
P8Task *func_01B098E8(P8TaskFn fn);
void func_01B09AB0(P8Task *t);
void func_01B0A0B8(void *a0, void *a1);
void func_01B066E8(void);
void *func_01B06578(void);
void func_01B09C48(void *a0, void *a1, s32 a2, s32 a3, s32 t0, void *t1, float f12);
void *func_01B070D8(s32 a0);
s32 func_001C00A0(void *a0);
void func_01B0A208(void);
void func_01B095D8(void *a0, s32 a1, s32 a2);
void func_01B09338(void *a0, s32 a1, void *a2, s32 a3);
void func_01B06CD8(void *a0, void *a1, s32 a2);
void func_01B09968(P8Task *a0);
void func_01B08D10(s32 a0, void *a1, void *a2);
void func_01B06710(void);
float func_01B0A8A8(float f0, float f1, float f2, float f3);
void func_01B07828(s32 a0, s32 a1, void *a2);
void func_01B0D470(ColorTrack *a0, s32 a1);
float func_002B3DB0(float f);
float func_002B3DF8(float f);
void func_01B0ABF8(void *a0, void *a1, void *a2);

void func_01B04EE8(P8Task *task);
void func_01B050A0(P8Task *task);

void func_01B04B80(void)
{
    float v0[4];
    Scene9688 *base = D_01B0DCA8;
    DirectGroup *group = &base->subB;
    SceneMotion *sub = group->entries;
    s32 cnt;
    s32 i;

    cnt = base->cur_slot->count;
    func_01B066A0(v0);
    for (i = 0; i < cnt; i++, sub++) {
        u8 id = base->cur_slot->targets[i];
        copy_vec(sub->start, v0);
        func_01B07328(id, sub->end, 4);
        func_01B0AAF0(sub->rotation, sub->start, sub->end);
        sub->remaining = (s32)(func_01B0AC98(sub->start, sub->end) * 0.125f);
        if (sub->remaining < 0) {
            sub->remaining = 1;
        }
        sub->duration = sub->remaining;
        func_01B04B40(sub, group->mode);
        copy_vec(&sub->object.rot.q, sub->rotation);
        sub->index = i;
        sub->target = id;
        {
            P8Task *t = func_01B098E8(func_01B04A10);
            t->arg.work = sub;
            func_01B09AB0(t);
        }
    }
    group->count = cnt;
    group->completed = 0;
    func_01B0A0B8(&D_01B0DBE0, group->source);
    func_01B066E8();
    func_00110540(func_01B06578(), 0.0f, 1);
}

void func_01B04D18(P9Vm *task)
{
    DirectGroup *group = &D_01B0DCA8->subB;

    if (group->count == group->completed) {
        group->done = 1;
        task->state = P9_RUNNING;
    }
}

void func_01B04D48(void)
{
    Scene9688 *base = D_01B0DCA8;
    P8PObj *w = &base->items[15];

    func_01B09C48(&D_01B0DBE0, w, 15, 0, 0, 0, 0.5f);
    {
        /* DEBT(REG): Keep the vector destination in a0 through the quadword copy. */
        register void *dst __asm__("$4") = &w->trans.q;
        COPY_VEC(dst, base->origin);
    }
    {
        /* DEBT(REG): Keep the high work offset in v1 for the address calculation. */
        register u32 off __asm__("$3") = 0x8000;
        u8 *hi;
        /* DEBT(ORDER): Form the high offset before adding the work pointer. */
        __asm__("" : "+r"(off));
        hi = (u8 *)base + off;
        *(s32 *)(hi + 0x5628) = 0;
        w->rot.v.y = *(float *)(hi + 0x6AD0);
    }
}

void func_01B04DC8(SceneMotion *sub, float *ang)
{
    P8PObj *w = &sub->impact;
    s32 idx;
    s32 id, target;
    /* DEBT(REG): Keep pitch in f1 so yaw uses f0 in the call delay slot. */
    register float pitch __asm__("$f1");

    idx = func_001C00A0(func_01B070D8(-1)) - 16425;
    func_01B09C48(&D_01B0DBE0, w, D_01B00DB0[idx], 0, 0, func_01B0A208, D_01B00DC8[idx]);
    copy_vec(&w->trans.q, sub->end);
    pitch = ang[0];
    target = sub->target;
    w->rot.v.x = pitch;
    w->rot.v.y = ang[1];
    {
        u8 *p120 = func_01B070D8(target);
        Scene9688 *base;
        s32 flag;
        /* DEBT(ORDER): Form the vector pointer separately from the v1 temporary. */
        __asm__("" : "+r"(p120) : : "$3");
        w->param.chr = (s32)p120;
        base = D_01B0DCA8;
        /* DEBT(ORDER): Adjust the work base before accessing the next field. */
        __asm__ volatile("" : "+r"(base));
        flag = base->subC.mode;
        if (flag == 0) {
            id = 13;
            func_01B095D8(D_01B17B30, 1, 0);
        } else {
            id = 11;
            func_01B095D8(D_01B17B30, 1, 1);
        }
    }
    func_01B09338(D_01BFC030, id, &w->trans.q, 256);
}

void func_01B04EE8(P8Task *task)
{
    float tmp[4];
    SceneMotion *sub = task->arg.work;
    BurstGroup *group = &D_01B0DCA8->subC;
    float a;
    s32 alpha;

    if (sub->remaining > 0) {
        sub->remaining--;
    }
    {
        float *pos = sub->start;
        float y;
        float *vel;
        COPY_VEC(tmp, pos);
        y = sub->velocity[1];
        /* DEBT(ORDER): Compute the height before updating the velocity pointer. */
        __asm__ volatile("" : "+f"(y));
        vel = sub->velocity;
        /* DEBT(ORDER): Keep the velocity address live until the height update. */
        __asm__ volatile("" : "+r"(vel));
        sub->velocity[1] = y + 0.05f;
        VU0_LQC2(1, 0, pos);
        VU0_LQC2(2, 0, vel);
        VU0_OP("vadd.xyz $vf1, $vf1, $vf2");
        VU0_SQC2(1, 0, pos);
    }

    wrap_angle(&sub->rotation[0], sub->spin[0]);
    wrap_angle(&sub->rotation[1], sub->spin[2]);

    alpha = 128;
    if (sub->remaining < 20) {
        alpha = (sub->remaining * 128) / 20;
    }
    func_01B06CD8(sub->rotation, sub->start, alpha);
    if (sub->remaining <= 0) {
        group->completed += 1;
        func_01B09968(task);
    }
}

void func_01B050A0(P8Task *task)
{
    float tmp[4];
    SceneMotion *sub = task->arg.work;
    BurstGroup *group = &D_01B0DCA8->subC;
    float t;
    float omt;
    s32 i;

    if (sub->remaining > 0) {
        sub->remaining--;
        if (sub->remaining == 8) {
            func_01B08D10(-1, D_01B0DC88, D_01B00FB8);
            group->delay = 39;
        }
        if (sub->remaining == 0) {
            func_01B06710();
        }
    }

    t = (float)sub->remaining / (float)sub->duration;
    omt = 1.0f - t;
    for (i = 0; i < 3; i++) {
        tmp[i] = sub->start[i] * omt + sub->end[i] * t;
    }
    tmp[1] = func_01B0A8A8(sub->start[1], sub->start[1] - 15.0f, sub->end[1], t);
    tmp[3] = 1.0f;

    if (sub->remaining <= 0) {
        group->delay -= 1;
        func_01B07828(-1, 5, tmp);
    }
    if (sub->remaining > 0) {
        func_01B06CD8(sub->rotation, tmp, 128);
    }
    if (sub->remaining <= 0 && group->delay <= 0) {
        group->completed += 1;
        func_01B09968(task);
    }
}

void func_01B05230(P8Task *task)
{
    float tmp[4];
    float v1[4];
    float v2[4];
    SceneMotion *sub = task->arg.work;
    Scene9688 *base = D_01B0DCA8;
    BurstGroup *group = &base->subC;
    s32 rem;
    float t;
    float omt;
    s32 i;

    rem = sub->remaining;
    if (rem > 0) {
        rem--;
        sub->remaining = rem;
    }

    t = (float)rem / (float)sub->duration;
    omt = 1.0f - t;
    for (i = 0; i < 3; i++) {
        tmp[i] = sub->end[i] * omt + sub->start[i] * t;
    }
    tmp[3] = 1.0f;
    func_01B06CD8(sub->rotation, tmp, 128);

    if (sub->remaining <= 0) {
        func_01B04DC8(sub, sub->rotation);
        if (group->mode == 1) {
            ColorTrack *p = &base->flash;
            s32 next_t;
            p->blend = 72;
            p->start[3] = 128;
            p->start[2] = 128;
            p->start[1] = 128;
            p->start[0] = 128;
            p->end[0] = 128;
            p->end[1] = 128;
            p->end[2] = 128;
            p->end[3] = 0;
            p->delay = 0;
            p->fix = 0;
            func_01B0D470(p, 20);
            next_t = sub->duration + 8;
            sub->duration = next_t;
            sub->remaining = next_t;
            func_01B07828(-1, 11, sub->start);
            task->top->fn = func_01B050A0;
        } else {
            /* DEBT(REG): Preserve the random rotation increment in f3 through the clamp. */
            register float r __asm__("$f3");
            float *v2a0;
            float *v2b0;
            __asm__ volatile("lq $7, 0(%0)" : : "r"(tmp) : "$7", "memory");
            __asm__ volatile("sq $7, 0(%0)" : : "r"(sub->start) : "memory");
            v2a0 = sub->velocity;
            v2[0] = 0.0f;
            v2[1] = 0.0f;
            v2[2] = 0.0f;
            v2[3] = 1.0f;
            __asm__ volatile("lq $7, 0(%0)" : : "r"(v2) : "$7", "memory");
            __asm__ volatile("sq $7, 0(%0)" : : "r"(v2a0) : "memory");
            tmp[0] = func_002B3DB0(0.5f);
            tmp[1] = -(func_002B3DB0(0.5f) + 1.0f);
            r = func_002B3DB0(0.05f) + 0.05f;
            if (r < 0.025f && r > -0.025f) {
                r = 0.05f;
            }
            {
                /* DEBT(REG): Hold the velocity multiplier in f0 for the product. */
                register float c10 __asm__("$f0") = 10.0f;
                /* DEBT(REG): Prepare the first transform argument in a0 before the multiply. */
                register float *p0 __asm__("$4");
                float *p1;
                float *p2;
                float one;
                float prod;
                p0 = sub->rotation;
                /* DEBT(ORDER): Form the first transform argument before loading the unit constant. */
                __asm__ volatile("" : "+r"(p0));
                one = 1.0f;
                p1 = v2a0;
                /* DEBT(ORDER): Prepare the second transform argument before the multiply. */
                __asm__ volatile("" : "+r"(p1));
                prod = r * c10;
                p2 = tmp;
                /* DEBT(ORDER): Finish the product and third argument before the vector stores. */
                __asm__ volatile("" : "+f"(prod), "+r"(p2));
                tmp[3] = one;
                /* DEBT(ORDER): Store the homogeneous component before the Z component. */
                __asm__ volatile("" : : : "memory");
                tmp[2] = -prod;
                func_01B0ABF8(p0, p1, p2);
                func_01B0AAF0(v1, v2, tmp);
                {
                    float nz = -0.7f;
                    v2b0 = sub->v2B0;
                    /* DEBT(ORDER): Prepare the second output vector before the component stores. */
                    __asm__ volatile("" : "+r"(v2b0));
                    tmp[3] = one;
                    /* DEBT(ORDER): Store the homogeneous component before the Z component. */
                    __asm__ volatile("" : : : "memory");
                    tmp[2] = nz;
                    tmp[0] = 0.0f;
                    tmp[1] = 0.0f;
                }
            }
            __asm__ volatile("lq $7, 0(%0)" : : "r"(v2) : "$7", "memory");
            __asm__ volatile("sq $7, 0(%0)" : : "r"(v2b0) : "memory");
            func_01B0ABF8(v1, v2b0, tmp);
            __asm__ volatile("lq $7, 0(%0)" : : "r"(v2a0) : "$7", "memory");
            __asm__ volatile("sq $7, 0(%0)" : : "r"(sub->end) : "memory");
            {
                /* DEBT(REG): Receive the squared length from VU0 in a3. */
                register u32 len_bits __asm__("$7");
                float len;
                VU0_LQC2(1, 0, v2a0);
                VU0_OP("vmul.xyz $vf1, $vf1, $vf1");
                VU0_OP("vaddy.x $vf1x, $vf1x, $vf1y");
                VU0_OP("vaddz.x $vf1x, $vf1x, $vf1z");
                VU0_OP("vsqrt Q, $vf1x");
                VU0_OP("vwaitq");
                VU0_OP("vaddq.x $vf1x, $vf0x, Q");
                VU0_QMFC2(len_bits, 1);
                __asm__ volatile("mtc1 %1, %0" : "=f"(len) : "r"(len_bits));
                sub->end[3] = len;
            }
            sub->spin[0] = (func_002B3DB0(0.1f) + 0.05f) * 3.1415927f;
            sub->spin[1] = -(func_002B3DF8(0.1f) + 0.05f) * 3.1415927f;
            sub->spin[2] = 0.0f;
            sub->remaining = 40;
            task->top->fn = func_01B04EE8;
        }
    }
}

void func_01B05598(void)
{
    Scene9688 *base = D_01B0DCA8;
    BurstGroup *group = &base->subC;

    if (group->mode == 1) {
        func_01B066E8();
        group->delay = 0;
    } else {
        group->delay = 0;
    }
    {
        SceneSlot *slot = base->cur_slot;
        group->next = 0;
        group->count = slot->count;
    }
    group->completed = 0;
}
