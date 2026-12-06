#include "common.h"
#include "vu0.h"

typedef struct {
    s32 unk00;
    s32 count;
} Cfg1F20;

typedef struct {
    u8 pad00[0xC4];
    float fC4;      /* 0xC4 (196) */
    u8 padC8[0x08];
    float pos[4];   /* 0xD0 (208): pos[1] at 212 */
    u8 padE0[0x30];
    void *p110;     /* 0x110 (272) */
    u8 pad114[0x1C]; /* total 0x130 = 304 */
} Sub1F20;

typedef struct {
    u8 pad00[0x80];
    u8 rgba0[4]; /* 0x80..0x83 (128..131) */
    u8 rgba1[4]; /* 0x84..0x87 (132..135) */
    s32 unk88;   /* 0x88 (136) */
    u8 pad8C[0x0C];
    u8 b98;      /* 0x98 (152) */
    u8 b99;      /* 0x99 (153) */
    u8 pad9A[0x06]; /* 0xA0 */
} Fade1F20;

typedef struct {
    u8 pad00[4];
    float f04; /* 0x04 */
    float f08; /* 0x08 */
    float f0C; /* 0x0C */
    float f10; /* 0x10 */
    float f14; /* 0x14 */
    float f18; /* 0x18 */
    u8 pad1C[0x10];
    u16 flags; /* 0x2C (44) */
} Trail1F20;

typedef struct {
    float mat0[4][4]; /* 0x00 (0) */
    float mat1[4][4]; /* 0x40 (64), row 3 at 0x70 (112) */
    float rot[4];     /* 0x80 (128) */
    float rotVel[4];  /* 0x90 (144) */
    float pos[4];     /* 0xA0 (160) */
    float vel[4];     /* 0xB0 (176) */
    float acc[4];     /* 0xC0 (192) */
    s32 timer;        /* 0xD0 (208) */
    s32 maxTimer;     /* 0xD4 (212) */
    s32 flag;         /* 0xD8 (216) */
    s32 state;        /* 0xDC (220) */
} Elem1F20; /* total 0xE0 = 224 */

typedef struct {
    Sub1F20 subs[10]; /* 0x0000 .. 0x0BE0 */
    u8 pad0BE0[0x3D4];
    float fFB4;       /* 0x0FB4 (4020) */
    u8 pad0FB8[0x08];
    float basePos[4]; /* 0x0FC0 (4032) */
    u8 pad0FD0[0xC0];
    Fade1F20 fade;    /* 0x1090 (4240) */
    Trail1F20 trail;  /* 0x1130 (4400) */
    u8 pad1160[0xB0];
    float unk1210[1]; /* 0x1210 (4624) */
    u8 pad1214[0x3D3C];
    Elem1F20 elems[1]; /* 0x4F50 (20304) */
    u8 pad5030[0x6A0];
    u8 unk56D0[0x58]; /* 0x56D0 (22224) */
    s32 soundId;      /* 0x5728 (22312) */
    s32 mode;         /* 0x572C (22316) */
} Work1F20;

typedef struct {
    u8 pad00[0x18];
    u8 b18;
} Task1F20;

extern Work1F20 *D_01B08E28;
extern u8 D_01B00778[];
extern u8 D_01B00790[];
extern u8 D_01B08D60[];
extern u8 D_01B0F3A0[];
extern Cfg1F20 D_01B00880;
extern void D_01B01C90(void);

extern void func_01B05018(void *, void *, s32, s32, s32, s32, float);
extern void func_01B047A0(void *, void *, void *);
extern void func_01B086C8(void *, s32);
extern void func_01B08838(void *, s32);
extern void func_01B02C48(s32, float *);
extern void func_01B03968(s32, float *);
extern s32 func_01B030A8(s32, s32);
extern void func_01B05D48(float *, float *, float *);
extern float func_01B02A68(s32);
extern float func_01B02A20(s32);
extern Task1F20 *func_01B04CB8(void (*)(void));
extern void func_01B04E80(Task1F20 *);
extern void func_01B08B18(void *, s32, s32, float, float);

extern void func_002DD128(float *);
extern void func_002DD270(float *, float *, float);
extern void func_002DD318(float *, float *, float);
extern void func_002DCE08(float *, float *, float *);
extern void func_002DD0C0(float *, float *);
extern s32 func_002EFD78(void);
extern float func_002B3DB0(float);
extern void func_00297CE8(s32);

