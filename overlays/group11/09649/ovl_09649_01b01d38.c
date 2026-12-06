#include "common.h"
#include "vu0.h"

typedef struct Ovl09649Cfg {
    s32 unk00;
    s32 count;
} Ovl09649Cfg;

typedef struct Ovl09649Elem {
    u8 pad00[0x20];
    float mat[16];
    float unk60[4];
    float unk70[4];
    float rot[4];
    float pos[4];
    float scale[4];
    float ang;
    float angVel;
    float dist0;
    float dist1;
    s32 timer;
    s32 delay;
    s32 flagC8;
    s32 mode;
    s32 flagD0;
    u8 padD4[0xC];
} Ovl09649Elem;

typedef struct Ovl09649Work {
    u8 pad00[0x14A0];
    float basePos[4];
    u8 pad14B0[0x3A0];
    Ovl09649Elem elems[28];
    u8 pad30D0[0xAC];
    s32 doneFlag;
} Ovl09649Work;

extern Ovl09649Cfg D_01B008F0;
extern Ovl09649Work *D_01B0B1F8;

extern float func_002B3DB0(float);
extern float func_002B3DF8(float);
extern void func_002DCE08(float *, float *, float *);
extern void func_002DD128(float *);
extern void func_002DD318(float *, float *, float);
extern void func_002DD998(float *, float *, float);

extern void func_01B05888(s32, float *, float *);
extern s32 func_01B05B38(Ovl09649Elem *);

static __inline__ void wrap_ang_9649(float *p, float d) {
    float v = *p + d;
    if (v > 3.1415927f) {
        v -= 6.2831855f;
    } else if (v < -3.1415927f) {
        v += 6.2831855f;
    }
    *p = v;
}

static __inline__ void wrap_ang_9649_f1(float *p, float d) {
    register float v __asm__("$f1") = *p;
    v += d;
    if (v > 3.1415927f) {
        v -= 6.2831855f;
    } else if (v < -3.1415927f) {
        v += 6.2831855f;
    }
    *p = v;
}

void func_01B01D38(void) {
    float mat[16];
    float v0[4];
    float v1[4];
    Ovl09649Work *work = D_01B0B1F8;
    Ovl09649Elem *elem = work->elems;
    s32 allDone = 1;
    s32 i;
    float dist;

    v0[0] = 0.0f;
    v0[1] = 0.0f;
    v0[3] = 0.0f;

    for (i = 0; i < D_01B008F0.count; i++, elem++) {
        if (func_01B05B38(elem) == 0) {
            allDone = 0;
        }
        if (elem->flagD0 == 0) {
            allDone = 0;
        }
        if (elem->delay > 0) {
            elem->delay--;
            continue;
        }
        if (elem->timer > 0) {
            register float t __asm__("$f6");
            register float sixty __asm__("$f1");
            register float u60 __asm__("$f5");
            register float u70 __asm__("$f0");
            register float p1 __asm__("$f2");
            register float av __asm__("$f4");
            register float d1 __asm__("$f3");
            register float one __asm__("$f7");
            t = (float)elem->timer;
            sixty = 60.0f;
            t /= sixty;
            elem->timer--;
            u60 = elem->unk60[1];
            u70 = elem->unk70[1];
            av = elem->angVel;
            __asm__("" : "+f"(av));
            u60 += u70;
            elem->unk60[1] = u60;
            p1 = elem->pos[1];
            p1 += u60;
            elem->pos[1] = p1;
            one = 1.0f;
            d1 = elem->dist1;
            dist = d1 * (one - t) + elem->dist0 * t;
            wrap_ang_9649_f1(&elem->ang, av);
        } else {
            dist = elem->dist1;
        }

        if (elem->mode == 1) {
            if (elem->flagC8 == 0) {
                wrap_ang_9649(&elem->rot[0], func_002B3DF8(0.015707964f) + 0.015707964f);
                wrap_ang_9649(&elem->rot[1], func_002B3DB0(0.015707964f) + 0.09424778f);
            } else {
                wrap_ang_9649(&elem->rot[0], 0.003141593f);
                wrap_ang_9649(&elem->rot[1], 0.015707964f);
            }
        } else {
            wrap_ang_9649(&elem->rot[0], 0.31415927f);
            wrap_ang_9649(&elem->rot[1], 0.31415927f);
            wrap_ang_9649(&elem->rot[2], 0.31415927f);
        }

        v0[2] = -dist;
        func_002DD128(mat);
        func_002DD318(mat, mat, elem->ang);
        {
            register float *pv1 __asm__("$18") = v1;
            func_002DCE08(pv1, mat, v0);
            func_01B05888(i, elem->mat, elem->rot);
            func_002DD998(&elem->mat[0], &elem->mat[0], elem->scale[0]);
            func_002DD998(&elem->mat[4], &elem->mat[4], elem->scale[1]);
            func_002DD998(&elem->mat[8], &elem->mat[8], elem->scale[2]);

            if (elem->mode == 1) {
                register float *dst __asm__("$3") = &elem->mat[12];
                __asm__("" : "+r"(dst));
                VU0_LQC2(1, 0, work->basePos);
                VU0_LQC2(2, 0, pv1);
                VU0_OP("vadd.xyz $vf1, $vf1, $vf2");
                VU0_SQC2(1, 0, dst);
            } else {
                elem->mat[12] = elem->pos[0];
                elem->mat[14] = elem->pos[2];
            }
            elem->mat[13] = elem->pos[1];
        }
    }

    if (allDone == 1) {
        work->doneFlag = 1;
    }
}
