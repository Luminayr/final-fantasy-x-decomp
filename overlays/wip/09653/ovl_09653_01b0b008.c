#include "common.h"

typedef struct {
    u8 pad00[0x18];
    u32 state;      /* 0x18 */
    u8 pad1C[0x18];
    s32 w34;        /* 0x34 */
    s32 w38;        /* 0x38 */
} ObjB008;

typedef struct {
    void *p0;
    ObjB008 *obj;
} ArgB008;

typedef struct {
    u8 pad00[0x20];
    float f20[4];   /* 0x20 */
    float f30;      /* 0x30 */
    float f34;      /* 0x34 */
    s32 w38;        /* 0x38 */
} Obj52D0;

typedef struct {
    u8 pad00[0x104];
    s32 w104;
    u8 pad108[0x188];
} Elem5450; /* size 0x290 */

typedef struct {
    Elem5450 elem[9];
    u8 pad1710[0x1710 - 9 * 0x290];
    s32 count;      /* 0x1710 */
} Obj5450;

typedef struct {
    u8 pad00[0x30];
    float f30;
    float f34;
    float f38;
    u8 pad3C[0x24];
    float f60;
    float f64;
    float f68;
    float f6C;
} Fog6D40;

typedef struct {
    u8 pad00[0x20];
    float f20[4];
    float f30[3];
    u8 pad3C[4];
    void *p40;
} Obj7230;

typedef struct {
    u8 pad00[0x20];
    float f20;
    float f24;
    float f28;
    float f2C;
    u8 pad30[0xC0];
    /* 0xF0 = 0x7430 */
    u8 padF0[0x20];
    float f110;     /* 0x7430 + 0x20 */
    float f114;     /* 0x7430 + 0x24 */
    float f118;     /* 0x7430 + 0x28 */
    float f11C;     /* 0x7430 + 0x2C */
} Obj7340;

typedef struct {
    u8 pad00[0x20];
    s32 w20;
    s32 w24;
    s32 w28;
    u8 pad2C[4];
} Obj7760Elem; /* size 0x30 */

typedef struct {
    u8 pad00[0x30];
    float f30;
    float f34;
    float f38;
    u8 pad3C[0x44];
    /* 0x80 = 0x7260 = 0x7230 + 0x30 */
    float f80[4];
} Obj71E0;

typedef struct {
    u8 pad00[0x14C];
    u8 b14C;
} Obj80F0;

extern s32 D_01B0090C;
extern u8 D_01B00A60[];
extern u8 D_01B00AC0[];
extern u8 D_01B00D00[];
extern u8 D_01B00D20[];
extern u8 D_01B00D60[];
extern Obj52D0 D_01B052D0;
extern u8 D_01B05310[];
extern Obj5450 D_01B05450;
extern u8 D_01B06BE0[];
extern Fog6D40 D_01B06D40;
extern u8 D_01B06E00[];
extern u8 D_01B070A0[];
extern Obj7230 D_01B07190;
extern Obj71E0 D_01B071E0;
extern Obj7230 D_01B07230;
extern Obj7340 D_01B07340;
extern u8 D_01B07430[];
extern Obj7760Elem D_01B07760[2];
extern u8 D_01B07FA0[];
extern u8 D_01B08040[];
extern Obj80F0 D_01B080F0;
extern u8 D_01B09BD8[];
extern u8 D_01B09DD0[];
extern float D_01B1B6E8;

extern s32 func_001B4E18(s32);
extern void func_001B5810(s32, s32);
extern u8 *func_001E4F58(s32, s32 *);
extern void func_002DCE08(void *, void *, void *);
extern void func_002DCF48(void *, void *);
extern void func_002DD0B0(void *, void *);

