#include "common.h"

typedef struct {
    u8 pad00[0x18];
    u32 state;
    u8 pad1C[0x0C];
    s32 w28;
    s32 w2C;
} WorkC300;

typedef struct {
    void *p0;
    WorkC300 *work;
} ArgC300;

typedef struct {
    u8 pad00[0x20];
    float x;
    float y;
    float z;
    float w;
} VecObj;

typedef struct {
    u8 pad00[0x20];
    s32 x;
    s32 y;
    s32 z;
} RotObj;

typedef struct {
    u8 pad00[0x30];
    float f30;
    float f34;
    float f38;
    float f3C;
    u8 pad40[0x20];
    float f60;
    float f64;
    float f68;
    float f6C;
} LightObj;

typedef struct {
    u8 pad00[0x58];
    void *p58;
    u8 pad5C[0x10];
    s32 w6C;
} CharObj;

typedef struct {
    u8 pad00[0x20];
    float f20;
    float f24;
    float f28;
    s32 f2C;
    float f30;
    float f34;
    float f38;
    float f3C;
    u8 pad40[0x20];
    float f60;
    float f64;
    u8 pad68[0x08];
    void *p70;
} FadeObj;

typedef struct {
    u8 pad00[0x14C];
    u8 b14C;
    u8 pad14D[3];
} SmallNodeObj;

typedef struct {
    u8 pad00[0x150];
    void *p150;
    s32 w154;
} AttachObj;

typedef struct {
    u8 pad00[0x30];
    float x;
    float y;
    float z;
} CamTargetObj;

typedef struct {
    u8 pad00[0x100];
} EffObj;

extern s32 D_01B00960;
extern s32 D_01B00B78[];
extern s32 D_01B00B84;
extern u8 D_01B00CA0[];
extern u8 D_01B00CD0[];
extern u8 D_01B00D00[];
extern u8 D_01B00D30[];
extern u8 D_01B00F70[];
extern u8 D_01B00FB0[];
extern FadeObj D_01B04330;
extern AttachObj D_01B04810;
extern LightObj D_01B04970;
extern CharObj D_01B04AF0;
extern CharObj D_01B04B90_0;
extern CharObj D_01B04B90_1;
extern CharObj D_01B04B90_2;
extern CharObj D_01B04B90_3;
extern CharObj D_01B04B90_4;
extern CharObj D_01B04B90_5;
extern CharObj D_01B04B90_6;
extern CharObj D_01B04B90_7;
extern CharObj D_01B04B90_8;
extern CharObj D_01B04B90_9;
extern CharObj D_01B04B90_10;
extern CharObj D_01B04B90_11;
extern CharObj D_01B04B90_12;
extern CharObj D_01B04B90_13;
extern CharObj D_01B04B90_14;
extern CamTargetObj D_01B04C80;
extern CamTargetObj D_01B04CD0;
extern CamTargetObj D_01B04CD0_0;
extern CamTargetObj D_01B04CD0_1;
extern CamTargetObj D_01B04CD0_2;
extern VecObj D_01B04DF0;
extern VecObj D_01B04F40;
extern VecObj D_01B04F70;
extern RotObj D_01B051B0;
extern u8 D_01B05210[];
extern u8 D_01B05600[];
extern u8 D_01B05750[];
extern SmallNodeObj D_01B05C90[];
extern u8 D_01B061D0[];
extern EffObj D_01B066D0[];
extern u8 D_01B0AB50[];
extern u8 D_01B0AC30[];
extern u8 D_01B0AC68[];
extern s32 D_01B0ACC0;
extern u8 D_01B1A040[];
extern void *D_01B1A06C;

extern void func_00110A88(void *, s32);
extern void func_0014D3F0(s32, s32, void *);
extern void func_001CE050(s32, s32);
extern void func_00298F38(void *);
extern void *func_002B49A0(s32, s32, s32);

extern void func_01B0DF80(void *);
extern void func_01B0E5D8(void *);
extern void func_01B0E640(void *);
extern void func_01B0F138(void *);
extern void func_01B0F1A8(void *);
extern void func_01B0F288(void *);
extern void func_01B0F330(void *);
extern void func_01B0F528(void *);
extern void func_01B0F560(void *);
extern void func_01B0F5D0(void *);
extern void func_01B0F800(void *);
extern void func_01B0FA30(void *);
extern void func_01B0FAD0(void *);
extern void func_01B0FBD8(void *);
extern void func_01B129E0(void *);
extern void func_01B13488(void *);
extern void func_01B13958(void *);
extern void func_01B13FF0(void *);
extern void func_01B14CA8(void *);
extern void func_01B16560(void *);
extern void func_01B173D8(void *);
extern void func_01B17410(void *);
extern void func_01B17C80(void *);
extern void func_01B17CD0(void *);
extern void func_01B17DD8(void *);
extern void func_01B18CD8(void *);

