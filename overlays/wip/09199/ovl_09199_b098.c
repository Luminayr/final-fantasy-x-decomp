#include "common.h"

typedef struct {
    u8 pad00[0x18];
    u32 state;      /* 0x18 */
    float f1C;      /* 0x1C */
    float f20;      /* 0x20 */
    float f24;      /* 0x24 */
    u8 pad28[0x0C];
    s32 w34;        /* 0x34 */
    s32 w38;        /* 0x38 */
    s32 w3C;        /* 0x3C */
} ObjB098;

typedef struct {
    void *p0;
    ObjB098 *obj;
} ArgB098;

typedef struct {
    u8 pad00[0x20];
    float f20[4];   /* 0x20 */
    float f30;      /* 0x30 */
    float f34;      /* 0x34 */
    s32 w38;        /* 0x38 */
} Obj52C0;

typedef struct {
    u8 pad00[0x104];
    s32 w104;
    u8 pad108[0x188];
} Elem5440; /* size 0x290 */

typedef struct {
    Elem5440 elem[9];
    u8 pad1710[0x1710 - 9 * 0x290];
    s32 count;      /* 0x1710 */
} Obj5440;

typedef struct {
    u8 pad00[0x20];
    float f20;
    float f24;
    float f28;
    float f2C;
    float f30;
    float f34;
    float f38;
    s32 w3C;
    u8 pad40[0x20];
    float f60;
    float f64;
} Obj6EB0;

typedef struct {
    u8 pad00[0x30];
    float f30[3];
    u8 pad3C[4];
    void *p40;
} Obj7220;

typedef struct {
    u8 pad00[0x30];
    float f30;
    float f34;
    float f38;
    u8 pad3C[0x14];
    Obj7220 sub50;  /* 0x50 = 0x7220 */
} Obj71D0;

typedef struct {
    u8 pad00[0x20];
    float f20;
    float f24;
    float f28;
    float f2C;
} Obj7330;

typedef struct {
    u8 pad00[0x20];
    float f20;
    float f24;
    float f28;
    float f2C;
} Obj7420;

typedef struct {
    u8 pad00[0x20];
    s32 w20;
    s32 w24;
    s32 w28;
    u8 pad2C[4];
} Obj7750Elem; /* size 0x30 */

typedef struct {
    u8 pad00[0x14C];
    u8 b14C;
} Obj80E0;

extern s32 D_01B00904;
extern u8 D_01B00A20[];
extern u8 D_01B00A50[];
extern u8 D_01B00AB0[];
extern u8 D_01B00CF0[];
extern u8 D_01B00D10[];
extern u8 D_01B00D30[];
extern Obj52C0 D_01B052C0;
extern u8 D_01B05300[];
extern Obj5440 D_01B05440;
extern u8 D_01B06DF0[];
extern Obj6EB0 D_01B06EB0;
extern u8 D_01B07090[];
extern Obj71D0 D_01B071D0;
extern Obj7330 D_01B07330;
extern Obj7420 D_01B07420;
extern Obj7750Elem D_01B07750[2];
extern u8 D_01B07F90[];
extern Obj80E0 D_01B080E0;
extern u8 D_01B09BC8[];
extern u8 D_01B09DC0[];
extern float D_01B1C128;

extern float func_001ACED8(void);
extern s32 func_001AF358(void);
extern s32 func_001B4E18(s32);
extern void func_001B5810(s32, s32);
extern u8 *func_001E4F58(s32, s32 *);
extern void func_002DCE08(void *, void *, void *);
extern void func_002DCF48(void *, void *);
extern void func_002DD0B0(void *, void *);

extern void func_01B0A898(void *, void *);
extern void func_01B0AD98(void *, void *);
extern void func_01B0E198(void *);
extern void func_01B0EA28(void *);
extern void func_01B0EA48(void *);
extern void func_01B0EAC8(void *);
extern void func_01B0EAE0(void *);
extern void func_01B0EC88(void *);
extern void func_01B0ED18(void *);
extern void func_01B0EE68(void *);
extern void func_01B0EEF8(void *);
extern void func_01B0F008(void *);
extern void func_01B0F608(void *);
extern void func_01B0FD50(void *);
extern void func_01B0FDD8(void *);
extern void func_01B103A8(void *);
extern void func_01B10410(void *);
extern void func_01B116C0(void *);
extern void func_01B11998(void *);
extern void func_01B11AB0(void *);
extern void func_01B11B20(void *);
extern void func_01B15578(void *);
extern void func_01B15A48(void *);
extern void func_01B160E0(void *);
extern void func_01B16D98(void *);
extern void func_01B1ADC8(void *);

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
        s32 w4;
    } w1;
    struct {
        void *p0;
        void *p4;
        s32 w8;
        u8 bC;
    } c1;
    struct {
        void *p0;
        void *p4;
        s32 w8;
        s32 wC;
        u8 b10;
    } c2;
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
        float f8;
        float fC;
    } f3;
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

