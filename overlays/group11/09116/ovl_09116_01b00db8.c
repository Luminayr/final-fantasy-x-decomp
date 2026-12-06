#include "common.h"
#include "vu0.h"

typedef struct Ovl09116Elem {
    u8 pad00[0x10];
    float pos[4];
    float vel[4];
    float rot[4];
    u8 pad40[2];
    u8 unk42;
    u8 unk43;
    u8 pad44[3];
    u8 unk47;
    float unk48;
    u8 pad4C[4];
    float unk50;
    float unk54;
    float unk58;
    s32 unk5C;
    s32 unk60;
    u8 pad64[4];
    s32 unk68;
} Ovl09116Elem;

extern s32 D_01B06D14;
extern s32 D_01B06D18;
extern s32 D_01B06D1C;
extern s32 D_01B06D20;
extern u8 D_01B06D38[];
extern u8 D_01B0C730[];

extern float func_002B3DB0(float);
extern float func_002B3DF8(float);
extern s32 func_002EFD78(void);
extern void *op_oef2_a_get(void *, s32, s32);
extern void func_002DCE08(float *, float *, float *);
extern void func_002DCE38(float *, float *, float *);
extern void func_002DD0C0(float *, float *);
extern void func_002DD128(float *);
extern void func_002DD270(float *, float *, float);
extern void func_002DD318(float *, float *, float);

extern Ovl09116Elem *func_01B013B8(void);
extern void func_01B022B8(s32, s32, float *);
extern void **func_01B04BA8(void *, s32);
extern void func_01B059E0(Ovl09116Elem *, void *);

static __inline__ float wrap_rad_9116(float a) {
    if (a > 3.1415927f) {
        a -= 6.2831855f;
    } else if (a < -3.1415927f) {
        a += 6.2831855f;
    }
    return a;
}