extern void func_01B0A880(void *, void *);
extern void func_01B0ACA8(void *, void *);
extern void func_01B0D3C0(void *);
extern void func_01B0D728(void *);
extern void func_01B0DFF0(void *);
extern void func_01B0E010(void *);
extern void func_01B0E090(void *);
extern void func_01B0E0A8(void *);
extern void func_01B0E250(void *);
extern void func_01B0E2E0(void *);
extern void func_01B0E430(void *);
extern void func_01B0E4C0(void *);
extern void func_01B0E5D0(void *);
extern void func_01B0EBD0(void *);
extern void func_01B10F60(void *);
extern void func_01B11078(void *);
extern void func_01B110E8(void *);
extern void func_01B13E88(void *);
extern void func_01B13FB8(void *);
extern void func_01B14B40(void *);
extern void func_01B15010(void *);
extern void func_01B156A8(void *);
extern void func_01B16360(void *);
extern void func_01B1A390(void *);

typedef union {
    struct {
        void *p0;
        void *p4;
        void *p8;
        void *pC;
        void *p10;
        void *p14;
    } p;
    struct {
        void *p0;
        void *p4;
        s32 w8;
        u8 bC;
    } c1;
    struct {
        void *p0;
        void *p4;
        float f8;
    } f1;
    struct {
        void *p0;
        float f4;
        s32 w8;
        s32 wC;
    } f2;
    struct {
        void *p0;
        void *p4;
        s32 w8;
        s32 wC;
        u8 b10;
        u8 pad11[3];
        float f14;
    } d728;
    struct {
        u8 pad00[0x10];
        void *p0;
        void *p4;
        void *p8;
        void *pC;
        void *p10;
        void *p14;
    } m80;
} Msg70;

