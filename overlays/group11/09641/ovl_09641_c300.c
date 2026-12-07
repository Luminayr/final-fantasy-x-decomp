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

typedef struct { void *a0; void *a1; void *a2; void *a3; void *a4; s32 a5; } Msg6I;
typedef struct { void *a0; void *a1; void *a2; void *a3; s32 a4; s32 a5; } Msg6II;

typedef struct { void *a0; void *a1; void *a2; void *a3; void *a4; void *a5; } Msg6P;

typedef struct { void *a0; void *a1; s32 a2; u8 a3; } Msg4B;
typedef struct { void *a0; s32 a1; float a2; float a3; } Msg4F;

static inline void do_case_90(FadeObj *p4330) {
    union {
        Msg6P m60;
        Msg6II m60ii;
        Msg4F m60f;
        struct {
            u8 pad[0x10];
            union {
                Msg4B b;
                struct { void *a0; void *a1; } p;
                struct { void *a0; s32 a1; } i;
            } m70;
            Msg6P m80;
        } s;
    } u;
    register u32 v0r __asm__("$2");
    register u32 v1r __asm__("$3");
    register s32 a0i __asm__("$4");
    register s32 a1i __asm__("$5");
    register s32 a2i __asm__("$6");
    register void *v0p __asm__("$2");
    register float f21 __asm__("$f21");
    register float f20 __asm__("$f20");
    register RotObj *s4 __asm__("$20");
    register u32 s2_hi __asm__("$18");
    register u32 s3_hi __asm__("$19");
    register VecObj *s2 __asm__("$18");
    register void *s0 __asm__("$16");
    register void *s3 __asm__("$19");
    register u32 s5_hi __asm__("$21");
    register u32 s1_hi __asm__("$17");
    register CamTargetObj *s1 __asm__("$17");
    register void *s5 __asm__("$21");
    register VecObj *s6 __asm__("$22");
    register void *a0r __asm__("$4");
    register float f0 __asm__("$f0");
    register float f1 __asm__("$f1");
    register float f2 __asm__("$f2");
    register float f3 __asm__("$f3");
    register Msg6P *v0m __asm__("$2");
    register u32 a0hi __asm__("$4");
    register AttachObj *s2a __asm__("$18");
    register void *s4p __asm__("$20");
    register void *s1p __asm__("$17");

    v0r = 0x01B00000;
    a1i = 5;
    __asm__ volatile("" : "+r"(v0r), "+r"(a1i));
    a0i = *(s32 *)(v0r + 2400);
    a2i = 0;
    f21 = 5.0f;
    __asm__ volatile("" : "+r"(a0i), "+r"(a2i), "+f"(f21));
    s4 = &D_01B051B0;
    v0p = func_002B49A0(a0i, a1i, a2i);
    __asm__ volatile("" : "+r"(v0p), "+r"(s4));

    f20 = 1.0f;
    __asm__ volatile("" : "+f"(f20));
    a2i = (s32)v0p;
    a0i = 7;
    __asm__ volatile("" : "+r"(a2i), "+r"(a0i));
    a1i = 2;
    func_0014D3F0(a0i, a1i, (void *)a2i);
    __asm__ volatile("");

    s2_hi = 0x01B00000;
    s3_hi = 0x01B00000;
    __asm__ volatile("" : "+r"(s2_hi), "+r"(s3_hi));
    s2 = (VecObj *)(s2_hi + 20336);
    s0 = &u.s.m70;
    s3 = (void *)(s3_hi + 3952);
    __asm__ volatile("" : "+r"(s2), "+r"(s0), "+r"(s3));
    u.s.m70.p.a0 = s2;
    __asm__ volatile("" : : "m"(u.s.m70.p.a0));
    s5_hi = 0x01B00000;
    s1_hi = 0x01B00000;
    __asm__ volatile("" : "+r"(s5_hi), "+r"(s1_hi));
    s1 = (CamTargetObj *)(s1_hi + 19584);
    s5 = (void *)(s5_hi + 22352);
    __asm__ volatile("" : "+r"(s1), "+r"(s5));
    ((void **)s0)[1] = s3;
    __asm__ volatile("" : : "m"(((void **)s0)[1]));
    a0r = s0;
    func_01B13488(a0r);
    __asm__ volatile("");

    s6 = s2 + 1;
    f1 = s1->z;
    a0r = s0;
    f0 = s1->y;
    f2 = 45.0f;
    __asm__ volatile("" : "+r"(s6), "+f"(f1), "+r"(a0r), "+f"(f0), "+f"(f2));
    f0 = f0 + f21;
    __asm__ volatile("" : "+f"(f0));
    f3 = s1->x;
    __asm__ volatile("" : "+f"(f3));
    f1 = f1 + f2;
    __asm__ volatile("" : "+f"(f1));
    *(volatile float *)&s2->w = f20;
    *(volatile float *)&s2->x = f3;
    *(volatile float *)&s2->y = f0;
    *(volatile float *)&s2->z = f1;
    u.s.m70.p.a0 = s4;
    __asm__ volatile("" : : "m"(u.s.m70.p.a0));
    ((void **)s0)[1] = s3;
    func_01B13FF0(a0r);
    __asm__ volatile("");

    {
        register s32 v0i __asm__("$2") = -6144;
        __asm__ volatile("" : "+r"(v0i));
        *(volatile s32 *)&s4->y = 0;
        *(volatile s32 *)&s4->x = v0i;
    }
    __asm__ volatile("");
    a0r = s0;
    __asm__ volatile("" : "+r"(a0r));
    *(volatile s32 *)&s4->z = 0;
    u.s.m70.p.a0 = s6;
    __asm__ volatile("" : : "m"(u.s.m70.p.a0));
    ((void **)s0)[1] = s3;
    func_01B13488(a0r);
    __asm__ volatile("");

    v1r = 0x01B00000;
    v0m = &u.s.m80;
    __asm__ volatile("" : "+r"(v1r), "+r"(v0m));
    v1r += 22016;
    __asm__ volatile("" : "+r"(v1r));
    u.s.m80.a4 = s4;
    __asm__ volatile("" : : "m"(u.s.m80.a4));
    u.s.m80.a2 = (void *)v1r;
    __asm__ volatile("" : : "m"(u.s.m80.a2));
    a0r = v0m;
    __asm__ volatile("" : "+r"(a0r));
    u.s.m80.a5 = s6;
    __asm__ volatile("" : : "m"(u.s.m80.a5));
    u.s.m80.a0 = s5;
    __asm__ volatile("" : : "m"(u.s.m80.a0));
    v0m->a1 = s3;
    __asm__ volatile("" : : "m"(v0m->a1));
    u.s.m80.a3 = s2;
    func_01B14CA8(a0r);
    __asm__ volatile("");

    v0r = 0x01B00000;
    __asm__ volatile("" : "+r"(v0r));
    ((void **)s0)[1] = s3;
    __asm__ volatile("" : : "m"(((void **)s0)[1]));
    v1r = *(u32 *)(v0r + 2948);
    a0r = s0;
    __asm__ volatile("" : "+r"(v1r), "+r"(a0r));
    v0r = 0x01B00000;
    __asm__ volatile("" : "+r"(v0r));
    u.s.m70.b.a3 = 0;
    __asm__ volatile("" : : "m"(u.s.m70.b.a3));
    v0r += 19344;
    __asm__ volatile("" : "+r"(v0r));
    u.s.m70.b.a2 = (s32)v1r;
    __asm__ volatile("" : : "m"(u.s.m70.b.a2));
    u.s.m70.b.a0 = (void *)v0r;
    func_01B0FA30(a0r);
    __asm__ volatile("");

    v1r = 0x01B00000;
    a0r = s0;
    __asm__ volatile("" : "+r"(v1r), "+r"(a0r));
    v1r += 19344;
    __asm__ volatile("" : "+r"(v1r));
    u.s.m70.p.a1 = s5;
    __asm__ volatile("" : : "m"(u.s.m70.p.a1));
    u.s.m70.p.a0 = (void *)v1r;
    func_01B0F330(a0r);
    __asm__ volatile("");

    a0hi = 0x01B00000;
    v0r = 176;
    __asm__ volatile("" : "+r"(a0hi), "+r"(v0r));
    a0hi += 19344;
    __asm__ volatile("" : "+r"(a0hi));
    u.s.m70.i.a0 = (void *)a0hi;
    __asm__ volatile("" : : "m"(u.s.m70.i.a0));
    ((s32 *)s0)[1] = (s32)v0r;
    __asm__ volatile("" : : "m"(((s32 *)s0)[1]));
    a0r = s0;
    func_01B0F5D0(a0r);
    __asm__ volatile("");

    v0r = 0x01B00000;
    s2 = (VecObj *)((u8 *)s2 + 80);
    __asm__ volatile("" : "+r"(v0r), "+r"(s2));
    v0r += 19344;
    __asm__ volatile("" : "+r"(v0r));
    u.s.m70.p.a1 = s2;
    __asm__ volatile("" : : "m"(u.s.m70.p.a1));
    a0r = s0;
    __asm__ volatile("" : "+r"(a0r));
    u.s.m70.p.a0 = (void *)v0r;
    func_01B0F138(a0r);
    __asm__ volatile("");

    v1r = 0x01B00000;
    a0r = s0;
    __asm__ volatile("" : "+r"(v1r), "+r"(a0r));
    v1r += 19344;
    __asm__ volatile("" : "+r"(v1r));
    u.s.m70.i.a1 = 0;
    __asm__ volatile("" : : "m"(u.s.m70.i.a1));
    u.s.m70.i.a0 = (void *)v1r;
    func_01B0F288(a0r);
    __asm__ volatile("");

    v0r = 0x01B00000;
    v1r = 1;
    __asm__ volatile("" : "+r"(v0r), "+r"(v1r));
    v0r += 19344;
    a0r = s0;
    __asm__ volatile("" : "+r"(v0r), "+r"(a0r));
    u.s.m70.i.a0 = (void *)v0r;
    __asm__ volatile("" : : "m"(u.s.m70.i.a0));
    ((s32 *)s0)[1] = (s32)v1r;
    func_01B0F1A8(a0r);
    __asm__ volatile("");

    v0r = 0x01B00000;
    __asm__ volatile("" : "+r"(v0r));
    v0r += 19344;
    __asm__ volatile("" : "+r"(v0r));
    func_00298F38(((CharObj *)v0r)->p58);
    __asm__ volatile("");

    s2_hi = 0x01B00000;
    s4 = (RotObj *)0x01B00000;
    __asm__ volatile("" : "+r"(s2_hi), "+r"(s4));
    s2a = (AttachObj *)(s2_hi + 18448);
    v0r = 0x01B00000;
    v1r = 0x01B00000;
    s0 = &u.m60;
    __asm__ volatile("" : "+r"(s2a), "+r"(v0r), "+r"(v1r), "+r"(s0));
    u.m60.a0 = s2a;
    __asm__ volatile("" : : "m"(u.m60.a0));
    s4p = (void *)((u32)s4 + 3232);
    v0r += 3328;
    v1r += 3280;
    __asm__ volatile("" : "+r"(s4p), "+r"(v0r), "+r"(v1r));
    ((void **)s0)[3] = (void *)v0r;
    __asm__ volatile("" : : "m"(((void **)s0)[3]));
    a0r = s0;
    __asm__ volatile("" : "+r"(a0r));
    ((void **)s0)[4] = (void *)v1r;
    __asm__ volatile("" : : "m"(((void **)s0)[4]));
    ((void **)s0)[1] = s3;
    __asm__ volatile("" : : "m"(((void **)s0)[1]));
    ((void **)s0)[2] = s4p;
    func_01B16560(a0r);
    __asm__ volatile("");

    a0hi = 0x01B00000;
    v0r = 114;
    __asm__ volatile("" : "+r"(a0hi), "+r"(v0r));
    a0hi += 19344;
    __asm__ volatile("" : "+r"(a0hi));
    v1r = (u32)((CharObj *)a0hi)->p58;
    __asm__ volatile("" : "+r"(v1r));
    *(volatile s32 *)&s2a->w154 = (s32)v0r;
    __asm__ volatile("");
    a0r = s0;
    v0r = 0x01B00000;
    __asm__ volatile("" : "+r"(a0r), "+r"(v0r));
    *(void * volatile *)&s2a->p150 = (void *)v1r;
    __asm__ volatile("");
    v0r += 19664;
    __asm__ volatile("" : "+r"(v0r));
    u.m60.a0 = (void *)v0r;
    __asm__ volatile("" : : "m"(u.m60.a0));
    ((void **)s0)[1] = s3;
    __asm__ volatile("" : : "m"(((void **)s0)[1]));
    u.m60.a2 = s2a;
    func_01B13958(a0r);
    __asm__ volatile("");

    v1r = 0x01B00000;
    a0hi = 0x01B00000;
    __asm__ volatile("" : "+r"(v1r), "+r"(a0hi));
    v0r = *(u32 *)(v1r + 2400);
    a0hi += 19664;
    f0 = 0.5f;
    v1r = 0x01B00000;
    __asm__ volatile("" : "+r"(v0r), "+r"(a0hi), "+f"(f0), "+r"(v1r));
    *(volatile float *)&((CamTargetObj *)a0hi)->y = f21;
    __asm__ volatile("");
    v1r += 19664;
    __asm__ volatile("" : "+r"(v1r));
    *(volatile float *)&((CamTargetObj *)v1r)->x = f0;
    __asm__ volatile("");
    s1_hi = 0x01B10000;
    __asm__ volatile("" : "+r"(s1_hi));
    *(volatile s32 *)&((CamTargetObj *)v1r)->z = 0;
    __asm__ volatile("");
    s1p = (void *)(s1_hi - 21680);
    __asm__ volatile("" : "+r"(s1p));
    ((void **)s0)[1] = s3;
    __asm__ volatile("" : : "m"(((void **)s0)[1]));
    a0r = s0;
    __asm__ volatile("" : "+r"(a0r));
    ((void **)s0)[2] = s2a;
    __asm__ volatile("" : : "m"(((void **)s0)[2]));
    u.m60ii.a4 = (s32)v0r;
    __asm__ volatile("" : : "m"(u.m60ii.a4));
    v0r = 1;
    __asm__ volatile("" : "+r"(v0r));
    ((s32 *)s0)[5] = (s32)v0r;
    __asm__ volatile("" : : "m"(((s32 *)s0)[5]));
    u.m60.a0 = s1p;
    __asm__ volatile("" : : "m"(u.m60.a0));
    ((void **)s0)[3] = s4p;
    func_01B17410(a0r);
    __asm__ volatile("");

    u.m60.a0 = s1p;
    __asm__ volatile("" : : "m"(u.m60.a0));
    a0r = s0;
    __asm__ volatile("" : "+r"(a0r));
    u.m60.a1 = 0;
    func_01B173D8(a0r);
    __asm__ volatile("");

    v0r = 0x01B00000;
    v1r = 0x01B00000;
    __asm__ volatile("" : "+r"(v0r), "+r"(v1r));
    v0r += 4016;
    v1r += 3376;
    __asm__ volatile("" : "+r"(v0r), "+r"(v1r));
    ((void **)s0)[1] = (void *)v0r;
    __asm__ volatile("" : : "m"(((void **)s0)[1]));
    a0r = s0;
    __asm__ volatile("" : "+r"(a0r));
    ((void **)s0)[2] = s4p;
    __asm__ volatile("" : : "m"(((void **)s0)[2]));
    ((void **)s0)[3] = (void *)v1r;
    __asm__ volatile("" : : "m"(((void **)s0)[3]));
    u.m60.a0 = p4330;
    func_01B0DF80(a0r);
    __asm__ volatile("");

    f0 = 128.0f;
    a0r = s0;
    __asm__ volatile("" : "+f"(f0), "+r"(a0r));
    u.m60f.a0 = p4330;
    __asm__ volatile("" : : "m"(u.m60f.a0));
    *(volatile float *)&p4330->f30 = f0;
    ((float *)s0)[3] = f20;
    __asm__ volatile("" : : "m"(((float *)s0)[3]));
    *(volatile float *)&p4330->f28 = f0;
    *(volatile float *)&p4330->f24 = f0;
    *(volatile float *)&p4330->f20 = f0;
    *(volatile s32 *)&p4330->f2C = 0;
    *(volatile float *)&p4330->f38 = f0;
    *(volatile float *)&p4330->f34 = f0;
    *(volatile s32 *)&p4330->f3C = 0;
    *(volatile float *)&p4330->f60 = f20;
    *(volatile float *)&p4330->f64 = f20;
    u.m60f.a1 = 0;
    __asm__ volatile("" : : "m"(u.m60f.a1));
    ((float *)s0)[2] = f20;
    func_01B0E640(a0r);
}