#define DEF_P1(fn) static inline void call_##fn(void *a0) { void *m = a0; fn(&m); }
#define DEF_PP(fn) static inline void call_##fn(void *a0, void *a1) { struct { void *a0; void *a1; } m; m.a0 = a0; m.a1 = a1; fn(&m); }
#define DEF_PP_R(fn) static inline void call_##fn(void *a0, void *a1) { struct { void *a0; void *a1; } m; m.a1 = a1; m.a0 = a0; fn(&m); }
#define DEF_PI(fn) static inline void call_##fn(void *a0, s32 a1) { struct { void *a0; s32 a1; } m; m.a0 = a0; m.a1 = a1; fn(&m); }
#define DEF_PPI_B(fn) static inline void call_##fn(void *a0, void *a1, s32 a2, u8 a3) { struct { void *a0; void *a1; s32 a2; u8 a3; } m; m.a1 = a1; m.a2 = a2; m.a0 = a0; m.a3 = a3; fn(&m); }
#define DEF_PPP(fn) static inline void call_##fn(void *a0, void *a1, void *a2) { struct { void *a0; void *a1; void *a2; } m; m.a1 = a1; m.a2 = a2; m.a0 = a0; fn(&m); }
#define DEF_PIP(fn) static inline void call_##fn(void *a0, s32 a1, void *a2) { struct { void *a0; s32 a1; void *a2; } m; m.a1 = a1; m.a2 = a2; m.a0 = a0; fn(&m); }
#define DEF_PPPP(fn) static inline void call_##fn(void *a0, void *a1, void *a2, void *a3) { struct { void *a0; void *a1; void *a2; void *a3; } m; m.a1 = a1; m.a2 = a2; m.a3 = a3; m.a0 = a0; fn(&m); }
#define DEF_PIFF(fn) static inline void call_##fn(void *a0, s32 a1, float a2, float a3) { struct { void *a0; s32 a1; float a2; float a3; } m; m.a0 = a0; m.a2 = a2; m.a3 = a3; m.a1 = a1; fn(&m); }
#define DEF_PPPPP(fn) static inline void call_##fn(void *a0, void *a1, void *a2, void *a3, void *a4) { struct { void *a0; void *a1; void *a2; void *a3; void *a4; } m; m.a0 = a0; m.a3 = a3; m.a4 = a4; m.a1 = a1; m.a2 = a2; fn(&m); }
#define DEF_PPPPPP(fn) static inline void call_##fn(void *a0, void *a1, void *a2, void *a3, void *a4, void *a5) { struct { void *a0; void *a1; void *a2; void *a3; void *a4; void *a5; } m; m.a0 = a0; m.a1 = a1; m.a2 = a2; m.a3 = a3; m.a4 = a4; m.a5 = a5; fn(&m); }
#define DEF_PPPPII(fn) static inline void call_##fn(void *a0, void *a1, void *a2, void *a3, s32 a4, s32 a5) { struct { void *a0; void *a1; void *a2; void *a3; s32 a4; s32 a5; } m; m.a1 = a1; m.a2 = a2; m.a4 = a4; m.a5 = a5; m.a0 = a0; m.a3 = a3; fn(&m); }
#define DEF_PPPPPI(fn) static inline void call_##fn(void *a0, void *a1, void *a2, void *a3, void *a4, s32 a5) { struct { void *a0; void *a1; void *a2; void *a3; void *a4; s32 a5; } m; m.a0 = a0; m.a1 = a1; m.a2 = a2; m.a3 = a3; m.a4 = a4; m.a5 = a5; fn(&m); }

DEF_PPPP(func_01B0DF80)
DEF_P1(func_01B0E5D8)
DEF_PIFF(func_01B0E640)
DEF_PP_R(func_01B0F138)
DEF_PI(func_01B0F1A8)
DEF_PI(func_01B0F288)
DEF_PP_R(func_01B0F330)
DEF_PIP(func_01B0F528)
DEF_PP(func_01B0F560)
DEF_PI(func_01B0F5D0)
DEF_PP(func_01B0F800)
DEF_PPI_B(func_01B0FA30)
DEF_P1(func_01B0FAD0)
DEF_P1(func_01B0FBD8)
DEF_PIFF(func_01B129E0)
DEF_PP(func_01B13488)
DEF_PPP(func_01B13958)
DEF_PP(func_01B13FF0)
DEF_PPPPPP(func_01B14CA8)
DEF_PPPPP(func_01B16560)
DEF_PI(func_01B173D8)
DEF_PPPPII(func_01B17410)
DEF_PPPPPI(func_01B17C80)
DEF_P1(func_01B17CD0)
DEF_P1(func_01B17DD8)
DEF_P1(func_01B18CD8)

