#include "common.h"

typedef struct {
    u8 pad00[0x18];
    u32 state;
    u8 pad1C[0x18];
    int f34;
    int f38;
} ObjAA28;

typedef struct {
    void *f00;
    ObjAA28 *obj;
} MsgAA28;

typedef union {
    void *p[6];
    int w[6];
    float f[6];
    u8 b[24];
} CallMsg;

typedef struct {
    u8 pad00[0x114];
    int id;
    u8 pad118[0x290 - 0x118];
} Entry5450;

typedef struct {
    Entry5450 entries[9];
    u8 pad[0x1720 - 9 * 0x290];
    int count;
} Table5450;

extern int D_01B00908;
extern u8 D_01B00A60[];
extern u8 D_01B00AC0[];
extern u8 D_01B00D00[];
extern u8 D_01B00D20[];
extern u8 D_01B00D60[];
extern u8 D_01B052D0[];
extern u8 D_01B05310[];
extern u8 D_01B05450[];
extern u8 D_01B06BF0[];
extern u8 D_01B06D50[];
extern u8 D_01B06E10[];
extern u8 D_01B070B0[];
extern u8 D_01B071A0[];
extern u8 D_01B071F0[];
extern u8 D_01B07350[];
extern u8 D_01B07440[];
extern u8 D_01B07770[];
extern u8 D_01B077A0[];
extern u8 D_01B07FB0[];
extern u8 D_01B08100[];
extern u8 D_01B09BE8[];

extern u8 D_01B07350_b[];
extern u8 D_01B07350_c[];
extern u8 D_01B07770_b[];
extern u8 D_01B07770_c[];
extern u8 D_01B07FB0_b[];
extern u8 D_01B07FB0_c[];
extern u8 D_01B07FB0_d[];
extern u8 D_01B08100_b[];
extern u8 D_01B08100_c[];
extern u8 D_01B077A0_b[];
extern u8 D_01B077A0_c[];
extern u8 D_01B05450_b[];
extern u8 D_01B071A0_b[];
extern float D_01B1B3F8;

extern int func_001AF358(void);
extern int func_001B4E18(int);
extern void func_001B5810(int, int);
extern u8 *func_001E4F58(int, int *);
extern void func_002DCE08(void *, void *, void *);
extern void func_002DCF48(void *, void *);
extern void func_002DD0B0(void *, void *);

extern void func_01B0A6C0(void *, void *);
extern void func_01B0CF90(void *);
extern void func_01B0D438(void *);
extern void func_01B0DCF8(void *);
extern void func_01B0DD18(void *);
extern void func_01B0DD98(void *);
extern void func_01B0DDB0(void *);
extern void func_01B0DF58(void *);
extern void func_01B0DFE8(void *);
extern void func_01B0E138(void *);
extern void func_01B0E1C8(void *);
extern void func_01B0E2D8(void *);
extern void func_01B0E8D8(void *);
extern void func_01B10C68(void *);
extern void func_01B10D80(void *);
extern void func_01B10DF0(void *);
extern void func_01B13B90(void *);
extern void func_01B13CC0(void *);
extern void func_01B14848(void *);
extern void func_01B14D18(void *);
extern void func_01B153B0(void *);
extern void func_01B16068(void *);
extern void func_01B1A098(void *);