static inline void do_case_92(void) {
    Msg6I m;
    register u32 v1r __asm__("$3") = 0x01B00000;
    register u32 v0r __asm__("$2") = 0x01B00000;
    register VecObj *s4 __asm__("$20");
    register Msg6I *a0m __asm__("$4");
    register Msg6I *s0 __asm__("$16");
    register s32 s7 __asm__("$23");
    register float f0 __asm__("$f0");
    register float f1 __asm__("$f1");
    register float f20 __asm__("$f20");
    register u32 a0hi __asm__("$4");
    register s32 *s6 __asm__("$22");
    register EffObj *s5 __asm__("$21");
    register SmallNodeObj *s1 __asm__("$17");
    register float *s3 __asm__("$19");
    register VecObj *s2 __asm__("$18");

    __asm__ volatile("" : "+r"(v1r), "+r"(v0r));
    s4 = (VecObj *)(v1r + 20288);
    a0m = &m;
    v0r += 3952;
    __asm__ volatile("" : "+r"(s4), "+r"(a0m), "+r"(v0r));
    m.a0 = s4;
    __asm__ volatile("" : : "m"(m.a0));
    s0 = a0m;
    __asm__ volatile("" : "+r"(s0));
    a0m->a1 = (void *)v0r;
    func_01B13488(a0m);
    __asm__ volatile("");

    s7 = 0;
    f0 = 1.0f;
    __asm__ volatile("" : "+r"(s7), "+f"(f0));
    a0hi = 0x01B00000;
    f1 = 0.05f;
    __asm__ volatile("" : "+r"(a0hi), "+f"(f1));
    v1r = 0x01B00000;
    v0r = 0x01B00000;
    __asm__ volatile("" : "+r"(v1r), "+r"(v0r));
    *(volatile float *)&s4->z = f0;
    *(volatile float *)&s4->w = f1;
    __asm__ volatile("");
    f20 = f0;
    __asm__ volatile("" : "+f"(f20));
    *(volatile float *)&s4->y = f0;
    __asm__ volatile("");
    s6 = (s32 *)(a0hi + 2936);
    __asm__ volatile("" : "+r"(s6));
    *(volatile float *)&s4->x = f0;
    s5 = (EffObj *)(v0r + 26320);
    s1 = (SmallNodeObj *)(v1r + 23696);
    s3 = (float *)((u8 *)s4 + 224);
    s2 = (VecObj *)((u8 *)s4 + 192);
    __asm__ volatile("" : "+r"(s5), "+r"(s1), "+r"(s3), "+r"(s2));

    do {
        register void *a0r __asm__("$4");
        register s32 idv __asm__("$2");
        register void *v1p __asm__("$3");

        v1r = 0x01B00000;
        __asm__ volatile("" : "+r"(v1r));
        m.a0 = s2;
        __asm__ volatile("" : : "m"(m.a0));
        v1r += 3952;
        a0r = s0;
        __asm__ volatile("" : "+r"(v1r), "+r"(a0r));
        s0->a1 = (void *)v1r;
        __asm__ volatile("" : : "m"(s0->a1));
        s7++;
        func_01B13488(a0r);

        idv = *s6;
        __asm__ volatile("" : "+r"(idv));
        a0r = s0;
        __asm__ volatile("" : "+r"(a0r));
        m.a2 = s3;
        __asm__ volatile("" : : "m"(m.a2));
        s6++;
        __asm__ volatile("" : "+r"(s6));
        ((struct { void *a0; s32 a1; void *a2; } *)&m)->a1 = idv;
        __asm__ volatile("" : : "m"(((struct { void *a0; s32 a1; void *a2; } *)&m)->a1));
        v0r = 0x01B00000;
        __asm__ volatile("" : "+r"(v0r));
        v0r += 19344;
        __asm__ volatile("" : "+r"(v0r));
        m.a0 = (void *)v0r;
        func_01B0F528(a0r);

        *(volatile float *)&s3[3] = f20;
        v1r = 0x01B00000;
        __asm__ volatile("" : "+r"(v1r));
        m.a0 = s1;
        __asm__ volatile("" : : "m"(m.a0));
        v1r += 3952;
        __asm__ volatile("" : "+r"(v1r));
        m.a3 = s2;
        __asm__ volatile("" : : "m"(m.a3));
        v0r = 0x01B00000;
        __asm__ volatile("" : "+r"(v0r));
        s0->a1 = (void *)v1r;
        __asm__ volatile("" : : "m"(s0->a1));
        v0r += 3376;
        v1r = 0x01B00000;
        __asm__ volatile("" : "+r"(v0r), "+r"(v1r));
        s0->a2 = (void *)v0r;
        __asm__ volatile("" : : "m"(s0->a2));
        v1r += 3328;
        a0r = s0;
        __asm__ volatile("" : "+r"(v1r), "+r"(a0r));
        s0->a4 = (void *)v1r;
        __asm__ volatile("" : : "m"(s0->a4));
        s3 += 12;
        __asm__ volatile("" : "+r"(s3));
        ((Msg6P *)&m)->a5 = s4;
        __asm__ volatile("" : : "m"(((Msg6P *)&m)->a5));
        s2++;
        func_01B14CA8(a0r);

        a0hi = 0x01B20000;
        v0r = 1;
        __asm__ volatile("" : "+r"(a0hi), "+r"(v0r));
        v1p = *(void **)(a0hi - 24468);
        __asm__ volatile("" : "+r"(v1p));
        *(volatile u8 *)&s1->b14C = (u8)v0r;
        __asm__ volatile("");
        a0r = s0;
        v0r = 0x01B00000;
        __asm__ volatile("" : "+r"(a0r), "+r"(v0r));
        m.a3 = v1p;
        __asm__ volatile("" : : "m"(m.a3));
        m.a0 = s5;
        __asm__ volatile("" : : "m"(m.a0));
        v0r += 4016;
        __asm__ volatile("" : "+r"(v0r));
        m.a2 = s1;
        __asm__ volatile("" : : "m"(m.a2));
        v1r = 0x01B20000;
        __asm__ volatile("" : "+r"(v1r));
        s0->a1 = (void *)v0r;
        __asm__ volatile("" : : "m"(s0->a1));
        v1r -= 24512;
        v0r = 5;
        __asm__ volatile("" : "+r"(v1r), "+r"(v0r));
        s0->a4 = (void *)v1r;
        __asm__ volatile("" : : "m"(s0->a4));
        s0->a5 = (s32)v0r;
        __asm__ volatile("" : : "m"(s0->a5));
        s5++;
        func_01B17C80(a0r);

        s1++;
    } while (s7 < 2);
}

