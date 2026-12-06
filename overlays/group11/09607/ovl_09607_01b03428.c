#include "common.h"
#include "vu0.h"

typedef struct Ovl09607Sub {
    u8 pad00[0x6C0];
    float vel[4];
    float acc[4];
    float mat[16];
    u8 pad720[0x40];
    float pos[4];
    float unk770[4];
    float ang;
    u8 pad784[0x1C];
    s32 timer;
    s32 state;
} Ovl09607Sub;

typedef struct Ovl09607Work {
    u8 pad00[0x2B40];
    float target[4];
    u8 pad2B50[0x370];
    Ovl09607Sub sub;
} Ovl09607Work;

typedef struct Ovl09607Elem {
    float pos[4];
    float vel[4];
    float rot[4];
    u8 pad30[0xC];
    float unk3C;
    u8 pad40[0xC];
    s32 unk4C;
    s32 unk50;
    s32 unk54;
    u8 pad58[8];
    s32 unk60;
    u8 pad64[3];
    u8 unk67;
    u8 pad68[3];
    u8 unk6B;
} Ovl09607Elem;

extern Ovl09607Work *D_01B0BC98;
extern u8 D_01B0BB70[];

extern float func_002B3DB0(float);
extern void func_002DCE08(float *, float *, float *);
extern void func_002DCE38(float *, float *, float *);
extern void func_002DD128(float *);
extern void func_002DD270(float *, float *, float);
extern void func_002DD318(float *, float *, float);

extern float func_01B04E20(s32);
extern void func_01B04E70(s32, s32, s32, float *);
extern void **func_01B07880(void *, s32);
extern void func_01B08248(float *, float *);
extern void func_01B086B8(void *, void *);
extern Ovl09607Elem *func_01B0B1C8(void);

static __inline__ void wrap_ang_9607(float *p, float d) {
    float v = *p + d;
    if (v > 3.1415927f) {
        v -= 6.2831855f;
    } else if (v < -3.1415927f) {
        v += 6.2831855f;
    }
    *p = v;
}

void func_01B03428(void) {
    float mat[16];
    float v0[4];
    float v1[4];
    float diff[4];
    float tmp[4];
    float pts[2][4];
    Ovl09607Work *work = D_01B0BC98;
    Ovl09607Sub *sub = &work->sub;
    void *tex;
    float baseY;
    s32 i;
    Ovl09607Elem *elem;
    register float *pdiff __asm__("$22");

    func_01B04E70(-1, 0x11, 0, v0);
    func_01B04E70(-1, 0x37, 0, v1);

    pdiff = diff;
    __asm__("" : "+r"(pdiff));
    VU0_LQC2(1, 0, v0);
    VU0_LQC2(2, 0, v1);
    VU0_OP("vsub.xyz $vf1, $vf1, $vf2");
    VU0_SQC2(1, 0, pdiff);

    {
        register float *p __asm__("$2") = sub->pos;
        __asm__("" : "+r"(p));
        VU0_LQC2(1, 0, v1);
        VU0_LQC2(2, 0, pdiff);
        VU0_OP("vadd.xyz $vf1, $vf1, $vf2");
        VU0_SQC2(1, 0, p);
    }

    sub->pos[1] -= 3.0f;

    func_002DD128(sub->mat);
    func_01B08248(sub->mat, sub->unk770);
    sub->mat[14] = -100.0f;

    wrap_ang_9607(&sub->ang, 0.0017453293f);

    func_002DD128(mat);
    func_002DD270(mat, mat, sub->ang);
    func_002DCE38(sub->mat, sub->mat, mat);

    sub->mat[14] = 0.0f;
    tmp[0] = 0.0f;
    tmp[1] = 0.0f;
    tmp[2] = -40.0f;
    tmp[3] = 1.0f;
    func_002DCE08(tmp, sub->mat, tmp);

    VU0_LQC2(1, 0, sub->pos);
    VU0_LQC2(2, 0, tmp);
    VU0_OP("vadd.xyz $vf1, $vf1, $vf2");
    VU0_SQC2(1, 0, sub->pos);

    tex = *func_01B07880(D_01B0BB70, 9);
    baseY = func_01B04E20(-1) - 1.0f;

    func_01B04E70(-1, 0x92, 0, pts[0]);
    func_01B04E70(-1, 0xA3, 0, pts[1]);

    tmp[0] = 0.0f;
    tmp[1] = 0.0f;
    tmp[3] = 1.0f;

    for (i = 0; i < 2; i++) {
        elem = func_01B0B1C8();
        if (elem == 0) {
            break;
        }
        func_01B086B8(&elem->pad30, tex);
        func_002DD128(mat);
        func_002DD318(mat, mat, func_002B3DB0(3.1415927f));
        tmp[2] = func_002B3DB0(10.0f);
        func_002DCE08(pdiff, mat, tmp);

        MMI_COPY_LQ_A3(elem->pos, pts[i]);
        MMI_COPY_SQ_A3(elem->pos);
        elem->pos[0] += diff[0];
        elem->pos[1] += func_002B3DB0(1.0f);
        elem->pos[2] += diff[2];

        elem->vel[0] = func_002B3DB0(0.2f);
        elem->vel[1] = func_002B3DB0(0.1f) + -0.3f;
        elem->vel[2] = func_002B3DB0(0.2f);
        elem->vel[3] = func_002B3DB0(3.1415927f);

        elem->rot[0] = 0.0f;
        elem->rot[1] = 0.0001f;
        elem->rot[2] = 0.0f;
        elem->rot[3] = 1.0f;

        elem->unk3C = (func_002B3DB0(0.2f) + 1.0f) * 0.35f;
        elem->unk4C = 0x20;
        elem->unk50 = 0x10;
        elem->unk54 = -0x10;
        elem->unk67 = 0x40;
        elem->unk6B = 0;
        elem->unk60 = 0;

        if (elem->pos[1] > baseY) {
            elem->pos[1] = baseY - 1.0f;
        }
    }

    if (--sub->timer == 0) {
        register s32 thirty __asm__("$3") = 30;
        register s32 one __asm__("$2") = 1;
        register float tx __asm__("$f3") = work->target[0];
        __asm__("" : "+r"(thirty), "+r"(one), "+f"(tx));
        sub->state = one;
        sub->timer = thirty;
        diff[0] = (tx - sub->pos[0]) / 29.0f;
        diff[1] = ((work->target[1] - 20.0f) - sub->pos[1]) / 29.0f;
        diff[2] = (work->target[2] - sub->pos[2]) / 29.0f;

        sub->vel[0] = diff[0] * 2.0f;
        sub->vel[1] = diff[1] * 2.0f;
        {
            register float dz __asm__("$f1") = diff[2];
            __asm__("" : "+f"(dz));
            sub->vel[2] = dz * 2.0f;
        }
        sub->vel[3] = 0.0f;

        {
            register float ax __asm__("$f0") = diff[0];
            __asm__("" : "+f"(ax));
            sub->acc[0] = (ax * -2.0f) / 29.0f;
        }
        {
            register float ay __asm__("$f1") = diff[1];
            __asm__("" : "+f"(ay));
            sub->acc[1] = (ay * -2.0f) / 29.0f;
        }
        sub->acc[2] = (diff[2] * -2.0f) / 29.0f;
        sub->acc[3] = 0.0f;

        sub->vel[1] += -5.5172415f;
        sub->acc[1] += 0.39408869f;
    }
}