void func_01B00DB8(void) {
    float mat0[16];
    float mat1[16];
    float pos[4];
    float off[4];
    s32 i;
    s32 frame;
    Ovl09116Elem *elem;
    void *tex;

    if (D_01B06D18 > 0) {
        D_01B06D18--;
        return;
    }
    if (D_01B06D1C == 0) {
        if (D_01B06D20 > 0) {
            D_01B06D20--;
        }
        return;
    }
    D_01B06D1C--;

    {
        register float rx __asm__("$f20");
        register float ry __asm__("$f22");
        register float pi __asm__("$f21");
        register float f0 __asm__("$f0");
        register float fa0 __asm__("$f12");

        f0 = func_002B3DB0(0.15707964f);
        rx = -2.268928f;
        fa0 = 1.5707964f;
        __asm__ volatile("" : "+f"(rx), "+f"(fa0));
        ry = -1.5707964f;
        __asm__ volatile("" : "+f"(ry), "+f"(f0));
        rx = f0 + rx;
        f0 = func_002B3DB0(fa0);
        __asm__ volatile("" : "+f"(f0));
        pi = 3.1415927f;
        __asm__ volatile("" : "+f"(pi));
        ry = f0 + ry;
        __asm__ volatile("" : "+f"(ry));

        func_002DD128(mat0);
        {
            float a = rx;
            if (a > pi) {
                a -= 6.2831855f;
            } else if (a < -3.1415927f) {
                a += 6.2831855f;
            }
            func_002DD270(mat0, mat0, a);
        }
        func_002DD318(mat0, mat0, wrap_rad_9116(ry));
    }

    func_01B022B8(-1, 16, mat1);
    func_002DCE38(mat1, mat1, mat0);

    off[0] = 0.0f;
    off[1] = 0.0f;
    off[2] = 7.0f;
    off[3] = 1.0f;
    func_002DD0C0(mat0, mat1);
    mat0[12] = mat0[13] = mat0[14] = 0.0f;
    func_002DCE08(off, mat0, off);

    MMI_COPY_LQ_A3(pos, &mat1[12]);
    MMI_COPY_SQ_A3(pos);
    VU0_LQC2(1, 0, pos);
    VU0_LQC2(2, 0, off);
    VU0_OP("vadd.xyz $vf1, $vf1, $vf2");
    VU0_SQC2(1, 0, pos);

    frame = D_01B06D14;
    for (i = 0; i < 2; i++) {
        elem = func_01B013B8();
        if (elem == 0) {
            return;
        }
        tex = op_oef2_a_get(D_01B0C730, 9, 0);
        MMI_COPY_LQ_A3(elem->pos, pos);
        MMI_COPY_SQ_A3(elem->pos);
        elem->vel[0] = 0.0f;
        elem->vel[1] = 0.0f;
        elem->vel[2] = func_002B3DB0(1.5f) + 2.5f;
        elem->vel[3] = 0.0f;
        func_002DCE08(elem->vel, mat1, elem->vel);
        elem->vel[3] = func_002B3DB0(3.1415927f);
        elem->rot[0] = 0.0f;
        elem->rot[1] = 0.0f;
        elem->rot[2] = 0.0f;
        elem->rot[3] = 1.0f;
        elem->unk48 = (float)frame;
        func_01B059E0(elem, tex);
        elem->unk42 = 0x60;
        elem->unk43 = (func_002EFD78() % 65) + 32;
        elem->unk47 = 0;
        elem->unk60 = 8;
        elem->unk50 = (func_002B3DF8(1.0f) + 1.0f) * 0.3f;
        elem->unk54 = -20.0f;
        elem->unk58 = -6.0f;
        elem->unk5C = 0;

        elem = func_01B013B8();
        if (elem == 0) {
            return;
        }
        tex = *func_01B04BA8(D_01B06D38, 1);
        MMI_COPY_LQ_A3(elem->pos, pos);
        MMI_COPY_SQ_A3(elem->pos);
        elem->vel[0] = 0.0f;
        elem->vel[1] = 0.0f;
        elem->vel[2] = func_002B3DB0(1.0f) + 2.0f;
        elem->vel[3] = 0.0f;
        func_002DCE08(elem->vel, mat1, elem->vel);
        elem->vel[3] = func_002B3DB0(3.1415927f);
        elem->rot[0] = 0.0f;
        elem->rot[1] = 0.0f;
        elem->rot[2] = 0.0f;
        elem->rot[3] = 1.0f;
        elem->unk48 = (float)frame;
        func_01B059E0(elem, tex);
        elem->unk47 = 0;
        elem->unk60 = 8;
        elem->unk50 = (func_002B3DF8(1.0f) + 1.0f) * 0.5f;
        elem->unk54 = -20.0f;
        elem->unk58 = -6.0f;
        elem->unk5C = 0;
    }

    elem = func_01B013B8();
    if (elem == 0) {
        return;
    }
    tex = *func_01B04BA8(D_01B06D38, 2);
    MMI_COPY_LQ_A3(elem->pos, pos);
    MMI_COPY_SQ_A3(elem->pos);
    elem->vel[0] = 0.0f;
    elem->vel[1] = 0.0f;
    elem->vel[2] = func_002B3DB0(1.0f) + 7.0f;
    elem->vel[3] = 0.0f;
    func_002DCE08(elem->vel, mat1, elem->vel);
    elem->vel[3] = func_002B3DB0(3.1415927f);
    elem->rot[0] = 0.0f;
    elem->rot[1] = 0.2f;
    elem->rot[2] = 0.0f;
    elem->rot[3] = 1.0f;
    elem->unk48 = (float)frame;
    func_01B059E0(elem, tex);
    elem->unk47 = 0;
    elem->unk60 = 8;
    elem->unk50 = (func_002B3DF8(0.5f) + 1.0f) * 0.01f;
    elem->unk54 = 0.0f;
    elem->unk58 = 1000.0f;
    elem->unk5C = 0;
    elem->unk68 = 1;
}