static inline void do_case_94(void) {
    Msg6P m;
    register u32 s0_hi __asm__("$16") = 0x01B00000;
    register u32 s2_hi __asm__("$18") = 0x01B00000;
    register VecObj *p4DF0 __asm__("$16");
    register Msg6P *s1 __asm__("$17");
    register void *p0F70 __asm__("$18");
    register u32 s3_hi __asm__("$19");
    register void *p5210 __asm__("$19");
    register void *a0r __asm__("$4");
    register float f0 __asm__("$f0");
    register float f1 __asm__("$f1");
    register u32 v1r __asm__("$3");
    register u32 v0r __asm__("$2");
    register u32 a0hi __asm__("$4");
    register CamTargetObj *p4CD0 __asm__("$4");
    register s32 a1v __asm__("$5");
    register void *pAC68 __asm__("$16");

    __asm__ volatile("" : "+r"(s0_hi), "+r"(s2_hi));
    p4DF0 = (VecObj *)(s0_hi + 19952);
    s1 = &m;
    p0F70 = (void *)(s2_hi + 3952);
    __asm__ volatile("" : "+r"(p4DF0), "+r"(s1), "+r"(p0F70));
    m.a0 = p4DF0;
    __asm__ volatile("" : : "m"(m.a0));
    s3_hi = 0x01B00000;
    __asm__ volatile("" : "+r"(s3_hi));
    s1->a1 = p0F70;
    __asm__ volatile("" : : "m"(s1->a1));
    p5210 = (void *)(s3_hi + 21008);
    __asm__ volatile("" : "+r"(p5210));
    a0r = s1;
    func_01B13488(a0r);

    f0 = 1.0f;
    __asm__ volatile("" : "+f"(f0));
    v1r = 0x01B00000;
    f1 = 0.35f * 0.35f;
    __asm__ volatile("" : "+r"(v1r), "+f"(f1));
    v0r = 0x01B00000;
    __asm__ volatile("" : "+r"(v0r));
    m.a0 = p5210;
    __asm__ volatile("" : : "m"(m.a0));
    v0r += 3328;
    v1r += 3376;
    __asm__ volatile("" : "+r"(v0r), "+r"(v1r));
    *(volatile float *)&p4DF0->z = f0;
    *(volatile float *)&p4DF0->w = f1;
    __asm__ volatile("");
    a0r = s1;
    __asm__ volatile("" : "+r"(a0r));
    s1->a4 = (void *)v0r;
    __asm__ volatile("" : : "m"(s1->a4));
    s1->a2 = (void *)v1r;
    __asm__ volatile("" : : "m"(s1->a2));
    v0r = 0x01B00000;
    __asm__ volatile("" : "+r"(v0r));
    m.a5 = p4DF0;
    __asm__ volatile("" : : "m"(m.a5));
    v0r += 19664;
    __asm__ volatile("" : "+r"(v0r));
    *(volatile float *)&p4DF0->x = f0;
    *(volatile float *)&p4DF0->y = f0;
    s1->a1 = p0F70;
    __asm__ volatile("" : : "m"(s1->a1));
    m.a3 = (void *)v0r;
    func_01B14CA8(a0r);

    v0r = 0x01B00000;
    f0 = 2.5f;
    __asm__ volatile("" : "+r"(v0r), "+f"(f0));
    a0hi = 0x01B00000;
    __asm__ volatile("" : "+r"(a0hi));
    a1v = *(s32 *)(v0r + 2400);
    p4CD0 = (CamTargetObj *)(a0hi + 19664);
    __asm__ volatile("" : "+r"(a1v), "+r"(p4CD0));
    s1->a1 = p0F70;
    __asm__ volatile("" : : "m"(s1->a1));
    *(volatile float *)&p4CD0->y = f0;
    v0r = 0x01B00000;
    __asm__ volatile("" : "+r"(v0r));
    m.a2 = p5210;
    __asm__ volatile("" : : "m"(m.a2));
    v0r += 3232;
    __asm__ volatile("" : "+r"(v0r));
    s1->a3 = (void *)v0r;
    __asm__ volatile("" : : "m"(s1->a3));
    v1r = 2;
    __asm__ volatile("" : "+r"(v1r));
    ((Msg6II *)&m)->a4 = a1v;
    __asm__ volatile("" : : "m"(((Msg6II *)&m)->a4));
    s0_hi = 0x01B10000;
    __asm__ volatile("" : "+r"(s0_hi));
    pAC68 = (void *)(s0_hi - 21400);
    __asm__ volatile("" : "+r"(pAC68));
    ((Msg6II *)s1)->a5 = (s32)v1r;
    __asm__ volatile("" : : "m"(((Msg6II *)s1)->a5));
    a0r = s1;
    __asm__ volatile("" : "+r"(a0r));
    m.a0 = pAC68;
    func_01B17410(a0r);

    m.a0 = pAC68;
    __asm__ volatile("" : : "m"(m.a0));
    a0r = s1;
    __asm__ volatile("" : "+r"(a0r));
    m.a1 = 0;
    func_01B173D8(a0r);
}

