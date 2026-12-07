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
    Obj71E0 *p71e0 = &D_01B071E0;
    u8 *p7430 = D_01B07430;
    u8 *p70a0 = D_01B070A0;
    Fog6D40 *p6d40 = &D_01B06D40;
    u8 *p5310 = D_01B05310;
    Obj7760Elem *p7760 = &D_01B07760[0];
    Obj7760Elem *p7790 = p7760 + 1;
    Obj52D0 *p52d0 = &D_01B052D0;
    Obj7340 *p7340 = &D_01B07340;
    Obj7230 *p7190 = &D_01B07190;
    Obj80F0 *p80f0 = &D_01B080F0;
    u8 *p6e00 = D_01B06E00;
    Obj5450 *p5450 = &D_01B05450;
    u8 *p7fa0 = D_01B07FA0;
    Obj7230 *p7230 = &D_01B07230;
    ObjB008 *s3 = s0->obj;

    switch (s3->state) {
    case 0:
        s3->state = 1;
        break;
    case 1:
        break;

    case 410: {
        Msg70 *m = &m70;
        u8 *list;
        s32 i;
        m->c1.p4 = D_01B00D20;
        m70.c1.p0 = p70a0;
        m70.c1.w8 = D_01B0090C;
        m70.c1.bC = 0;
        func_01B110E8(m);
        func_01B0A880(D_01B09DD0, p70a0);
        m70.p.p0 = p7340;
        m->p.p4 = D_01B00D20;
        func_01B14B40(m);
        m70.p.p0 = p70a0;
        m70.p.p4 = p7430 - 0xD0;
        func_01B10F60(m);
        p7340->f2C = 1.0f;
        m70.p.p0 = p7760;
        m->p.p4 = D_01B00D20;
        func_01B156A8(m);
        m70.p.p0 = p70a0;
        m70.p.p4 = &p7760->w20;
        func_01B11078(m);
        {
            void **m80 = &m70.m80.p0;
            m70.m80.pC = p7340;
            m70.m80.p0 = p7fa0;
            m80[2] = D_01B00AC0;
            m70.m80.p10 = p7760;
            m80[1] = D_01B00D20;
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
        m->d728.p4 = D_01B00D20;
        m70.d728.w8 = D_01B0090C;
        m70.d728.b10 = 0;
        m->d728.f14 = -112.0f;
        m70.d728.p0 = p5450;
        m70.d728.wC = 0;
        func_01B0D728(m);
        func_01B0ACA8(D_01B09BD8, p5450);
        m70.p.p0 = p6e00;
        m->p.p4 = D_01B00D20;
        m70.p.p8 = p5450;
        func_01B0D3C0(m);
        m70.p.p8 = D_01B06BE0;
        m70.p.p0 = p7190;
        m->p.p4 = D_01B00D00;
        func_01B15010(m);
        p7190->f30[0] = -0.55f;
        p7190->f30[2] = -0.1f;
        p7190->f30[1] = 15.0f;
        m70.p.p0 = p7430;
        m->p.p4 = D_01B00D20;
        func_01B14B40(m);
        *(float *)(p7430 + 0x20) = -10.0f;
        *(float *)(p7430 + 0x24) = -18.0f;
        *(float *)(p7430 + 0x28) = D_01B1B6E8;
        *(float *)(p7430 + 0x2C) = 1.0f;
        m70.p.p0 = p7790;
        m->p.p4 = D_01B00D20;
        func_01B156A8(m);
        m70.p.pC = p7430;
        m->p.p14 = D_01B00A60;
        p7790->w24 = -0x2000;
        p7790->w20 = 0;
        p7790->w28 = 0;
        m70.p.p0 = p80f0;
        m->p.p4 = D_01B00D20;
        m70.p.p8 = p7fa0;
        m70.p.p10 = p7790;
        func_01B16360(m);
        m70.p.p0 = p7230;
        m->p.p4 = D_01B00D20;
        m70.p.p8 = p7fa0;
        func_01B15010(m);
        p7230->f30[0] = *(float *)(p7430 + 0x20);
        p7230->f30[1] = *(float *)(p7430 + 0x24);
        p7230->f30[2] = *(float *)(p7430 + 0x28);
        m70.p.p0 = p71e0;
        m->p.p4 = D_01B00D20;
        m70.p.p8 = p80f0;
        func_01B15010(m);
        m->f1.p4 = D_01B00D20;
        m->f1.f8 = 786.0f;
        p71e0->f30 = 0.0f;
        p71e0->f34 = 0.0f;
        p71e0->f38 = -40.0f;
        m70.f1.p0 = p5310;
        func_01B0E4C0(m);
        m70.p.p0 = p5310;
        m70.p.p4 = 0;
        func_01B0E090(m);
        m70.p.p0 = p5310;
        m70.p.p4 = p7230;
        func_01B0DFF0(m);
        m70.p.p0 = p5310;
        m70.p.p4 = p71e0;
        func_01B0E010(m);
        p7230->f30[2] = 11.155029296875f;
        p7230->f30[0] = -2.04531002044677734375f;
        p7230->f30[1] = -35.2983856201171875f;
        p7230->p40 = p7fa0;
        p80f0->b14C = 0;
        *(float *)(p7430 + 0x24) = -14.0f;
        *(float *)(p7430 + 0x28) = 0.0f;
        p71e0->f38 = -40.0f;
        *(float *)(p7430 + 0x20) = 0.0f;
        p7790->w20 = -0x3000;
        p7790->w24 = 0x1000;
        p7790->w28 = 0;
        p71e0->f30 = 0.0f;
        p71e0->f34 = 0.0f;
        list = func_001E4F58(0x10, &cntA0);
        for (i = 0; i < cntA0; list++, i++) {
            s32 id = *list;
            if (id != D_01B0090C) {
                s32 n = p5450->count;
                s32 j;
                for (j = 0; j < n; j++) {
                    if (id == ((Elem5450 *)((u8 *)p5450 + j * 0x290))->w104) {
                        goto next_chr;
                    }
                }
                switch (func_001B4E18(id)) {
                case 0x106A:
                case 0x10F8:
                case 0x10FA:
                    break;
                default:
                    func_001B5810(*list, 0);
                    break;
                }
            }
next_chr:
            ;
        }
        s3->state++;
        /* fallthrough */
    }
    case 411:
        s3->w38 = 0;
        s3->state++;
        /* fallthrough */
    case 412:
        p71e0->f38 -= 1.0f;
        if (s3->w38 >= 40) {
            s3->state++;
        }
        break;

    case 413:
        break;

    case 400: {
        Msg70 *m = &m70;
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
        m->p.p4 = vec40;
        m70.p.p0 = p5310;
        func_01B0E2E0(m);
        m70.f2.p0 = p5310;
        m->f2.f4 = 786.0f;
        m70.f2.w8 = 0;
        m70.f2.wC = 0;
        func_01B0E430(m);
        m70.p.p0 = p5310;
        m70.p.p4 = 0;
        func_01B0E250(m);
        __asm__("" : : "r"(p71e0), "r"(p71e0), "r"(p71e0), "r"(p71e0), "r"(p71e0), "r"(p71e0));
        __asm__("" : : "r"(p7790), "r"(p7790), "r"(p7790), "r"(p5310), "r"(p5310));
        m70.p.p0 = p5310;
        m70.p.p4 = p52d0;
        func_01B0DFF0(m);
        s3->state++;
        break;
    }

    case 401: {
        Msg70 *m = &m70;
        m70.f2.p0 = p5310;
        m->f2.f4 = 0.9f;
        func_01B0E0A8(m);
        s3->state++;
        /* fallthrough */
    }
    case 402:
        p52d0->f34 += 7.0f;
        if (p52d0->w38 & 1) {
            p7230->p40 = D_01B00AC0;
            func_002DD0B0(p7230->f30, p52d0->f20);
            m70.p.p0 = p5310;
            m70.p.p4 = p7230;
            func_01B0DFF0(&m70);
            s3->state++;
        }
        break;
    case 403:
        break;

    case 700: {
        register float *f80 __asm__("$16");
        m70.p.p0 = p5310;
        m70.p.p4 = 0;
        func_01B0E0A8(&m70);
        f80 = p71e0->f80;
        func_002DD0B0(f80, p6e00 + 0x20);
        {
            register Msg70 *m __asm__("$2") = &m70;
            m70.p.p0 = p70a0;
            m->p.p4 = vec40;
            func_01B10F60(m);
        }
        p7230->f30[1] = vec40[1] - 20.0f;
        func_002DCF48(mat00, (u8 *)p80f0 - 0xB0);
        func_002DCE08(p7430 + 0x20, mat00, f80);
        p7790->w20 = 0x2000;
        p7790->w24 = -0x1000;
        p7790->w28 = 0;
        p71e0->f38 = 150.0f;
        p71e0->f34 = 0.0f;
        p71e0->f30 = 0.0f;
        s3->state++;
        break;
    }

    case 701:
        break;

    case 10000:
        mA4 = p5310;
        func_01B0EBD0(&mA4);
        mA8 = p5310;
        func_01B0E5D0(&mA8);
        mAC = s0->p0;
        func_01B1A390(&mAC);
        break;
    }

    s3->w38++;
    s3->w34++;
}