static inline CharObj *ptr_char(CharObj *p) {
    __asm__("" : "+r"(p));
    return p;
}

void func_01B0C300(ArgC300 *arg)
{
    u8 pad10[0x40];
    float vec1[4];
    u8 pad50[0x10];
    WorkC300 *w = arg->work;
    CharObj *p4AF0 = &D_01B04AF0;
    FadeObj *p4330 = &D_01B04330;
    RotObj *p51B0 = &D_01B051B0;

    (void)pad10;
    (void)pad50;

loop:
    switch (w->state) {
    case 0:
        call_func_01B13958(&D_01B04C80, D_01B00F70, D_01B05600);
        D_01B04C80.x = 0.0f;
        D_01B04C80.y = -50.0f;
        D_01B04C80.z = 70.0f;
        w->w2C = 0;
        w->state++;
        break;
    case 1:
        if (w->w2C >= 2) {
            w->state = 90;
        }
        break;
    case 90:
    {
        VecObj *v0;
        VecObj *v1;
        CamTargetObj *ct;

        func_0014D3F0(7, 2, func_002B49A0(D_01B00960, 5, 0));

        {
            u8 pad90[0x10];
            (void)pad90;
            v0 = &D_01B04F70;
            v1 = v0 + 1;
            ct = &D_01B04C80;

            call_func_01B13488(v0, D_01B00F70);
            v0->x = ct->x;
            v0->y = ct->y + 5.0f;
            v0->z = ct->z + 45.0f;
            v0->w = 1.0f;

            call_func_01B13FF0(p51B0, D_01B00F70);
            p51B0->x = -6144;
            p51B0->y = 0;
            p51B0->z = 0;

            call_func_01B13488(v1, D_01B00F70);
            call_func_01B14CA8(D_01B05750, D_01B00F70, D_01B05600, v0, p51B0, v1);

            call_func_01B0FA30(&D_01B04B90_0, D_01B00F70, D_01B00B84, 0);
            call_func_01B0F330(&D_01B04B90_1, D_01B05750);
            call_func_01B0F5D0(&D_01B04B90_2, 176);
            call_func_01B0F138(&D_01B04B90_3, &v1->x);
            call_func_01B0F288(&D_01B04B90_4, 0);
            {
                s32 c1 = 1;
                __asm__("" : "+r"(c1));
                call_func_01B0F1A8(&D_01B04B90_5, c1);
            }
            func_00298F38(ptr_char(&D_01B04B90_6)->p58);
        }

        call_func_01B16560(&D_01B04810, D_01B00F70, D_01B00CA0, D_01B00D00, D_01B00CD0);
        D_01B04810.p150 = ptr_char(&D_01B04B90_7)->p58;
        D_01B04810.w154 = 114;

        call_func_01B13958(&D_01B04CD0_0, D_01B00F70, &D_01B04810);
        D_01B04CD0_1.y = 5.0f;
        D_01B04CD0_2.x = 0.5f;
        D_01B04CD0_2.z = 0.0f;

        {
            s32 c1 = 1;
            __asm__("" : "+r"(c1));
            call_func_01B17410(D_01B0AB50, D_01B00F70, &D_01B04810, D_01B00CA0, D_01B00960, c1);
        }
        call_func_01B173D8(D_01B0AB50, 0);

        call_func_01B0DF80(p4330, D_01B00FB0, D_01B00CA0, D_01B00D30);
        p4330->f30 = 128.0f;
        p4330->f28 = 128.0f;
        p4330->f24 = 128.0f;
        p4330->f20 = 128.0f;
        p4330->f2C = 0;
        p4330->f38 = 128.0f;
        p4330->f34 = 128.0f;
        *(s32 *)&p4330->f3C = 0;
        p4330->f60 = 1.0f;
        p4330->f64 = 1.0f;
        call_func_01B0E640(p4330, 0, 1.0f, 1.0f);

        w->state++;
        break;
    }
    case 91:
        D_01B04F70.x = -10.0f;
        D_01B04F70.y = 0.0f;
        D_01B04F70.z = -60.0f;
        D_01B04F70.w = 1.0f;
        p51B0->x = 0;
        func_001CE050(D_01B00B84, 179);
        func_00110A88(ptr_char(&D_01B04B90_8)->p58, 0);
        w->w2C = 0;
        w->state++;
        break;
    case 92:
        if (w->w2C >= 32) {
            s32 i;
            VecObj *vbase = &D_01B04F40;
            VecObj *vi;
            float *vx;
            SmallNodeObj *n;
            EffObj *e;
            s32 *id;
            call_func_01B13488(vbase, D_01B00F70);
            vbase->x = 1.0f;
            vbase->y = 1.0f;
            vbase->z = 1.0f;
            vbase->w = 0.05f;
            vi = vbase + 4;
            vx = &vi->x;
            n = D_01B05C90;
            e = D_01B066D0;
            id = D_01B00B78;
            for (i = 0; i < 2; i++, vi++, vx += 12, n++, e++, id++) {
                __asm__("" : : "r"(i));
                call_func_01B13488(vi, D_01B00F70);
                call_func_01B0F528(&D_01B04B90_9, *id, vx);
                vx[3] = 1.0f;
                call_func_01B14CA8(n, D_01B00F70, D_01B00D30, vi, D_01B00D00, vbase);
                n->b14C = 1;
                call_func_01B17C80(e, D_01B00FB0, n, D_01B1A06C, D_01B1A040, 5);
            }
            w->w2C = 0;
            w->state++;
        }
        break;
    case 93:
        if (w->w2C >= 50) {
            p4330->f3C = 80.0f;
            p4330->f2C = 0;
            p4330->f60 = 1.0f;
            p4330->f64 = 0.95f;
            p4330->p70 = &D_01B04CD0;
            call_func_01B0E640(p4330, 0, 1.0f / 45.0f, 1.0f);
            w->state++;
        }
        break;
    case 94:
        if (w->w2C >= 53) {
            call_func_01B13488(&D_01B04DF0, D_01B00F70);
            D_01B04DF0.x = 1.0f;
            D_01B04DF0.y = 1.0f;
            D_01B04DF0.z = 1.0f;
            D_01B04DF0.w = 0.1225f;
            call_func_01B14CA8(D_01B05210, D_01B00F70, D_01B00D30, &D_01B04CD0, D_01B00D00, &D_01B04DF0);
            D_01B04CD0.y = 2.5f;
            call_func_01B17410(D_01B0AC68, D_01B00F70, D_01B05210, D_01B00CA0, D_01B00960, 2);
            call_func_01B173D8(D_01B0AC68, 0);
            w->state++;
        }
        break;
    case 95:
        if (w->w2C >= 60) {
            call_func_01B17C80(D_01B061D0, D_01B00FB0, D_01B05210, D_01B1A06C, D_01B1A040, 8);
            call_func_01B17410(D_01B0AC30, D_01B00F70, D_01B05210, D_01B00CA0, D_01B00960, 0);
            call_func_01B173D8(D_01B0AC30, 0);
            w->state++;
        }
        break;
    case 96:
        if (w->w2C >= 100) {
            D_01B04970.f6C = 1.0f;
            D_01B04970.f68 = 1.0f;
            D_01B04970.f64 = 1.0f;
            D_01B04970.f60 = 1.0f;
            D_01B04970.f38 = 1.0f;
            D_01B04970.f34 = 1.0f;
            D_01B04970.f30 = 1.0f;
            call_func_01B129E0(&D_01B04970, 0, 0.05f, 1.0f);
            w->state++;
        }
        break;
    case 97:
        if (w->w2C >= 125) {
            w->state = 10000;
            goto loop;
        }
        break;
    case 10000:
        w->state = 10001;
        w->w2C = 0;
        /* fallthrough */
    case 10001:
        D_01B0ACC0 = 10000;
        w->state++;
        break;
    case 10002:
        call_func_01B0E5D8(p4330);
        call_func_01B17DD8(D_01B061D0);
        call_func_01B17CD0(D_01B061D0);
        call_func_01B0F800(p4AF0, vec1);
        call_func_01B0F560(p4AF0, vec1);
        call_func_01B0FBD8(p4AF0);
        call_func_01B0FAD0(p4AF0);
        call_func_01B0F800(&D_01B04B90_10, vec1);
        call_func_01B0F560(&D_01B04B90_11, vec1);
        ptr_char(&D_01B04B90_12)->w6C = 0;
        call_func_01B0FBD8(&D_01B04B90_13);
        call_func_01B0FAD0(&D_01B04B90_14);
        call_func_01B18CD8(arg->p0);
        break;
    }

    w->w2C++;
    w->w28++;
}