void ovl_09493_01b01f20(void)
{
    float mat0[4][4];
    float mat1[4][4];
    float vec[4];
    float ang[4];
    Work1F20 *w = D_01B08E28;
    Sub1F20 *sub;
    void *tbl;
    s32 idx;
    Elem1F20 *e;
    s32 i;
    Task1F20 *task;

    if (w->mode != 0) {
        idx = 0;
        tbl = D_01B00778;
    } else {
        idx = 9;
        tbl = D_01B00790;
    }

    sub = &w->subs[idx];
    func_01B05018(D_01B08D60, sub, idx, 0, 0, 0, 0.3f);
    sub->fC4 = w->fFB4;
    MMI_COPY_LQ_A3(sub->pos, w->basePos);
    MMI_COPY_SQ_A3(sub->pos);
    sub->pos[1] -= 0.5f;

    func_01B047A0(w->unk56D0, D_01B0F3A0, tbl);
    sub->p110 = w->unk56D0;

    {
        Fade1F20 *fade = &w->fade;
        fade->rgba0[0] = fade->rgba0[1] = fade->rgba0[2] = fade->rgba0[3] = 128;
        fade->rgba1[0] = 128;
        fade->rgba1[1] = 128;
        fade->rgba1[2] = 128;
        fade->rgba1[3] = 0;
        fade->unk88 = 0;
        fade->b98 = 72;
        fade->b99 = 0;
        func_01B086C8(fade, 20);
    }

    {
        Trail1F20 *trail = &w->trail;
        func_01B08838(trail, 50);
        trail->f04 = 0.0f;
        trail->f08 = 0.2f;
        trail->f0C = 0.0f;
        trail->f10 = 3.0f;
        trail->f14 = 1.5f;
        trail->f18 = 0.0f;
        trail->flags |= 3;
    }

    vec[0] = 0.0f;
    vec[1] = 0.0f;
    vec[3] = 1.0f;
    func_002DD128(&mat0[0][0]);

    e = w->elems;
    for (i = 0; i < D_01B00880.count; i++, e++) {
        s32 t;

        func_01B02C48(i, &e->mat1[0][0]);
        MMI_COPY_LQ_A3(e->pos, e->mat1[3]);
        MMI_COPY_SQ_A3(e->pos);
        func_01B03968(i, &e->mat1[0][0]);

        {
            register s32 t __asm__("$5") = func_002EFD78() % 6 + 45;
            e->timer = t;
            e->maxTimer = t;
            e->state = func_01B030A8(i, t);
        }

        if (e->state == 1) {
            s32 bits;
            float a;
            float b;

            func_01B05D48(ang, e->pos, w->basePos);
            vec[2] = 1.2f;
            func_002DD270(&mat1[0][0], &mat0[0][0], ang[0]);
            func_002DD318(&mat1[0][0], &mat1[0][0], ang[1]);
            func_002DCE08(e->vel, &mat1[0][0], vec);

            {
                register float *acc __asm__("$2") = e->acc;
                MIPS_MFC1(bits, -(float)e->timer);
                VU0_LQC2(1, 0, e->vel);
                VU0_QMTC2(2, bits);
                VU0_OP("vdiv Q, $vf0w, $vf2x");
                VU0_OP("vwaitq");
                VU0_OP("vmulq.xyz $vf1, $vf1, Q");
                VU0_SQC2(1, 0, acc);
            }

            func_002DD0C0(&e->mat0[0][0], &e->mat1[0][0]);
            e->rot[0] = 0.0f;
            e->rot[1] = 0.0f;
            e->rot[2] = 0.0f;
            if ((func_002EFD78() & 1) == 0) {
                e->rotVel[0] = 6.2831855f;
            } else {
                e->rotVel[0] = -6.2831855f;
            }
            e->rotVel[1] = func_002B3DB0(0.31415927f);
            e->rotVel[2] = func_002B3DB0(1.5707964f);

            a = func_01B02A68(i);
            b = func_01B02A20(i);
            if (a <= 13.0f && b <= 26.0f) {
                e->flag = 1;
            } else {
                e->flag = 0;
            }
        } else {
            e->timer = 4;
        }
    }

    task = func_01B04CB8(D_01B01C90);
    task->b18 = 1;
    func_01B04E80(task);
    func_01B08B18(w->unk1210, 30, 50, 0.5f, 1.0f);
    w->unk1210[0] = 0.6f;
    func_00297CE8(w->soundId);
    w->soundId = -1;
}