void func_01B0B008(ArgB008 *s0)
{
    float mat00[16];
    float vec40[4];
    u8 pad50[0x20];
    Msg70 m70;
    s32 cntA0;
    void *mA4;
    void *mA8;
    void *mAC;
    Obj52D0 *p52d0 = &D_01B052D0;
    u8 *p5310 = D_01B05310;
    Fog6D40 *p6d40 = &D_01B06D40;
    u8 *p70a0 = D_01B070A0;
    Obj71E0 *p71e0 = &D_01B071E0;
    u8 *p7430 = D_01B07430;
    Obj7760Elem *p7790 = &D_01B07760[1];
    ObjB008 *s3 = s0->obj;

    u32 st;

    st = s3->state;
    if (st == 410) {
        goto case_410;
    }
    if (st < 411) {
        if (st == 400) {
            goto case_400;
        }
        if (st < 401) {
            if (st == 0) {
                goto case_0;
            }
            goto done;
        }
        if (st == 402) {
            goto case_402;
        }
        if (st < 402) {
            goto case_401;
        }
        goto done;
    }
    if (st == 413) {
        goto done;
    }
    if (st < 414) {
        if (st == 411) {
            goto case_411;
        }
        if (st == 412) {
            goto case_412;
        }
        goto done;
    }
    if (st == 701) {
        goto done;
    }
    if (st < 702) {
        if (st == 700) {
            goto case_700;
        }
        goto done;
    }
    if (st == 10000) {
        goto case_10000;
    }
    goto done;

case_0:
    s3->state = 1;
    goto done;

case_410: {
    Msg70 *m = &m70;
    u8 *d0d20 = D_01B00D20;
    u8 *list;
    s32 i;
    m70.c1.p0 = p70a0;
    m->c1.p4 = d0d20;
    m70.c1.w8 = D_01B0090C;
    m70.c1.bC = 0;
    func_01B110E8(m);
    func_01B0A880(D_01B09DD0, p70a0);
    m70.p.p0 = &D_01B07340;
    m->p.p4 = d0d20;
    func_01B14B40(m);
    m70.p.p0 = p70a0;
    m70.p.p4 = p7430 - 0xD0;
    func_01B10F60(m);
    D_01B07340.f2C = 1.0f;
    m70.p.p0 = &D_01B07760[0];
    m->p.p4 = d0d20;
    func_01B156A8(m);
    m70.p.p0 = p70a0;
    m70.p.p4 = &D_01B07760[0].w20;
    func_01B11078(m);
    {
        void **m80 = &m70.m80.p0;
        m70.m80.p0 = D_01B07FA0;
        m80[1] = d0d20;
        m80[2] = D_01B00AC0;
        m70.m80.pC = &D_01B07340;
        m70.m80.p10 = &D_01B07760[0];
        m80[5] = D_01B00A60;
        func_01B16360(m80);
    }
    m70.p.p0 = p6d40;
    m->p.p4 = D_01B00D60;
    func_01B13E88(m);
    p6d40->f30 = 0.5f;
    p6d40->f6C = 0.5f;
    p6d40->f68 = 0.5f;
    p6d40->f64 = 0.5f;
    p6d40->f60 = 0.5f;
    p6d40->f38 = 0.5f;
    p6d40->f34 = 0.5f;
    m70.f1.p0 = p6d40;
    m70.f1.p4 = 0;
    m->f1.f8 = 1.0f;
    func_01B13FB8(m);
    m70.d728.p0 = &D_01B05450;
    m->d728.p4 = d0d20;
    m70.d728.w8 = D_01B0090C;
    m70.d728.wC = 0;
    m70.d728.b10 = 0;
    m->d728.f14 = -112.0f;
    func_01B0D728(m);
    func_01B0ACA8(D_01B09BD8, &D_01B05450);
    m70.p.p0 = D_01B06E00;
    m->p.p4 = d0d20;
    m70.p.p8 = &D_01B05450;
    func_01B0D3C0(m);
    m70.p.p0 = &D_01B07190;
    m->p.p4 = D_01B00D00;
    m70.p.p8 = D_01B06BE0;
    func_01B15010(m);
    D_01B07190.f30[0] = -0.55f;
    D_01B07190.f30[2] = -0.1f;
    D_01B07190.f30[1] = 15.0f;
    m70.p.p0 = p7430;
    m->p.p4 = d0d20;
    func_01B14B40(m);
    *(float *)(p7430 + 0x20) = -10.0f;
    *(float *)(p7430 + 0x24) = -18.0f;
    *(float *)(p7430 + 0x28) = D_01B1B6E8;
    *(float *)(p7430 + 0x2C) = 1.0f;
    m70.p.p0 = p7790;
    m->p.p4 = d0d20;
    func_01B156A8(m);
    p7790->w24 = -0x2000;
    p7790->w20 = 0;
    p7790->w28 = 0;
    m70.p.p0 = &D_01B080F0;
    m->p.p4 = d0d20;
    m70.p.p8 = D_01B07FA0;
    m70.p.pC = p7430;
    m70.p.p10 = p7790;
    m->p.p14 = D_01B00A60;
    func_01B16360(m);
    m70.p.p0 = &D_01B07230;
    m->p.p4 = d0d20;
    m70.p.p8 = D_01B07FA0;
    func_01B15010(m);
    D_01B07230.f30[0] = *(float *)(p7430 + 0x20);
    D_01B07230.f30[1] = *(float *)(p7430 + 0x24);
    D_01B07230.f30[2] = *(float *)(p7430 + 0x28);
    m70.p.p0 = p71e0;
    m->p.p4 = d0d20;
    m70.p.p8 = &D_01B080F0;
    func_01B15010(m);
    p71e0->f30 = 0.0f;
    p71e0->f34 = 0.0f;
    p71e0->f38 = -40.0f;
    m70.f1.p0 = p5310;
    m->f1.p4 = d0d20;
    m->f1.f8 = 786.0f;
    func_01B0E4C0(m);
    m70.p.p0 = p5310;
    m70.p.p4 = 0;
    func_01B0E090(m);
    m70.p.p0 = p5310;
    m70.p.p4 = &D_01B07230;
    func_01B0DFF0(m);
    m70.p.p0 = p5310;
    m70.p.p4 = p71e0;
    func_01B0E010(m);
    D_01B07230.f30[2] = 11.155029296875f;
    D_01B080F0.b14C = 0;
    D_01B07230.f30[0] = -2.04531002044677734375f;
    D_01B07230.f30[1] = -35.2983856201171875f;
    *(float *)(p7430 + 0x24) = -14.0f;
    *(float *)(p7430 + 0x28) = 0.0f;
    p71e0->f38 = -40.0f;
    *(float *)(p7430 + 0x20) = 0.0f;
    D_01B07230.p40 = D_01B07FA0;
    p7790->w20 = -0x3000;
    p7790->w24 = 0x1000;
    p7790->w28 = 0;
    p71e0->f30 = 0.0f;
    p71e0->f34 = 0.0f;
    list = func_001E4F58(0x10, &cntA0);
    for (i = 0; i < cntA0; i++) {
        s32 id = list[i];
        if (id != D_01B0090C) {
            s32 j;
            for (j = 0; j < D_01B05450.count; j++) {
                if (id == D_01B05450.elem[j].w104) {
                    goto next_chr;
                }
            }
            switch (func_001B4E18(id)) {
            case 0x106A:
            case 0x10F8:
            case 0x10FA:
                break;
            default:
                func_001B5810(list[i], 0);
                break;
            }
        }
next_chr:
        ;
    }
    s3->state++;
    /* fallthrough */
}
case_411:
    s3->w38 = 0;
    s3->state++;
    /* fallthrough */
case_412:
    p71e0->f38 -= 1.0f;
    if (s3->w38 >= 40) {
        s3->state++;
    }
    goto done;

case_400: {
    p71e0->f38 = -80.0f;
    *(float *)(p7430 + 0x24) = -14.0f;
    *(float *)(p7430 + 0x28) = 0.0f;
    *(float *)(p7430 + 0x20) = 0.0f;
    p7790->w20 = -0x3000;
    p7790->w24 = 0x1000;
    p7790->w28 = 0;
    p71e0->f30 = 0.0f;
    p71e0->f34 = 0.0f;
    vec40[0] = 0.0f;
    vec40[1] = 0.0f;
    vec40[2] = 0.0f;
    m70.p.p0 = p5310;
    m70.p.p4 = vec40;
    func_01B0E2E0(&m70);
    m70.f2.p0 = p5310;
    m70.f2.f4 = 786.0f;
    m70.f2.w8 = 0;
    m70.f2.wC = 0;
    func_01B0E430(&m70);
    m70.p.p0 = p5310;
    m70.p.p4 = 0;
    func_01B0E250(&m70);
    m70.p.p0 = p5310;
    m70.p.p4 = p52d0;
    func_01B0DFF0(&m70);
    s3->state++;
    goto done;
}

case_401:
    m70.f2.p0 = p5310;
    m70.f2.f4 = 0.9f;
    func_01B0E0A8(&m70);
    s3->state++;
    /* fallthrough */
case_402:
    p52d0->f34 += 7.0f;
    if (p52d0->w38 & 1) {
        D_01B07230.p40 = D_01B00AC0;
        func_002DD0B0(D_01B07230.f30, p52d0->f20);
        m70.p.p0 = p5310;
        m70.p.p4 = &D_01B07230;
        func_01B0DFF0(&m70);
        s3->state++;
    }
    goto done;

case_700:
    m70.p.p0 = p5310;
    m70.p.p4 = 0;
    func_01B0E0A8(&m70);
    func_002DD0B0(p71e0->f80, D_01B06E00 + 0x20);
    m70.p.p0 = p70a0;
    m70.p.p4 = vec40;
    func_01B10F60(&m70);
    D_01B07230.f30[1] = vec40[1] - 20.0f;
    func_002DCF48(mat00, D_01B08040);
    func_002DCE08(p7430 + 0x20, mat00, p71e0->f80);
    p7790->w20 = 0x2000;
    p7790->w24 = -0x1000;
    p7790->w28 = 0;
    p71e0->f38 = 150.0f;
    p71e0->f30 = 0.0f;
    p71e0->f34 = 0.0f;
    s3->state++;
    goto done;

case_10000:
    mA4 = p5310;
    func_01B0EBD0(&mA4);
    mA8 = p5310;
    func_01B0E5D0(&mA8);
    mAC = s0->p0;
    func_01B1A390(&mAC);

done:
    s3->w38++;
    s3->w34++;
}