void func_01B0B098(ArgB098 *s0)
{
    float mat00[16];
    float vec40[4];
    u8 pad50[0x20];
    Msg70 m70;
    s32 cntA0;
    void *mA4;
    void *mA8;
    void *mAC;
    void *mB0;
    void *mB4;
    Obj71D0 *p71d0 = &D_01B071D0;
    Obj7750Elem *p7750 = &D_01B07750[0];
    Obj7750Elem *p7780 = p7750 + 1;
    u8 *p7090 = D_01B07090;
    Obj6EB0 *p6eb0 = &D_01B06EB0;
    register ObjB098 *s1 __asm__("$17") = s0->obj;
    Obj52C0 *p52c0 = &D_01B052C0;
    Obj7420 *p7420 = &D_01B07420;
    Obj7220 *p7220 = &p71d0->sub50;
    u8 *p5300 = D_01B05300;
    Obj5440 *p5440 = &D_01B05440;
    Obj7330 *p7330 = &D_01B07330;
    u8 *p7f90 = D_01B07F90;
    Obj80E0 *p80e0 = &D_01B080E0;
    u8 *p6df0 = D_01B06DF0;

    switch (s1->state) {
    case 0:
        s1->state++;
        break;
    case 1:
        break;

    case 100: {
        Msg70 *m = &m70;
        u8 *d10 = D_01B00D10;
        u8 *list;
        s32 i;
        m->c1.p4 = d10;
        m70.c1.w8 = D_01B00904;
        m70.c1.p0 = p7090;
        m70.c1.bC = 0;
        func_01B11B20(m);
        func_01B0A898(D_01B09DC0, p7090);
        {
            register void *p73 __asm__("$5") = p7330;
            m->p.p4 = d10;
            __asm__("" : "+r"(p73));
            m70.p.p0 = p73;
            func_01B15578(m);
        }
        m70.p.p0 = p7090;
        m70.p.p4 = (u8 *)p7420 - 0xD0;
        func_01B11998(m);
        p7330->f2C = 1.0f;
        m->p.p4 = d10;
        m70.p.p0 = p7750;
        func_01B160E0(m);
        m70.p.p0 = p7090;
        m70.p.p4 = &p7750->w20;
        func_01B11AB0(m);
        {
            void **m80 = &m70.m80.p0;
            m70.m80.pC = p7330;
            m70.m80.p0 = p7f90;
            m80[1] = d10;
            m80[2] = D_01B00AB0;
            m70.m80.p10 = p7750;
            m80[5] = D_01B00A50;
            func_01B16D98(m80);
        }
        m70.w1.p0 = p7090;
        m->w1.w4 = 0xB8;
        func_01B116C0(m);
        {
            register void *p54 __asm__("$5") = p5440;
            __asm__("" : "+r"(p54));
            m70.c2.p0 = p54;
            m->c2.p4 = D_01B00CF0;
            m70.c2.w8 = D_01B00904;
            m70.c2.wC = 0;
            m70.c2.b10 = 0;
            func_01B0E198(m);
        }
        func_01B0AD98(D_01B09BC8, p5440);
        list = func_001E4F58(0x10, &cntA0);
        for (i = 0; i < cntA0; list++, i++) {
            s32 id = *list;
            if (id != D_01B00904) {
                s32 n = p5440->count;
                s32 j;
                for (j = 0; j < n; j++) {
                    if (id == ((Elem5440 *)((u8 *)p5440 + j * 0x290))->w104) {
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
        s1->state++;
        /* fallthrough */
    }
    case 101: {
        Msg70 *m = &m70;
        u8 *d10 = D_01B00D10;
        m70.p.p0 = p7420;
        m->p.p4 = d10;
        func_01B15578(m);
        m->p.p4 = d10;
        p7420->f20 = -10.0f;
        p7420->f24 = -18.0f;
        p7420->f28 = D_01B1C128;
        p7420->f2C = 1.0f;
        m70.p.p0 = p7780;
        func_01B160E0(m);
        m70.p.pC = p7420;
        m->p.p4 = d10;
        p7780->w24 = -0x2000;
        m70.p.p10 = p7780;
        m->p.p14 = D_01B00A50;
        p7780->w20 = 0;
        p7780->w28 = 0;
        m70.p.p0 = p80e0;
        m70.p.p8 = p7f90;
        func_01B16D98(m);
        {
            register void *p7f __asm__("$2") = p7f90;
            __asm__("" : "+r"(p7f));
            m->p.p4 = d10;
            m70.p.p8 = p7f;
            m70.p.p0 = p7220;
            func_01B15A48(m);
        }
        p7220->f30[0] = p7420->f20;
        p7220->f30[1] = p7420->f24;
        p7220->f30[2] = p7420->f28;
        m->p.p4 = d10;
        m70.p.p8 = p80e0;
        m70.p.p0 = p71d0;
        func_01B15A48(m);
        {
            register void *p53 __asm__("$5") = p5300;
            __asm__("" : "+r"(p53));
            p71d0->f38 = -40.0f;
            p71d0->f30 = 0.0f;
            p71d0->f34 = 0.0f;
            m->f1.p4 = d10;
            m->f1.f8 = 600.0f;
            m70.f1.p0 = p53;
            func_01B0EEF8(m);
        }
        m70.p.p4 = 0;
        m70.p.p0 = p5300;
        func_01B0EAC8(m);
        m70.p.p4 = p7220;
        m70.p.p0 = p5300;
        func_01B0EA28(m);
        m70.p.p4 = p71d0;
        m70.p.p0 = p5300;
        func_01B0EA48(m);
        s1->w38 = 0;
        s1->state++;
        /* fallthrough */
    }
    case 102:
        if (s1->w38 >= 16) {
            s1->f1C = p71d0->f38;
            s1->f20 = 10.0f;
            __asm__ volatile("");
            s1->state++;
            s1->f24 = 10.0f;
            s1->w38 = 0;
        }
        break;
    case 103:
        p7220->f30[1] -= 1.0f;
        p71d0->f38 = (s1->f1C - s1->f20) + s1->f24;
        s1->f24 *= 0.9f;
        if (s1->w38 >= 20) {
            s1->w38 = 0;
            s1->state = 104;
        }
        break;
    case 104:
        if (s1->w38 >= 10) {
            s1->w38 = 0;
            s1->state++;
        }
        break;
    case 105: {
        Msg70 *m = &m70;
        m70.p.p0 = p6eb0;
        m->p.p4 = D_01B00D30;
        m->p.p8 = D_01B00A20;
        m->p.pC = D_01B00AB0;
        func_01B0FD50(m);
        p6eb0->f30 = 128.0f;
        p6eb0->f2C = 96.0f;
        __asm__ volatile("");
        m70.f3.p0 = p6eb0;
        m->f3.fC = 1.0f / 29.0f;
        p6eb0->f28 = 128.0f;
        p6eb0->f24 = 128.0f;
        p6eb0->f20 = 128.0f;
        p6eb0->f38 = 128.0f;
        p6eb0->f34 = 128.0f;
        p6eb0->w3C = 0;
        p6eb0->f60 = 1.0f;
        p6eb0->f64 = 1.0f;
        m70.f3.p4 = 0;
        __asm__ volatile("");
        m->f3.f8 = 1.0f / 29.0f;
        func_01B10410(m);
        {
            float z;
            p7420->f20 = 0.0f;
            z = p7420->f20;
            p71d0->f38 = -10.0f;
            p7220->f30[1] = -1.0f;
            p7220->f30[2] = -10.0f;
            p7420->f24 = -1.0f;
            p7420->f28 = -10.0f;
            p7220->f30[0] = z;
            p71d0->f30 = z;
            p71d0->f34 = z;
            s1->f1C = 60.0f;
            s1->f20 = 1.0f;
            vec40[0] = z;
            p7780->w24 = -0x1000;
            p7780->w28 = 0;
            vec40[1] = s1->f1C;
            vec40[2] = z;
            m70.p.p0 = p5300;
            m->p.p4 = vec40;
            __asm__ volatile("");
            p7780->w20 = 0;
            func_01B0ED18(m);
        }
        s1->state++;
        break;
    }
    case 106: {
        float t;
        vec40[0] = 0.0f;
        t = func_001ACED8() - 0.99f;
        {
            register Msg70 *m __asm__("$2") = &m70;
            register void *p53 __asm__("$5") = p5300;
            __asm__("" : "+r"(m), "+r"(p53));
            m70.p.p0 = p53;
            m->p.p4 = vec40;
            vec40[2] = 0.0f;
            vec40[1] = s1->f1C + (t * 10.0f * s1->f20);
            func_01B0ED18(m);
        }
        s1->f20 *= 0.98f;
        break;
    }

    case 150:
        s1->state = 151;
        /* fallthrough */
    case 151: {
        Msg70 *m = &m70;
        p80e0->b14C = 1;
        p7220->f30[1] = -20.0f;
        p7220->f30[2] = 0.0f;
        p7420->f20 = 15.0f;
        p7420->f24 = -1.0f;
        p7420->f28 = 0.0f;
        p71d0->f38 = -50.0f;
        p7220->f30[0] = 0.0f;
        p71d0->f30 = 0.0f;
        p71d0->f34 = 0.0f;
        s1->f24 = 0.0f;
        vec40[0] = 0.0f;
        m->p.p4 = vec40;
        p7780->w24 = -0x800;
        vec40[1] = s1->f24;
        p7780->w20 = 0;
        p7780->w28 = 0;
        vec40[2] = 0.0f;
        m70.p.p0 = p5300;
        func_01B0ED18(m);
        s1->w3C = 0;
        s1->state++;
        /* fallthrough */
    }
    case 152: {
        Msg70 *m = &m70;
        p7780->w20 -= 0x14;
        p7780->w24 += 0x80;
        m70.w1.p0 = p5300;
        s1->w3C -= 0x10;
        p71d0->f38 -= 0.3f;
        m70.w1.w4 = s1->w3C;
        func_01B0EC88(m);
        {
            register void *p53 __asm__("$5") = p5300;
            __asm__("" : "+r"(p53));
            vec40[0] = 0.0f;
            m->p.p4 = vec40;
            vec40[1] = s1->f24;
            m70.p.p0 = p53;
            vec40[2] = 0.0f;
            func_01B0ED18(m);
        }
        break;
    }

    case 160:
        s1->state = 161;
        /* fallthrough */
    case 161:
        s1->state++;
        break;
    case 162:
        break;

    case 200: {
        Msg70 *m;
        p7220->f30[2] = 0.0f;
        p7420->f24 = -2.0f;
        p7420->f28 = 0.0f;
        p7220->f30[0] = 0.0f;
        p7220->f30[1] = 0.0f;
        p7780->w20 = 0x800;
        p7780->w28 = 0;
        p7780->w24 = 0;
        p7420->f20 = 0.0f;
        switch (func_001AF358()) {
        case 0x016B0000:
        case 0x016B0001:
        case 0x016B0002:
        case 0x016B0003:
            p71d0->f30 = 0.0f;
            p71d0->f38 = 65.0f;
            break;
        default:
            p71d0->f30 = 0.0f;
            p71d0->f38 = 80.0f;
            break;
        }
        p71d0->f34 = 0.0f;
        __asm__ volatile("");
        {
            register s32 k1000 __asm__("$2") = 0x3E8;
            __asm__("" : "+r"(k1000));
            s1->w3C = k1000;
        }
        s1->f1C = 200.0f;
        s1->f20 = 40.0f;
        m = &m70;
        vec40[1] = 100.0f;
        m->p.p4 = vec40;
        vec40[0] = 0.0f;
        vec40[2] = 0.0f;
        {
            register void *p53 __asm__("$2") = p5300;
            __asm__("" : "+r"(p53));
            m70.p.p0 = p53;
            func_01B0ED18(m);
        }
        m70.w1.w4 = s1->w3C;
        m70.w1.p0 = p5300;
        func_01B0EC88(m);
        m70.f2.p0 = p5300;
        m->f2.f4 = 786.0f;
        m70.f2.w8 = 0;
        m70.f2.wC = 0;
        func_01B0EE68(m);
        s1->w38 = 0;
        s1->state++;
        break;
    }
    case 201:
        p7780->w20 -= 1;
        p7780->w24 += 0x48;
        break;
    case 202:
        break;

    case 180:
        s1->state = 181;
        /* fallthrough */
    case 181: {
        register float c07 __asm__("$f0");
        s1->f1C += 1.5f;
        s1->f20 -= 1.0f;
        s1->w3C -= 0x10;
        c07 = 0.7f;
        vec40[0] = s1->f1C;
        p7780->w20 -= 1;
        p7780->w24 += 0x48;
        p7220->f30[2] -= c07;
        vec40[1] = s1->f20;
        p7220->f30[1] -= c07;
        vec40[2] = 0.0f;
        break;
    }

    case 410: {
        Msg70 *m;
        p80e0->b14C = 0;
        p7220->p40 = D_01B00AB0;
        func_002DD0B0(p71d0->sub50.f30, p52c0->f20);
        m = &m70;
        p71d0->f38 = -40.0f;
        m->p.p4 = vec40;
        p7420->f24 = -14.0f;
        p7420->f28 = 0.0f;
        p7420->f20 = 0.0f;
        p7780->w20 = -0x3000;
        p7780->w24 = 0x1000;
        p7780->w28 = 0;
        p71d0->f30 = 0.0f;
        p71d0->f34 = 0.0f;
        vec40[0] = 0.0f;
        vec40[1] = 0.0f;
        vec40[2] = 0.0f;
        m70.p.p0 = p5300;
        func_01B0ED18(m);
        m70.f2.p0 = p5300;
        m->f2.f4 = 786.0f;
        m70.f2.w8 = 0;
        m70.f2.wC = 0;
        func_01B0EE68(m);
        m70.p.p4 = 0;
        m70.p.p0 = p5300;
        func_01B0EC88(m);
        s1->state++;
        break;
    }
    case 411:
        s1->w38 = 0;
        s1->state = 412;
        /* fallthrough */
    case 412:
        p71d0->f38 -= 1.0f;
        if (s1->w38 >= 40) {
            s1->state++;
        }
        break;
    case 413:
        break;

    case 400: {
        Msg70 *m = &m70;
        p71d0->f38 = -80.0f;
        m->p.p4 = vec40;
        p7420->f24 = -14.0f;
        p7420->f28 = 0.0f;
        p7420->f20 = 0.0f;
        p7780->w20 = -0x3000;
        p7780->w24 = 0x1000;
        p7780->w28 = 0;
        p71d0->f30 = 0.0f;
        p71d0->f34 = 0.0f;
        __asm__ volatile("" : : : "memory");
        vec40[0] = 0.0f;
        vec40[1] = 0.0f;
        vec40[2] = 0.0f;
        m70.p.p0 = p5300;
        func_01B0ED18(m);
        m70.f2.p0 = p5300;
        m->f2.f4 = 786.0f;
        m70.f2.w8 = 0;
        m70.f2.wC = 0;
        func_01B0EE68(m);
        m70.p.p4 = 0;
        m70.p.p0 = p5300;
        func_01B0EC88(m);
        m70.p.p0 = p5300;
        m70.p.p4 = p52c0;
        func_01B0EA28(m);
        s1->state++;
        break;
    }
    case 401: {
        Msg70 *m = &m70;
        m70.f2.p0 = p5300;
        m->f2.f4 = 0.9f;
        func_01B0EAE0(m);
        s1->state++;
        /* fallthrough */
    }
    case 402:
        p52c0->f34 += 7.0f;
        if (p52c0->w38 & 1) {
            p7220->p40 = D_01B00AB0;
            func_002DD0B0(p7220->f30, p52c0->f20);
            m70.p.p0 = p5300;
            m70.p.p4 = p7220;
            func_01B0EA28(&m70);
            s1->state++;
        }
        break;
    case 403:
        break;

    case 700: {
        register float *f80 __asm__("$16");
        m70.p.p0 = p5300;
        m70.p.p4 = 0;
        func_01B0EAE0(&m70);
        f80 = p71d0->sub50.f30;
        func_002DD0B0(f80, p6df0 + 0x20);
        {
            register Msg70 *m __asm__("$2") = &m70;
            m70.p.p0 = p7090;
            m->p.p4 = vec40;
            func_01B11998(m);
        }
        p7220->f30[1] = vec40[1] - 20.0f;
        func_002DCF48(mat00, (u8 *)p80e0 - 0xB0);
        func_002DCE08(&p7420->f20, mat00, f80);
        p7780->w20 = 0x2000;
        p7780->w24 = -0x1000;
        p7780->w28 = 0;
        p71d0->f38 = 150.0f;
        p71d0->f30 = 0.0f;
        s1->state++;
        __asm__ volatile("");
        p71d0->f34 = 0.0f;
        break;
    }
    case 701:
        break;

    case 10000:
        mA4 = p6eb0;
        func_01B103A8(&mA4);
        mA8 = p6eb0;
        func_01B0FDD8(&mA8);
        mAC = p5300;
        func_01B0F608(&mAC);
        mB0 = p5300;
        func_01B0F008(&mB0);
        mB4 = s0->p0;
        func_01B1ADC8(&mB4);
        break;
    }

    s1->w38++;
    s1->w34++;
}
