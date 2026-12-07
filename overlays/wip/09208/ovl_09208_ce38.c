/* Group 11 effect 09208. State controller at 0x01B0CE38. */
#include "common.h"
#ifndef NULL
#define NULL ((void *)0)
#endif

typedef struct {
    u8 pad00[0x18];
    u32 state;      /* 0x18 */
    float f1C;      /* 0x1C */
    float f20;      /* 0x20 */
    float f24;      /* 0x24 */
    float f28;      /* 0x28 */
    float f2C;      /* 0x2C */
    u8 pad30[4];
    s32 f34;        /* 0x34 */
    s32 f38;        /* 0x38 */
    s32 f3C;        /* 0x3C */
} ObjCE38;

typedef struct {
    void *node;
    ObjCE38 *obj;
} EffectUpdate;

typedef union {
    void *p[6];
    int w[6];
    float f[6];
    u8 b[24];
} CallMsg;

typedef struct {
    u8 pad00[0x30];
    float f30;
    float f34;
    float f38;
    u8 pad3C[4];
    void *p40;
    u8 pad44[0x0C];
} Obj8FE0; /* size 0x50 */

typedef struct {
    u8 pad00[0x20];
    float f20;
    float f24;
    float f28;
    float f2C;
} Obj9230;

typedef struct {
    u8 pad00[0x20];
    s32 w20;
    s32 w24;
    s32 w28;
    u8 pad2C[4];
} Obj9560; /* size 0x30 */

typedef struct {
    u8 pad00[0x20];
    float f20;
    float f24;
    float f28;
    float f2C;
    float f30;
    float f34;
    float f38;
    float f3C;
    u8 pad40[0x20];
    float f60;
    float f64;
} Obj8CC0;

typedef struct {
    u8 pad00[0x20];
    float f20[4];
    float f30;
    float f34;
    s32 w38;
} Obj70C0;

typedef struct {
    u8 pad00[0x114];
    int id;
    u8 pad118[0x290 - 0x118];
} Entry7240;

typedef struct {
    Entry7240 entries[9];
    u8 pad[0x1720 - 9 * 0x290];
    int count;
} Table7240;

extern float func_001ACED8(void);
extern int func_001AF358(void);
extern int func_001B4E18(int);
extern void func_001B5810(int, int);
extern u8 *func_001E4F58(int, int *);
extern void func_002DCE08(void *, void *, void *);
extern void func_002DCF48(void *, void *);
extern void func_002DD0B0(void *, void *);

extern void func_01B0C710(void *, void *);
extern void func_01B10380(void *);
extern void func_01B10C40(void *);
extern void func_01B10C60(void *);
extern void func_01B10CE0(void *);
extern void func_01B10CF8(void *);
extern void func_01B10EA0(void *);
extern void func_01B10F30(void *);
extern void func_01B11080(void *);
extern void func_01B11110(void *);
extern void func_01B11220(void *);
extern void func_01B11820(void *);
extern void func_01B11F68(void *);
extern void func_01B11FF0(void *);
extern void func_01B125C0(void *);
extern void func_01B12628(void *);
extern void func_01B138D8(void *);
extern void func_01B13BB0(void *);
extern void func_01B13CC8(void *);
extern void func_01B13D38(void *);
extern int func_01B17790(void *);
extern void func_01B17C60(void *);
extern void func_01B182F8(void *);
extern void func_01B18FB0(void *);
extern void func_01B1CFE0(void *);

extern int D_01B00904;
extern u8 D_01B00A20[];
extern u8 D_01B00A50[];
extern u8 D_01B00AB0[];
extern u8 D_01B00D10[];
extern u8 D_01B00D10_b[];
extern u8 D_01B00D30[];
extern u8 D_01B070C0[];
extern u8 D_01B07100[];
extern u8 D_01B07100_b[];
extern u8 D_01B07100_c[];
extern u8 D_01B07100_d[];
extern u8 D_01B07100_e[];
extern Table7240 D_01B07240;
extern u8 D_01B08C00[];
extern u8 D_01B08CC0[];
extern u8 D_01B08EA0[];
extern Obj8FE0 D_01B08FE0[2];
extern u8 D_01B09140[];
extern u8 D_01B09140_b[];
extern u8 D_01B09140_c[];
extern Obj9230 D_01B09230;
extern Obj9560 D_01B09560[2];
extern u8 D_01B09DA0[];
extern u8 D_01B09DA0_b[];
extern u8 D_01B09EF0[];
extern u8 D_01B09EF0_b[];
extern u8 D_01B0B9D8[];
extern float D_01B1E338;