void func_01B0AA28(MsgAA28 *a0)
{
    struct {
        float mtx[16];
        float vec[4];
        u8 pad50[0x20];
        union {
            CallMsg m0;
            struct {
                u8 pad[0x10];
                CallMsg m1;
            } s;
            u8 pad_all[0x30];
        } u;
        int count;
        void *m2;
        void *m3;
        void *m4;
    } frame;
    u8 *p71f0 = D_01B071F0;
    u8 *p7440 = D_01B07440;
    u8 *r3 = D_01B070B0;
    u8 *r1 = D_01B06D50;
    u8 *p5310 = D_01B05310;
    u8 *r2 = D_01B052D0;
    ObjAA28 *obj = a0->obj;
    u8 *p7240 = p71f0 + 0x50;
    __asm__("" : "+r"(p5310), "+r"(r3));
    __asm__("" : : "r"(a0), "r"(a0), "r"(a0), "r"(a0), "r"(a0), "r"(a0), "r"(a0), "r"(a0), "r"(a0), "r"(a0));
    __asm__("" : : "r"(a0), "r"(a0), "r"(a0), "r"(a0), "r"(a0), "r"(a0), "r"(a0), "r"(a0), "r"(a0), "r"(a0));
    __asm__("" : : "r"(a0), "r"(a0), "r"(a0), "r"(a0), "r"(a0), "r"(a0), "r"(a0), "r"(a0), "r"(a0), "r"(a0));
    __asm__("" : : "r"(a0), "r"(a0), "r"(a0), "r"(a0), "r"(a0), "r"(a0), "r"(a0), "r"(a0), "r"(a0), "r"(a0));
    __asm__("" : : "r"(a0), "r"(a0), "r"(a0), "r"(a0), "r"(a0), "r"(a0), "r"(a0), "r"(a0), "r"(a0), "r"(a0));
    __asm__("" : : "r"(r1), "r"(r1), "r"(r1), "r"(r1), "r"(r1), "r"(r1), "r"(r1), "r"(r1), "r"(r1), "r"(r1));
    __asm__("" : : "r"(r1), "r"(r1), "r"(r1), "r"(r1), "r"(r1), "r"(r1), "r"(r1), "r"(r1), "r"(r1), "r"(r1));
    __asm__("" : : "r"(r1), "r"(r1), "r"(r1), "r"(r1), "r"(r1), "r"(r1), "r"(r1), "r"(r1), "r"(r1), "r"(r1));
    __asm__("" : : "r"(r1), "r"(r1), "r"(r1), "r"(r1), "r"(r1), "r"(r1), "r"(r1), "r"(r1), "r"(r1), "r"(r1));
    __asm__("" : : "r"(r2), "r"(r2), "r"(r2), "r"(r2), "r"(r2), "r"(r2), "r"(r2), "r"(r2), "r"(r2), "r"(r2));
    __asm__("" : : "r"(r2), "r"(r2), "r"(r2), "r"(r2), "r"(r2), "r"(r2), "r"(r2), "r"(r2), "r"(r2), "r"(r2));
    __asm__("" : : "r"(r2), "r"(r2), "r"(r2), "r"(r2), "r"(r2), "r"(r2), "r"(r2), "r"(r2), "r"(r2), "r"(r2));
    __asm__("" : : "r"(r2), "r"(r2), "r"(r2), "r"(r2), "r"(r2), "r"(r2), "r"(r2), "r"(r2), "r"(r2), "r"(r2));
    __asm__("" : : "r"(r3), "r"(r3), "r"(r3), "r"(r3), "r"(r3), "r"(r3), "r"(r3), "r"(r3), "r"(r3), "r"(r3));
    __asm__("" : : "r"(r3), "r"(r3), "r"(r3), "r"(r3), "r"(r3), "r"(r3), "r"(r3), "r"(r3), "r"(r3), "r"(r3));
    __asm__("" : : "r"(obj), "r"(obj), "r"(obj), "r"(obj), "r"(obj), "r"(obj));
    __asm__("" : : "r"(p71f0), "r"(p71f0), "r"(p71f0), "r"(p71f0), "r"(p71f0));
    __asm__("" : : "r"(p7440), "r"(p7440));


    switch (obj->state) {
    case 0:
        obj->state = 1;
        break;
    case 1:
        break;
    case 410: {
        u8 *p;
        int i;
        int j;
        int n;

        a0 = (MsgAA28 *)&frame.u.m0;
        r2 = D_01B00D20;

        frame.u.m0.p[0] = r3;
        ((CallMsg *)a0)->p[1] = r2;
        frame.u.m0.w[2] = D_01B00908;
        frame.u.m0.b[12] = 0;
        func_01B10DF0(a0);

        func_01B0A6C0(D_01B09BE8, r3);

        frame.u.m0.p[0] = D_01B07350;
        ((CallMsg *)a0)->p[1] = r2;
        func_01B14848(a0);

        frame.u.m0.p[0] = r3;
        frame.u.m0.p[1] = p7440 - 0xD0;
        func_01B10C68(a0);

        {
            u8 *t = D_01B07350_b;
            __asm__("" : "+r"(t));
            *(float *)(t + 0x2C) = 1.0f;
        }

        frame.u.m0.p[0] = D_01B07770;
        ((CallMsg *)a0)->p[1] = r2;
        func_01B153B0(a0);

        {
            u8 *t = D_01B07770_b;
            __asm__("" : "+r"(t));
            frame.u.m0.p[0] = r3;
            frame.u.m0.p[1] = t + 0x20;
            func_01B10D80(a0);
        }

        {
            CallMsg *m1 = &frame.u.s.m1;
            r3 = D_01B00A60;
            m1->p[0] = D_01B07FB0;
            m1->p[1] = r2;
            m1->p[2] = D_01B00AC0;
            m1->p[3] = D_01B07350_c;
            m1->p[4] = D_01B07770_c;
            m1->p[5] = r3;
            func_01B16068(m1);
        }

        frame.u.m0.p[0] = r1;
        ((CallMsg *)a0)->p[1] = D_01B00D60;
        func_01B13B90(a0);

        *(float *)(r1 + 0x30) = 0.5f;
        *(float *)(r1 + 0x34) = *(float *)(r1 + 0x38) = *(float *)(r1 + 0x60) =
            *(float *)(r1 + 0x64) = *(float *)(r1 + 0x68) = *(float *)(r1 + 0x6C) = 0.5f;

        frame.u.m0.p[0] = r1;
        frame.u.m0.p[1] = 0;
        ((CallMsg *)a0)->f[2] = 1.0f;
        func_01B13CC0(a0);

        r1 = D_01B00D00;
        frame.u.m0.p[0] = D_01B05450;
        ((CallMsg *)a0)->p[1] = r1;
        frame.u.m0.w[2] = D_01B00908;
        frame.u.m0.w[3] = 0;
        frame.u.m0.b[16] = 0;
        func_01B0D438(a0);

        frame.u.m0.p[0] = D_01B06E10;
        ((CallMsg *)a0)->p[1] = r2;
        frame.u.m0.p[2] = D_01B05450_b;
        func_01B0CF90(a0);

        frame.u.m0.p[0] = D_01B071A0;
        ((CallMsg *)a0)->p[1] = r1;
        frame.u.m0.p[2] = D_01B06BF0;
        func_01B14D18(a0);

        {
            u8 *t = D_01B071A0_b;
            *(float *)(t + 0x30) = -0.55f;
            *(float *)(t + 0x34) = 15.0f;
            *(float *)(t + 0x38) = -0.1f;
        }

        frame.u.m0.p[0] = p7440;
        ((CallMsg *)a0)->p[1] = r2;
        func_01B14848(a0);

        *(float *)(p7440 + 0x20) = -10.0f;
        *(float *)(p7440 + 0x24) = -18.0f;
        *(float *)(p7440 + 0x28) = D_01B1B3F8;
        *(float *)(p7440 + 0x2C) = 1.0f;

        frame.u.m0.p[0] = D_01B077A0;
        ((CallMsg *)a0)->p[1] = r2;
        func_01B153B0(a0);

        {
            u8 *t = D_01B077A0_b;
            *(int *)(t + 0x20) = 0;
            *(int *)(t + 0x24) = -0x2000;
            *(int *)(t + 0x28) = 0;
            frame.u.m0.p[0] = D_01B08100;
            ((CallMsg *)a0)->p[1] = r2;
            frame.u.m0.p[2] = D_01B07FB0_b;
            frame.u.m0.p[3] = p7440;
            frame.u.m0.p[4] = t;
            ((CallMsg *)a0)->p[5] = r3;
            func_01B16068(a0);
        }



        frame.u.m0.p[0] = p7240;
        ((CallMsg *)a0)->p[1] = r2;
        frame.u.m0.p[2] = D_01B07FB0_c;
        func_01B14D18(a0);

        *(float *)(p7240 + 0x30) = *(float *)(p7440 + 0x20);
        *(float *)(p7240 + 0x34) = *(float *)(p7440 + 0x24);
        *(float *)(p7240 + 0x38) = *(float *)(p7440 + 0x28);

        frame.u.m0.p[0] = p71f0;
        ((CallMsg *)a0)->p[1] = r2;
        frame.u.m0.p[2] = D_01B08100_b;
        func_01B14D18(a0);

        *(float *)(p71f0 + 0x30) = 0.0f;
        *(float *)(p71f0 + 0x34) = 0.0f;
        *(float *)(p71f0 + 0x38) = -40.0f;

        frame.u.m0.p[0] = p5310;
        ((CallMsg *)a0)->p[1] = r2;
        ((CallMsg *)a0)->f[2] = 786.0f;
        func_01B0E1C8(a0);

        frame.u.m0.p[0] = p5310;
        frame.u.m0.p[1] = 0;
        func_01B0DD98(a0);

        frame.u.m0.p[0] = p5310;
        frame.u.m0.p[1] = p7240;
        func_01B0DCF8(a0);

        frame.u.m0.p[0] = p5310;
        frame.u.m0.p[1] = p71f0;
        func_01B0DD18(a0);

        {
            u8 *t = D_01B08100_c;
            __asm__("" : "+r"(t));
            *(u8 *)(t + 0x14C) = 0;
        }
        *(float *)(p7240 + 0x30) = -2.0453100204467773f;
        *(float *)(p7240 + 0x34) = -35.29838562011719f;
        *(float *)(p7240 + 0x38) = 11.155029296875f;
        *(void **)(p7240 + 0x40) = D_01B07FB0_d;
        *(float *)(p7440 + 0x20) = 0.0f;
        *(float *)(p7440 + 0x24) = -14.0f;
        *(float *)(p7440 + 0x28) = 0.0f;
        {
            u8 *t = D_01B077A0_c;
            *(int *)(t + 0x20) = -0x3000;
            *(int *)(t + 0x24) = 0x1000;
            *(int *)(t + 0x28) = 0;
        }
        *(float *)(p71f0 + 0x30) = 0.0f;
        *(float *)(p71f0 + 0x34) = 0.0f;
        *(float *)(p71f0 + 0x38) = -40.0f;

        p = func_001E4F58(16, &frame.count);
        for (i = 0; i < frame.count; i++, p++) {
            if (*p == D_01B00908) {
                continue;
            }
            n = ((Table5450 *)D_01B05450)->count;
            for (j = 0; j < n; j++) {
                u8 *base = D_01B05450;
                __asm__ volatile("" : "+r"(base));
                if (*p == *(int *)(base + j * 0x290 + 0x114)) {
                    goto next_i;
                }
            }
            switch (func_001B4E18(*p)) {
            case 4202:
            case 4344:
            case 4346:
                break;
            default:
                func_001B5810(*p, 0);
                break;
            }
        next_i:;
        }
        obj->state++;
    }
    case 411:
        obj->f38 = 0;
        obj->state++;
    case 412:
        *(float *)(p71f0 + 0x38) -= 1.0f;
        if (obj->f38 >= 40) {
            obj->state++;
        }
        break;
    case 413:
        break;
    case 400: {
        int id;
        {
            register u8 *t __asm__("$4") = D_01B077A0;
            register int v0 __asm__("$2") = -0x3000;
            register int v1 __asm__("$3") = 0x1000;
            __asm__("" : "+r"(t), "+r"(v0), "+r"(v1));
            *(int *)(t + 0x20) = v0;
            *(int *)(t + 0x24) = v1;
            *(int *)(t + 0x28) = 0;
        }
        id = func_001AF358();
        if (id == 0x024B0005 || id == 0x024F000A) {
            register float f0 __asm__("$f0") = -14.0f;
            register float f1 __asm__("$f1") = -40.0f;
            a0 = (MsgAA28 *)&frame.u.m0;
            __asm__("" : "+f"(f1), "+f"(f0));
            *(float *)(p71f0 + 0x38) = f1;
            *(float *)(p7440 + 0x24) = f0;
            *(float *)(p7440 + 0x28) = 0.0f;
            *(float *)(p7440 + 0x20) = 0.0f;
            __asm__("" : : "m"(*(float *)(p7440 + 0x20)));
            {
                float f2 = 400.0f;
                __asm__("" : "+f"(f2));
                *(float *)(p71f0 + 0x30) = 0.0f;
                *(float *)(p71f0 + 0x34) = 0.0f;
                ((CallMsg *)a0)->f[1] = f2;
            }
            frame.u.m0.p[0] = p5310;
            frame.u.m0.w[2] = 0;
            frame.u.m0.w[3] = 0;
            func_01B0E138(a0);
        } else {
            register float f0 __asm__("$f0") = -14.0f;
            register float f1 __asm__("$f1") = -80.0f;
            a0 = (MsgAA28 *)&frame.u.m0;
            __asm__("" : "+f"(f1), "+f"(f0));
            *(float *)(p71f0 + 0x38) = f1;
            *(float *)(p7440 + 0x24) = f0;
            *(float *)(p7440 + 0x28) = 0.0f;
            *(float *)(p7440 + 0x20) = 0.0f;
            __asm__("" : : "m"(*(float *)(p7440 + 0x20)));
            {
                float f2 = 786.0f;
                __asm__("" : "+f"(f2));
                *(float *)(p71f0 + 0x30) = 0.0f;
                *(float *)(p71f0 + 0x34) = 0.0f;
                ((CallMsg *)a0)->f[1] = f2;
            }
            frame.u.m0.p[0] = p5310;
            frame.u.m0.w[2] = 0;
            frame.u.m0.w[3] = 0;
            func_01B0E138(a0);
        }
        frame.vec[0] = 0.0f;
        ((CallMsg *)a0)->p[1] = frame.vec;
        __asm__("" : : "m"(frame.vec[0]), "m"(frame.u.m0.p[1]));
        frame.vec[1] = 0.0f;
        frame.vec[2] = 0.0f;
        frame.u.m0.p[0] = p5310;
        func_01B0DFE8(a0);

        frame.u.m0.p[0] = p5310;
        frame.u.m0.p[1] = 0;
        func_01B0DF58(a0);

        frame.u.m0.p[0] = p5310;
        frame.u.m0.p[1] = r2;
        func_01B0DCF8(a0);

        obj->state++;
        break;
    }
    case 401: {
        CallMsg *m = &frame.u.m0;
        m->p[0] = p5310;
        m->f[1] = 0.9f;
        func_01B0DDB0(m);
        obj->state++;
    }
    case 402:
        *(float *)(r2 + 0x34) += 7.0f;
        if (*(int *)(r2 + 0x38) & 1) {
            *(void **)(p7240 + 0x40) = D_01B00AC0;
            func_002DD0B0(p7240 + 0x30, r2 + 0x20);
            frame.u.m0.p[0] = p5310;
            frame.u.m0.p[1] = p7240;
            func_01B0DCF8(&frame.u.m0);
            obj->state++;
        }
        break;
    case 403:
        break;
    case 700:
        frame.u.m0.p[0] = p5310;
        frame.u.m0.p[1] = 0;
        {
            CallMsg *m_first = &frame.u.m0;
            __asm__ volatile("" : "+r"(m_first));
            func_01B0DDB0(m_first);
        }

        a0 = (MsgAA28 *)(p71f0 + 0x80);
        {
            register u8 *t __asm__("$6") = D_01B06E10;
            __asm__("" : "+r"(t));
            func_002DD0B0(a0, t + 0x20);
        }

        r1 = (u8 *)&frame.u.m0;
        frame.u.m0.p[0] = r3;
        ((CallMsg *)r1)->p[1] = frame.vec;
        func_01B10C68(r1);

        *(float *)(p7240 + 0x34) = frame.vec[1] - 20.0f;
        {
            register u8 *t __asm__("$2") = D_01B08100;
            __asm__("" : "+r"(t));
            func_002DCF48(frame.mtx, t - 0xB0);
        }
        func_002DCE08(p7440 + 0x20, frame.mtx, a0);

        {
            register u8 *t7fb0 __asm__("$4") = D_01B07FB0;
            register u8 *t77a0 __asm__("$3") = D_01B077A0;
            __asm__("" : "+r"(t7fb0), "+r"(t77a0));
            *(void **)(p71f0 + 0x40) = t7fb0;
            *(int *)(t77a0 + 0x28) = 0;
            *(float *)(p7240 + 0x38) = -400.0f;
            *(void **)(p7240 + 0x40) = t7fb0;
            *(float *)(p7240 + 0x30) = 50.0f;
            *(float *)(p7240 + 0x34) = 0.0f;
            *(int *)(t77a0 + 0x20) = 0;
            *(int *)(t77a0 + 0x24) = 0;
        }

        switch (func_001AF358()) {
        case 0x02370000:
            *(float *)(p71f0 + 0x30) = -20.0f;
            *(float *)(p71f0 + 0x34) = -100.0f;
            *(float *)(p71f0 + 0x38) = 200.0f;
            break;
        case 0x02380000:
            *(float *)(p71f0 + 0x30) = -200.0f;
            *(float *)(p71f0 + 0x34) = -100.0f;
            *(float *)(p71f0 + 0x38) = 200.0f;
            break;
        case 0x024F000A:
            *(float *)(p71f0 + 0x30) = -20.0f;
            *(float *)(p71f0 + 0x34) = -50.0f;
            *(float *)(p71f0 + 0x38) = 50.0f;
            break;
        default:
            *(float *)(p71f0 + 0x30) = -20.0f;
            *(float *)(p71f0 + 0x34) = -50.0f;
            *(float *)(p71f0 + 0x38) = 100.0f;
            break;
        }

        if (func_001AF358() == 0x02380000) {
            int val = 2048;
            __asm__("" : "+r"(val));
            frame.u.m0.p[0] = p5310;
            ((CallMsg *)r1)->w[1] = val;
            __asm__("" : : "m"(frame.u.m0));
            func_01B0DF58(r1);
        } else {
            int val = 512;
            __asm__("" : "+r"(val));
            frame.u.m0.p[0] = p5310;
            ((CallMsg *)r1)->w[1] = val;
            __asm__("" : : "m"(frame.u.m0));
            func_01B0DF58(r1);
        }
        obj->state++;
        break;
    case 701:
        break;
    case 10000:
        frame.m2 = p5310;
        func_01B0E8D8(&frame.m2);
        frame.m3 = p5310;
        func_01B0E2D8(&frame.m3);
        frame.m4 = a0->f00;
        func_01B1A098(&frame.m4);
        break;
    }

    obj->f38++;
    obj->f34++;
}