static inline void do_case_95(void) {
    Msg6I m;
    register Msg6I *s0 __asm__("$16");
    register u32 r3 __asm__("$2") = 0x01B20000;
    register u32 r0 __asm__("$3") = 0x01B00000;
    register void *va3 __asm__("$7");
    register u32 r1 __asm__("$2");
    register u32 r4 __asm__("$5");
    register s32 r5 __asm__("$6");
    register u32 s2_hi __asm__("$18");
    register void *p5210 __asm__("$18");
    register u32 r4hi __asm__("$3");
    register s32 va4 __asm__("$5");
    register u32 s1_hi __asm__("$17");
    register void *pAC30 __asm__("$17");
    register void *a0r __asm__("$4");

    __asm__ volatile("" : "+r"(r3), "+r"(r0));
    va3 = *(void **)(r3 - 24468);
    r0 += 25040;
    r1 = 0x01B00000;
    s0 = &m;
    __asm__ volatile("" : "+r"(va3), "+r"(r0), "+r"(r1), "+r"(s0));
    m.a0 = (void *)r0;
    __asm__ volatile("" : : "m"(m.a0));
    r1 += 4016;
    __asm__ volatile("" : "+r"(r1));
    s0->a1 = (void *)r1;
    __asm__ volatile("" : : "m"(s0->a1));
    r4 = 0x01B20000;
    __asm__ volatile("" : "+r"(r4));
    m.a3 = va3;
    __asm__ volatile("" : : "m"(m.a3));
    r4 -= 24512;
    r5 = 8;
    __asm__ volatile("" : "+r"(r4), "+r"(r5));
    s2_hi = 0x01B00000;
    __asm__ volatile("" : "+r"(s2_hi));
    p5210 = (void *)(s2_hi + 21008);
    __asm__ volatile("" : "+r"(p5210));
    s0->a4 = (void *)r4;
    __asm__ volatile("" : : "m"(s0->a4));
    s0->a5 = r5;
    __asm__ volatile("" : : "m"(s0->a5));
    a0r = s0;
    __asm__ volatile("" : "+r"(a0r));
    m.a2 = p5210;
    func_01B17C80(a0r);

    r4hi = 0x01B00000;
    r1 = 0x01B00000;
    __asm__ volatile("" : "+r"(r4hi), "+r"(r1));
    va4 = *(s32 *)(r4hi + 2400);
    r1 += 3952;
    __asm__ volatile("" : "+r"(va4), "+r"(r1));
    s0->a1 = (void *)r1;
    __asm__ volatile("" : : "m"(s0->a1));
    r4hi = 0x01B00000;
    __asm__ volatile("" : "+r"(r4hi));
    r4hi += 3232;
    __asm__ volatile("" : "+r"(r4hi));
    m.a2 = p5210;
    __asm__ volatile("" : : "m"(m.a2));
    s1_hi = 0x01B10000;
    __asm__ volatile("" : "+r"(s1_hi));
    s0->a3 = (void *)r4hi;
    __asm__ volatile("" : : "m"(s0->a3));
    pAC30 = (void *)(s1_hi - 21456);
    __asm__ volatile("" : "+r"(pAC30));
    a0r = s0;
    __asm__ volatile("" : "+r"(a0r));
    ((Msg6II *)&m)->a4 = va4;
    __asm__ volatile("" : : "m"(((Msg6II *)&m)->a4));
    m.a0 = pAC30;
    __asm__ volatile("" : : "m"(m.a0));
    ((Msg6II *)&m)->a5 = 0;
    func_01B17410(a0r);

    m.a0 = pAC30;
    __asm__ volatile("" : : "m"(m.a0));
    a0r = s0;
    __asm__ volatile("" : "+r"(a0r));
    m.a1 = 0;
    func_01B173D8(a0r);
}

