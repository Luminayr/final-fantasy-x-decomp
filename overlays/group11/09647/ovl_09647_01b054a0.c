#include "common.h"

typedef struct {
    u8 pad0000[0x400];
    u8 sub400[0x18];   /* 0x400 */
    u8 sub418[0x18];   /* 0x418 */
    u8 sub430[0x110];  /* 0x430 */
    u8 sub540[0x2440]; /* 0x540 */
    u8 sub2980[0x20];  /* 0x2980 */
    float v29A0[4];    /* 0x29A0 */
    u8 sub29B0[0x30];  /* 0x29B0 */
    u8 sub29E0[0x150]; /* 0x29E0 */
    s32 w2B30;         /* 0x2B30 */
    s32 w2B34;         /* 0x2B34 */
    s32 w2B38;         /* 0x2B38 */
    s32 w2B3C;         /* 0x2B3C */
    s32 w2B40;         /* 0x2B40 */
    u8 pad2B44[4];
    s32 w2B48;         /* 0x2B48 */
    float f2B4C;       /* 0x2B4C */
    s32 w2B50;         /* 0x2B50 */
} Obj54A0;

typedef struct {
    void *p00;
    void *p04;
    void *p08;
    union {
        void *p;
        struct {
            u16 h0;
            u16 h2;
        } h;
    } u0C;
    void *p10;
    void *p14;
    void *p18;
    void *p1C;
} Msg54A0;

extern u8 D_01B04EB8[];
extern u8 D_01B05310[];
extern u8 D_01B00A60[];
extern u8 D_01B00A78[];
extern u8 D_01B00AB8[];
extern u8 D_01B00830[];
extern u8 D_01B011B0[];
extern u8 D_01B01380[];
extern u8 D_01B00FD0[];
extern void *D_01B00A40;
extern s32 D_01B00668;
extern s32 D_01B011E0;

extern void func_01B15FB8(void *);
extern void func_01B163C0(void *);
extern void func_01B0FC38(void *);
extern void func_01B107A0(void *);
extern void func_01B12030(void *);
extern void func_01B0A618(void *);
extern void func_01B09968(void *);
extern void func_002DD0B0(void *, void *);
extern void *func_002B49A0(s32, s32, s32);
extern s32 func_001ACEA0(void);