void func_01B0CE38(EffectUpdate *update)
{
    struct {
        float mtx[16];      /* 0x00 */
        float vec[4];       /* 0x40 */
        u8 pad50[0x20];     /* 0x50 */
        union {
            CallMsg m0;     /* 0x70 */
            struct {
                u8 pad[0x10];
                CallMsg m1; /* 0x80 */
            } s;
            u8 pad_all[0x30];
        } u;
    } frame;
    int count;          /* 0xA0 */
    void *m2;           /* 0xA4 */
    void *m3;           /* 0xA8 */
    void *m4;           /* 0xAC */
    void *m5;           /* 0xB0 */
    void *m6;           /* 0xB4 */

    ObjCE38 *obj = update->obj;
    Obj9560 *p9560 = &D_01B09560[0];
    Obj8FE0 *p8fe0 = &D_01B08FE0[0];
    u8 *p8ea0 = D_01B08EA0;
    u8 *p8cc0 = D_01B08CC0;
    u8 *p70c0 = D_01B070C0;
    Obj9230 *p9230 = &D_01B09230;
    Obj9560 *p9590;
    Obj8FE0 *p9030;

    __asm__("" : "+r"(p9560), "+r"(p70c0));
    p9590 = p9560 + 1;
    p9030 = p8fe0 + 1;
#define R1(x) __asm__("" : : "r"(x))
#define R2(x) __asm__("" : : "r"(x), "r"(x))
#define R6(x) __asm__("" : : "r"(x), "r"(x), "r"(x), "r"(x), "r"(x), "r"(x))
#define R7(x) __asm__("" : : "r"(x), "r"(x), "r"(x), "r"(x), "r"(x), "r"(x), "r"(x))
#define R10(x) __asm__("" : : "r"(x), "r"(x), "r"(x), "r"(x), "r"(x), "r"(x), "r"(x), "r"(x), "r"(x), "r"(x))
#define R50(x) R10(x); R10(x); R10(x); R10(x); R10(x)
    /* $s0=p70c0, $s1=p8cc0, $s2=obj, $s3=p8ea0, $s4=p9560, $s5=p8fe0, $s6=p9230, $s7=p9030, $fp=p9590 */
    R50(p70c0); R50(p70c0); R50(p70c0); R50(p70c0); R10(p70c0); R10(p70c0);
    R50(p8cc0); R50(p8cc0); R10(p8cc0);
    R50(obj); R10(obj); R10(obj);
    R10(p8ea0); R10(p8ea0); R10(p8ea0); R10(p8ea0); R6(p8ea0);
    R10(p9560); R10(p9560); R10(p9560);
    R50(p8fe0); R10(p8fe0); R10(p8fe0); R10(p8fe0);
    R50(p9230); R6(p9230);
    R10(p9030); R10(p9030); R10(p9030);
    R2(p9590);

    switch (obj->state) {
    case 0:
        obj->state++;
        break;
    case 1:
        break;
    case 100: {
        int i;
        int j;
        int n;

        p70c0 = D_01B00D10;
        p8cc0 = (u8 *)&frame.u.m0;
        __asm__("" : "+r"(p8cc0));

        ((CallMsg *)p8cc0)->p[1] = p70c0;
        frame.u.m0.w[2] = D_01B00904;
        frame.u.m0.p[0] = p8ea0;
        frame.u.m0.b[12] = 0;
        func_01B13D38(p8cc0);

        func_01B0C710(D_01B0B9D8, p8ea0);

        ((CallMsg *)p8cc0)->p[1] = p70c0;
        frame.u.m0.p[0] = D_01B09140;
        func_01B17790(p8cc0);

        frame.u.m0.p[0] = p8ea0;
        frame.u.m0.p[1] = (u8 *)p9230 - 0xD0;
        func_01B13BB0(p8cc0);

        {
            u8 *t = D_01B09140_b;
            __asm__("" : "+r"(t));
            ((CallMsg *)p8cc0)->p[1] = p70c0;
            *(float *)(t + 0x2C) = 1.0f;
            frame.u.m0.p[0] = p9560;
            func_01B182F8(p8cc0);
        }

        frame.u.m0.p[0] = p8ea0;
        frame.u.m0.p[1] = (u8 *)p9560 + 0x20;
        func_01B13CC8(p8cc0);

        {
            CallMsg *m1 = &frame.u.s.m1;
            frame.u.s.m1.p[3] = D_01B09140_c;
            frame.u.s.m1.p[0] = D_01B09DA0;
            m1->p[2] = D_01B00AB0;
            frame.u.s.m1.p[4] = p9560;
            m1->p[1] = p70c0;
            m1->p[5] = D_01B00A50;
            func_01B18FB0(m1);
        }

        frame.u.m0.p[0] = p8ea0;
        ((CallMsg *)p8cc0)->w[1] = 0xB8;
        func_01B138D8(p8cc0);

        ((CallMsg *)p8cc0)->p[1] = p70c0;
        frame.u.m0.w[2] = D_01B00904;
        frame.u.m0.w[3] = 0;
        frame.u.m0.b[16] = 0;
        frame.u.m0.p[0] = &D_01B07240;
        func_01B10380(p8cc0);

        p70c0 = func_001E4F58(0x10, &count);
        for (i = 0; i < count; i++, p70c0++) {
            {
                s32 id = *p70c0;
                if (id != D_01B00904) {
                    n = D_01B07240.count;
                    for (j = 0; j < n; j++) {
                        if (id == ((Entry7240 *)((u8 *)&D_01B07240 + j * 0x290))->id) {
                            goto next_i;
                        }
                    }
                    switch (func_001B4E18(id)) {
                    case 0x106A:
                    case 0x10F8:
                    case 0x10FA:
                        break;
                    default:
                        func_001B5810(*p70c0, 0);
                        break;
                    }
                }
            }
        next_i:;
        }
        obj->state++;
        goto case_101_body;
    }
    case 101:
        p8cc0 = (u8 *)&frame.u.m0;
        __asm__("" : "+r"(p8cc0));
    case_101_body:
        p70c0 = D_01B00D10;
        frame.u.m0.p[0] = p9230;
        ((CallMsg *)p8cc0)->p[1] = p70c0;
        func_01B17790(p8cc0);

        {
            float z = D_01B1E338;
            ((CallMsg *)p8cc0)->p[1] = p70c0;
            p9230->f20 = -10.0f;
            p9230->f24 = -18.0f;
            p9230->f28 = z;
            p9230->f2C = 1.0f;
            frame.u.m0.p[0] = p9590;
            func_01B182F8(p8cc0);
        }

        p9590->w20 = 0;
        if (func_001AF358() == 0x024F000A) {
            p9590->w24 = -0x3000;
        } else {
            p9590->w24 = -0x2000;
        }

        p70c0 = D_01B00D10_b;
        frame.u.m0.p[3] = p9230;
        ((CallMsg *)p8cc0)->p[1] = p70c0;
        frame.u.m0.p[4] = p9590;
        ((CallMsg *)p8cc0)->p[5] = D_01B00A50;
        p9590->w28 = 0;
        frame.u.m0.p[0] = D_01B09EF0;
        frame.u.m0.p[2] = D_01B09DA0;
        func_01B18FB0(p8cc0);

        ((CallMsg *)p8cc0)->p[1] = p70c0;
        frame.u.m0.p[2] = D_01B09DA0_b;
        frame.u.m0.p[0] = p9030;
        func_01B17C60(p8cc0);

        {
            float x = p9230->f20;
            float y = p9230->f24;
            float z = p9230->f28;
            ((CallMsg *)p8cc0)->p[1] = p70c0;
            p9030->f30 = x;
            p9030->f34 = y;
            p9030->f38 = z;
            frame.u.m0.p[2] = D_01B09EF0_b;
            frame.u.m0.p[0] = p8fe0;
            func_01B17C60(p8cc0);
        }

        p8fe0->f38 = -40.0f;
        p8fe0->f30 = 0.0f;
        p8fe0->f34 = 0.0f;
        ((CallMsg *)p8cc0)->p[1] = p70c0;
        ((CallMsg *)p8cc0)->f[2] = 600.0f;
        frame.u.m0.p[0] = D_01B07100;
        func_01B11110(p8cc0);

        frame.u.m0.p[1] = NULL;
        frame.u.m0.p[0] = D_01B07100_b;
        func_01B10CE0(p8cc0);

        frame.u.m0.p[1] = p9030;
        frame.u.m0.p[0] = D_01B07100_c;
        func_01B10C40(p8cc0);

        frame.u.m0.p[1] = p8fe0;
        frame.u.m0.p[0] = D_01B07100_d;
        func_01B10C60(p8cc0);

        obj->f38 = 0;
        obj->state++;
    /* fallthrough */
    case 102:
        if (obj->f38 >= 16) {
            obj->f1C = p8fe0->f38;
            obj->f20 = 10.0f;
            obj->f24 = 10.0f;
            obj->f38 = 0;
            obj->state++;
        }
        break;
    case 103:
        p9030->f34 -= 1.0f;
        p8fe0->f38 = (obj->f1C - obj->f20) + obj->f24;
        obj->f24 *= 0.9f;
        if (obj->f38 >= 20) {
            obj->f38 = 0;
            obj->state = 104;
        }
        break;
    case 104:
        if (obj->f38 >= 10) {
            obj->f38 = 0;
            obj->state++;
        }
        break;
    case 105:
        p70c0 = (u8 *)&frame.u.m0;
        frame.u.m0.p[0] = p8cc0;
        ((CallMsg *)p70c0)->p[1] = D_01B00D30;
        ((CallMsg *)p70c0)->p[2] = D_01B00A20;
        ((CallMsg *)p70c0)->p[3] = D_01B00AB0;
        func_01B11F68(p70c0);

        ((Obj8CC0 *)p8cc0)->f30 = 128.0f;
        ((Obj8CC0 *)p8cc0)->f2C = 96.0f;
        frame.u.m0.p[0] = p8cc0;
        ((CallMsg *)p70c0)->f[3] = 1.0f / 29.0f;
        ((Obj8CC0 *)p8cc0)->f28 = 128.0f;
        ((Obj8CC0 *)p8cc0)->f24 = 128.0f;
        ((Obj8CC0 *)p8cc0)->f20 = 128.0f;
        ((Obj8CC0 *)p8cc0)->f38 = 128.0f;
        ((Obj8CC0 *)p8cc0)->f34 = 128.0f;
        ((Obj8CC0 *)p8cc0)->f3C = 0.0f;
        ((Obj8CC0 *)p8cc0)->f60 = 1.0f;
        ((Obj8CC0 *)p8cc0)->f64 = 1.0f;
        frame.u.m0.p[1] = NULL;
        ((CallMsg *)p70c0)->f[2] = 1.0f / 29.0f;
        func_01B12628(p70c0);

        {
            float z;
            p9230->f20 = 0.0f;
            z = p9230->f20;
            p8fe0->f38 = -10.0f;
            p9030->f34 = -1.0f;
            p9030->f38 = -10.0f;
            p9230->f24 = -1.0f;
            p9230->f28 = -10.0f;
            p9030->f30 = z;
            p8fe0->f30 = z;
            p8fe0->f34 = z;
            obj->f1C = 60.0f;
            obj->f20 = 1.0f;
            frame.vec[0] = z;
            p9590->w24 = -0x1000;
            p9590->w28 = 0;
            frame.vec[1] = obj->f1C;
            frame.vec[2] = z;
            frame.u.m0.p[0] = D_01B07100;
            ((CallMsg *)p70c0)->p[1] = frame.vec;
            p9590->w20 = 0;
            func_01B10F30(p70c0);
        }

        obj->state++;
        break;
    case 106: {
        float r;
        CallMsg *m0;
        frame.vec[0] = 0.0f;
        r = func_001ACED8() - 0.99f;
        frame.vec[1] = obj->f1C + r * 10.0f * obj->f20;
        frame.vec[2] = 0.0f;

        m0 = &frame.u.m0;
        frame.u.m0.p[0] = D_01B07100;
        m0->p[1] = frame.vec;
        func_01B10F30(m0);

        obj->f20 *= 0.98f;
        break;
    }
    case 150:
        obj->state = 151;
    /* fallthrough */
    case 151:
        *(s8 *)(D_01B09EF0 + 0x14C) = 1;
        p8cc0 = (u8 *)&frame.u.m0;
        __asm__("" : "+r"(p8cc0));
        p70c0 = (u8 *)frame.vec;
        p9030->f34 = -20.0f;
        p9030->f38 = 0.0f;
        p9230->f20 = 15.0f;
        p9230->f24 = -1.0f;
        p9230->f28 = 0.0f;
        p8fe0->f38 = -50.0f;
        p9030->f30 = 0.0f;
        p8fe0->f30 = 0.0f;
        p8fe0->f34 = 0.0f;
        obj->f24 = 0.0f;
        frame.vec[0] = 0.0f;
        ((CallMsg *)p8cc0)->p[1] = p70c0;
        p9590->w24 = -0x800;
        frame.vec[1] = obj->f24;
        p9590->w20 = 0;
        p9590->w28 = 0;
        frame.vec[2] = 0.0f;
        frame.u.m0.p[0] = D_01B07100;
        func_01B10F30(p8cc0);

        obj->f3C = 0;
        obj->state++;
        goto case_152_body;
    case 152:
        p8cc0 = (u8 *)&frame.u.m0;
        __asm__("" : "+r"(p8cc0));
        p70c0 = (u8 *)frame.vec;
    case_152_body:
        p9590->w20 -= 0x14;
        p9590->w24 += 0x80;
        p8fe0->f38 -= 0.3f;
        obj->f3C -= 0x10;

        frame.u.m0.p[0] = D_01B07100_b;
        frame.u.m0.w[1] = obj->f3C;
        func_01B10EA0(&frame.u.m0);

        frame.vec[0] = 0.0f;
        frame.vec[1] = obj->f24;
        frame.vec[2] = 0.0f;

        frame.u.m0.p[0] = D_01B07100_c;
        ((CallMsg *)p8cc0)->p[1] = p70c0;
        func_01B10F30(p8cc0);
        break;
    case 160:
        obj->state = 161;
    /* fallthrough */
    case 161:
        obj->state++;
        break;
    case 162:
        break;
    case 200: {
        int id;
        p70c0 = (u8 *)&frame.u.m0;
        p9030->f34 = -25.0f;
        p9030->f38 = 0.0f;
        p9230->f24 = -4.0f;
        p9230->f28 = 0.0f;
        p8fe0->f30 = 10.0f;
        p8fe0->f34 = -10.0f;
        p9590->w28 = 0;
        p9590->w20 = 0;
        p9590->w24 = 0;
        p9030->f30 = 0.0f;
        obj->f3C = 1000;
        p9230->f20 = 0.0f;
        obj->f1C = 200.0f;
        obj->f20 = 80.0f;
        ((CallMsg *)p70c0)->p[1] = frame.vec;
        frame.vec[0] = 0.0f;
        frame.vec[1] = 100.0f;
        frame.vec[2] = 0.0f;
        frame.u.m0.p[0] = D_01B07100;
        func_01B10F30(p70c0);

        frame.u.m0.p[0] = D_01B07100_b;
        frame.u.m0.w[1] = obj->f3C;
        func_01B10EA0(p70c0);

        frame.u.m0.p[0] = D_01B07100_c;
        ((CallMsg *)p70c0)->f[1] = 786.0f;
        frame.u.m0.w[2] = 0;
        frame.u.m0.w[3] = 0;
        func_01B11080(p70c0);

        id = func_001AF358();
        if (id != 0x024B0005) {
            if (id == 0x024F000A) {
                p8fe0->f38 = 70.0f;
                obj->f28 = 0.15f;
                obj->f2C = 0.4f;
            } else {
                p8fe0->f38 = 100.0f;
                obj->f2C = 0.8f;
                obj->f28 = 0.0f;
            }
        } else {
            p8fe0->f38 = 100.0f;
            obj->f28 = 0.15f;
            obj->f2C = 0.5f;
        }
        obj->f38 = 0;
        obj->state++;
        break;
    }
    case 201:
        p9030->f34 -= obj->f28;
        p9030->f38 -= obj->f2C;
        p8fe0->f38 -= obj->f2C;
        break;
    case 202:
        break;
    case 180:
        obj->state = 181;
    /* fallthrough */
    case 181:
        obj->f1C += 1.5f;
        obj->f20 -= 1.0f;
        frame.vec[0] = obj->f1C;
        frame.vec[1] = obj->f20;
        frame.vec[2] = 0.0f;
        obj->f3C -= 0x10;
        p9030->f34 -= obj->f28;
        p9030->f38 -= obj->f2C;
        p9230->f28 -= obj->f2C;
        break;
    case 410:
        *(s8 *)(D_01B09EF0 + 0x14C) = 0;
        p9030->p40 = D_01B00AB0;
        func_002DD0B0((u8 *)p8fe0 + 0x80, p70c0 + 0x20);

        p70c0 = (u8 *)&frame.u.m0;
        p8fe0->f38 = -40.0f;
        ((CallMsg *)p70c0)->p[1] = frame.vec;
        p9230->f24 = -14.0f;
        p9230->f28 = 0.0f;
        p9230->f20 = 0.0f;
        p9590->w20 = -0x3000;
        p9590->w24 = 0x1000;
        p9590->w28 = 0;
        p8fe0->f30 = 0.0f;
        p8fe0->f34 = 0.0f;
        frame.vec[0] = 0.0f;
        frame.vec[1] = 0.0f;
        frame.vec[2] = 0.0f;
        frame.u.m0.p[0] = D_01B07100;
        func_01B10F30(p70c0);

        frame.u.m0.p[0] = D_01B07100_b;
        ((CallMsg *)p70c0)->f[1] = 786.0f;
        frame.u.m0.w[2] = 0;
        frame.u.m0.w[3] = 0;
        func_01B11080(p70c0);

        frame.u.m0.p[1] = NULL;
        frame.u.m0.p[0] = D_01B07100_c;
        func_01B10EA0(p70c0);

        obj->state++;
        break;
    case 411:
        obj->f38 = 0;
        obj->state = 412;
    /* fallthrough */
    case 412:
        p8fe0->f38 -= 1.0f;
        if (obj->f38 >= 40) {
            obj->state++;
        }
        break;
    case 413:
        break;
    case 400: {
        int id;
        p9590->w20 = -0x3000;
        p9590->w24 = 0x1000;
        p9590->w28 = 0;
        id = func_001AF358();
        p8cc0 = (u8 *)&frame.u.m0;
        if (id == 0x024B0005 || id == 0x024F000A) {
            p8fe0->f38 = -40.0f;
            p9230->f24 = -14.0f;
            p9230->f28 = 0.0f;
            p9230->f20 = 0.0f;
            p8fe0->f30 = 0.0f;
            p8fe0->f34 = 0.0f;

            ((CallMsg *)p8cc0)->f[1] = 400.0f;
            frame.u.m0.p[0] = D_01B07100;
            frame.u.m0.w[2] = 0;
            frame.u.m0.w[3] = 0;
            func_01B11080(p8cc0);
        } else {
            p8fe0->f38 = -80.0f;
            p9230->f24 = -14.0f;
            p9230->f28 = 0.0f;
            p9230->f20 = 0.0f;
            p8fe0->f30 = 0.0f;
            p8fe0->f34 = 0.0f;

            ((CallMsg *)p8cc0)->f[1] = 786.0f;
            frame.u.m0.p[0] = D_01B07100;
            frame.u.m0.w[2] = 0;
            frame.u.m0.w[3] = 0;
            func_01B11080(p8cc0);
        }
        frame.vec[0] = 0.0f;
        ((CallMsg *)p8cc0)->p[1] = frame.vec;
        frame.vec[1] = 0.0f;
        frame.vec[2] = 0.0f;
        frame.u.m0.p[0] = D_01B07100_b;
        func_01B10F30(p8cc0);

        frame.u.m0.p[1] = NULL;
        frame.u.m0.p[0] = D_01B07100_c;
        func_01B10EA0(p8cc0);

        frame.u.m0.p[1] = p70c0;
        frame.u.m0.p[0] = D_01B07100_d;
        func_01B10C40(p8cc0);

        obj->state++;
        break;
    }
    case 401: {
        CallMsg *m0 = &frame.u.m0;
        frame.u.m0.p[0] = D_01B07100;
        m0->f[1] = 0.9f;
        func_01B10CF8(m0);

        obj->state++;
    }
    /* fallthrough */
    case 402:
        ((Obj70C0 *)p70c0)->f34 += 13.0f;
        if (((Obj70C0 *)p70c0)->w38 & 1) {
            p9030->p40 = D_01B00AB0;
            func_002DD0B0(&p9030->f30, p70c0 + 0x20);

            frame.u.m0.p[0] = D_01B07100_e;
            frame.u.m0.p[1] = p9030;
            func_01B10C40(&frame.u.m0);
            __asm__ volatile("");

            obj->state++;
        }
        break;
    case 403:
        break;
    case 700:
        frame.u.m0.p[0] = D_01B07100;
        frame.u.m0.p[1] = NULL;
        func_01B10CF8(&frame.u.m0);

        p70c0 = (u8 *)p8fe0 + 0x80;
        {
            u8 *t = D_01B08C00;
            __asm__("" : "+r"(t));
            func_002DD0B0(p70c0, t + 0x20);
        }

        p8cc0 = (u8 *)&frame.u.m0;
        frame.u.m0.p[0] = p8ea0;
        ((CallMsg *)p8cc0)->p[1] = frame.vec;
        func_01B13BB0(p8cc0);

        p9030->f34 = frame.vec[1] - 20.0f;
        {
            u8 *t = D_01B09EF0;
            __asm__("" : "+r"(t));
            func_002DCF48(frame.mtx, t - 0xB0);
        }
        func_002DCE08(&p9230->f20, frame.mtx, p70c0);

        p9590->w28 = 0;
        p8fe0->p40 = D_01B09DA0;
        p9030->f38 = -400.0f;
        p9030->p40 = D_01B09DA0;
        p9030->f30 = 50.0f;
        p9030->f34 = 0.0f;
        p9590->w20 = 0;
        p9590->w24 = 0;

        switch (func_001AF358()) {
        case 0x02370000:
            p8fe0->f30 = -20.0f;
            p8fe0->f34 = -100.0f;
            p8fe0->f38 = 200.0f;
            break;
        case 0x02380000:
            p8fe0->f30 = -200.0f;
            p8fe0->f34 = -100.0f;
            p8fe0->f38 = 200.0f;
            break;
        case 0x024F000A:
            p8fe0->f30 = -20.0f;
            p8fe0->f34 = -50.0f;
            p8fe0->f38 = 50.0f;
            break;
        default:
            p8fe0->f30 = -20.0f;
            p8fe0->f34 = -50.0f;
            p8fe0->f38 = 100.0f;
            break;
        }
        if (func_001AF358() == 0x02380000) {
            frame.u.m0.p[0] = D_01B07100_b;
            ((CallMsg *)p8cc0)->w[1] = 0x800;
            func_01B10EA0(p8cc0);
        } else {
            frame.u.m0.p[0] = D_01B07100_c;
            ((CallMsg *)p8cc0)->w[1] = 0x200;
            func_01B10EA0(p8cc0);
        }
        obj->state++;
        break;
    case 701:
        break;
    case 10000:
        m2 = p8cc0;
        func_01B125C0(&m2);
        m3 = p8cc0;
        func_01B11FF0(&m3);
        m4 = D_01B07100;
        func_01B11820(&m4);
        m5 = D_01B07100_b;
        func_01B11220(&m5);
        m6 = update->node;
        func_01B1CFE0(&m6);
        break;
    }

    obj->f38++;
    obj->f34++;
}