static inline CamTargetObj *call_func_01B13958_c0(void) {
    union {
        struct { void *a0; void *a1; void *a2; } m;
        u8 pad[0x38];
    } u;
    register u32 r2 __asm__("$3") = 0x01B00000;
    register u32 r1 __asm__("$2") = 0x01B00000;
    register void **mp __asm__("$4");
    u32 s0_hi;
    CamTargetObj *c80;
    __asm__ volatile("" : "+r"(r2));
    __asm__ volatile("" : "+r"(r1));
    r2 += 0x5600;
    __asm__ volatile("" : "+r"(r2));
    r1 += 0x0F70;
    __asm__ volatile("" : "+r"(r1));
    mp = (void **)&u.m;
    __asm__ volatile("" : "+r"(mp));
    u.m.a2 = (void *)r2;
    __asm__ volatile("" : : "m"(u.m.a2));
    s0_hi = 0x01B00000;
    __asm__ volatile("" : "+r"(s0_hi));
    mp[1] = (void *)r1;
    __asm__ volatile("" : : "m"(mp[1]));
    c80 = (CamTargetObj *)(s0_hi + 0x4C80);
    __asm__ volatile("" : "+r"(c80));
    u.m.a0 = c80;
    func_01B13958(mp);
    return c80;
}

static inline void call_func_01B0F560_r(void *a0, void *a1) {
    struct { void *a0; void *a1; } m;
    register void *r0 __asm__("$3") = a0;
    __asm__("" : "+r"(r0));
    m.a1 = a1;
    m.a0 = r0;
    func_01B0F560(&m);
}