void func_01B054A0(Obj54A0 *s1_arg, void *a1)
{
    register Obj54A0 *s1 __asm__("$17") = s1_arg;
    void *unused[8];
    union {
        Msg54A0 m;
        struct {
            void *pad[4];
            void *w[6];
        } b;
    } u;
    struct {
        void *a1;
        s32 flag;
        void *sub418;
        void *sub430;
    } sp;
    Msg54A0 *p;
    void **q;
    register s32 s5_val __asm__("$21");
    u8 *s3_400;
    register u8 *s7_2980 __asm__("$23");
    u8 *s8_29b0;
    u8 *s4_29e0;
    u8 *s6_830;
    void *r9;
    void *r4;

    p = &u.m;
    *(void *volatile *)&sp.a1 = a1;
    s5_val = 1;
    *(void *volatile *)&p->p04 = D_01B04EB8;
    __asm__("" : "+r"(s1) : "m"(p->p04));
    s3_400 = s1->sub400;
    {
        register void *v0_418 __asm__("$2");
        register void *a0p __asm__("$4");
        __asm__("" : "+r"(s1) : "r"(s3_400));
        v0_418 = s1->sub418;
        __asm__("" : "+r"(v0_418) : : "$4");
        a0p = p;
        __asm__("" : "+r"(a0p), "=m"(u.m.p00));
        *(void *volatile *)&u.m.p00 = s3_400;
        __asm__("" : "+r"(s1) : "m"(u.m.p00));
        s7_2980 = s1->sub2980;
        __asm__("" : "=m"(u.m.p08) : "r"(s7_2980), "m"(u.m.p00));
        *(void *volatile *)&u.m.p08 = s1;
        __asm__("" : "+r"(s1) : "m"(u.m.p08));
        s8_29b0 = s1->sub29B0;
        __asm__("" : "=m"(sp.sub418) : "r"(s8_29b0), "m"(u.m.p08));
        *(void *volatile *)&sp.sub418 = v0_418;
        __asm__("" : "+r"(s1) : "m"(sp.sub418));
        s4_29e0 = s1->sub29E0;
        func_01B15FB8(a0p);
    }

    *(void *volatile *)&u.m.p04 = s3_400;
    __asm__("" : "=m"(u.m.p00) : "m"(u.m.p04));
    u.m.p00 = D_01B00A60;
    func_01B163C0(p);
    *(s32 volatile *)&s1->w2B3C = s5_val;

    {
        register void *v0_5310 __asm__("$2") = D_01B05310;
        register void *v1_418 __asm__("$3");
        __asm__("" : "+r"(v0_5310));
        v1_418 = *(void *volatile *)&sp.sub418;
        __asm__("" : "+r"(v1_418));
        *(void *volatile *)&u.m.p00 = v1_418;
        *(void *volatile *)&p->p04 = v0_5310;
        v0_5310 = s1->sub430;
        __asm__("" : "+r"(v0_5310));
        *(void *volatile *)&u.m.p08 = s1;
        sp.sub430 = v0_5310;
        func_01B15FB8(p);
    }

    {
        register void *v1_418 __asm__("$3") = *(void *volatile *)&sp.sub418;
        register void *a0p __asm__("$4") = p;
        __asm__("" : "+r"(v1_418), "+r"(a0p), "=m"(sp.flag));
        *(s32 volatile *)&sp.flag = s5_val;
        *(void *volatile *)&u.m.p00 = D_01B00A60;
        __asm__("" : : "r"(D_01B00A60), "r"(D_01B00A60));
        s5_val = 90;
        __asm__("" : "+r"(s5_val), "+r"(v1_418) : "m"(u.m.p00));
        u.m.p04 = v1_418;
        func_01B163C0(a0p);
    }
    *(s32 volatile *)&s1->w2B40 = 0;

    *(void *volatile *)&u.m.p00 = s7_2980;
    p->p04 = D_01B00A78;
    func_01B0FC38(p);
    __asm__("" : : "r"(p), "r"(p), "r"(p), "r"(p));

    { register float f1 __asm__("$f0") = 1.0f;
      __asm__("" : "+f"(f1), "=m"(u.m.p00));
      *(void *volatile *)&u.m.p00 = s8_29b0;
      *(void *volatile *)&p->p04 = D_01B00A78;
      *(float volatile *)&s1->v29A0[3] = f1;
      *(float volatile *)&s1->v29A0[0] = f1;
      *(float volatile *)&s1->v29A0[1] = f1;
      __asm__("" : "+f"(f1) : "m"(s1->v29A0[1]));
      s1->v29A0[2] = f1; }
    func_01B107A0(p);

    q = u.b.w;
    u.b.w[0] = s4_29e0;
    q[3] = D_01B011B0;
    s6_830 = D_01B00830;
    u.b.w[4] = s8_29b0;
    u.b.w[5] = s7_2980;
    q[1] = D_01B00A78;
    q[2] = s6_830;
    func_01B12030(q);

    {
        register s32 a1_16 __asm__("$5") = 16;
        register void *a2_a40 __asm__("$6") = D_01B00A40;
        register void *v1_1380 __asm__("$3");
        register s32 v0_64 __asm__("$2");
        register void *a0p __asm__("$4");
        __asm__("" : "+r"(a1_16), "+r"(a2_a40) : : "$2");
        *(void *volatile *)&p->p04 = D_01B00A78;
        v0_64 = 64;
        *(u16 volatile *)&u.m.u0C.h.h0 = v0_64;
        *(void *volatile *)&u.m.p10 = s4_29e0;
        __asm__("" : "+r"(p) : "m"(u.m.p10));
        a0p = p;
        __asm__("" : "+r"(a0p), "=m"(u.m.u0C.h.h2) : "m"(u.m.p10));
        *(u16 volatile *)&u.m.u0C.h.h2 = a1_16;
        *(void *volatile *)&p->p18 = D_01B01380;
        v1_1380 = *(void *volatile *)&sp.a1;
        __asm__("" : "+r"(v1_1380));
        {
            register void *v0_430 __asm__("$2") = *(void *volatile *)&sp.sub430;
            __asm__("" : "+r"(v0_430));
            *(void *volatile *)&u.m.p08 = s1;
            *(void *volatile *)&u.m.p1C = a2_a40;
            *(void *volatile *)&u.m.p00 = v0_430;
            u.m.p14 = v1_1380;
            func_01B0A618(a0p);
        }
    }

    func_002DD0B0(D_01B011B0 + 0x20, D_01B00FD0);

    {
        register s32 d668 __asm__("$4") = D_01B00668;
        register s32 cond __asm__("$2") = D_01B011E0;
        register s32 fl __asm__("$3");
        __asm__("" : "+r"(d668), "+r"(cond));
        fl = *(s32 volatile *)&sp.flag;
        if (cond != 1) {
            fl = 0;
        }
        sp.flag = fl;
        r9 = func_002B49A0(d668, 9, 0);
    }
    r4 = func_002B49A0(D_01B00668, 4, 0);
    {
        register void *v1_540 __asm__("$3");
        register void *a1_ab8 __asm__("$5");
        register void *v0_fl __asm__("$2");
        *(void *volatile *)&p->p08 = s6_830;
        v1_540 = s1->sub540;
        __asm__("" : "+r"(v1_540) : "m"(p->p08));
        a1_ab8 = D_01B00AB8;
        *(void *volatile *)&u.m.p00 = v1_540;
        __asm__("" : "+r"(a1_ab8) : "m"(u.m.p00));
        *(void *volatile *)&p->p04 = a1_ab8;
        *(void *volatile *)&u.m.p18 = r4;
        v1_540 = *(void *volatile *)&sp.sub430;
        v0_fl = (void *)*(s32 volatile *)&sp.flag;
        __asm__("" : "+r"(v1_540), "+r"(v0_fl));
        *(void *volatile *)&u.m.u0C.p = v1_540;
        v1_540 = *(void *volatile *)&sp.a1;
        __asm__("" : "+r"(v1_540));
        *(void *volatile *)&u.m.p14 = r9;
        *(void *volatile *)&u.m.p10 = v1_540;
        u.m.p1C = v0_fl;
        func_01B09968(p);
    }

    s1->w2B30 = ((func_001ACEA0() % 20) << 14) / s5_val;
    { s32 q = ((func_001ACEA0() % 20) << 14) / s5_val;
      register s32 d __asm__("$4") = 90;
      __asm__("" : "+r"(q) : "r"(d));
      s1->w2B34 = q;
    }
    { s32 q = ((func_001ACEA0() % 20) << 14) / s5_val;
      register s32 d __asm__("$4") = 90;
      __asm__("" : "+r"(q) : "r"(d));
      s1->w2B38 = q;
    }
    *(s32 volatile *)&s1->w2B50 = 0;
    *(float volatile *)&s1->f2B4C = 1.6f;
    s1->w2B48 = 0;
}