static inline CharObj *ptr_char(CharObj *p) {
    __asm__("" : "+r"(p));
    return p;
}

static inline CamTargetObj *ptr_cam(CamTargetObj *p) {
    __asm__("" : "+r"(p));
    return p;
}

static inline s32 read_s32_fresh(s32 *p) {
    __asm__("" : "+r"(p));
    return *p;
}

void func_01B0C300(ArgC300 *arg)
{
    u8 pad10[0x40];
    float vec1[4];
    u8 pad50[0x10];
    CharObj *p4AF0 = &D_01B04AF0;
    RotObj *p51B0_91 = &D_01B051B0;
    FadeObj *p4330 = &D_01B04330;
    register WorkC300 *w __asm__("$30") = arg->work;

    (void)pad10;
    (void)pad50;

loop:
    switch (w->state) {
    case 0:
    {
        CamTargetObj *c80 = call_func_01B13958_c0();
        c80->x = 0.0f;
        c80->y = -50.0f;
        c80->z = 70.0f;
        w->w2C = 0;
        w->state++;
        break;
    }
    case 1:
        if (w->w2C >= 2) {
            w->state = 90;
        }
        break;
    case 90:
    {
        do_case_90(p4330);
        w->state++;
        break;
    }
    case 91:
        D_01B04F70.x = -10.0f;
        D_01B04F70.y = 0.0f;
        D_01B04F70.z = -60.0f;
        D_01B04F70.w = 1.0f;
        p51B0_91->x = 0;
        func_001CE050(D_01B00B84, 179);
        func_00110A88(ptr_char(&D_01B04B90_8)->p58, 0);
        w->w2C = 0;
        w->state++;
        break;
    case 92:
        if (w->w2C >= 32) {
            do_case_92();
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
            do_case_94();
            w->state++;
        }
        break;
    case 95:
        if (w->w2C >= 60) {
            do_case_95();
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
        *(volatile s32 *)&D_01B0ACC0 = 10000;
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
        call_func_01B0F560_r(&D_01B04B90_11, vec1);
        {
            register CharObj *r12 __asm__("$4") = &D_01B04B90_12;
            register CharObj *r13 __asm__("$2") = &D_01B04B90_13;
            void *m;
            register void **mp __asm__("$4");
            __asm__("" : "+r"(r12), "+r"(r13));
            *(volatile s32 *)&r12->w6C = 0;
            mp = &m;
            __asm__ volatile("" : "+r"(mp), "+r"(r13));
            m = r13;
            func_01B0FBD8(mp);
        }
        {
            register CharObj *r14 __asm__("$3") = &D_01B04B90_14;
            __asm__("" : "+r"(r14));
            call_func_01B0FAD0(r14);
        }
        call_func_01B18CD8(arg->p0);
        break;
    }

    w->w2C++;
    w->w28++;
}
