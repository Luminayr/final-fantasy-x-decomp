/* PAL 0x01B02500, container 09306 (1,292 B). */
#include "common.h"

typedef struct Obj2500 {
    u8 pad00[0x18];
    u32 state; /* 0x18 */
    u8 pad1C[0x10];
    s32 timer; /* 0x2C */
} Obj2500;

typedef struct Arg2500 {
    void *p00;
    Obj2500 *p04;
} Arg2500;

typedef struct Sub0F10 {
    u8 pad00[0x58];
    s32 w58; /* 0x58 */
} Sub0F10;

typedef struct Sub1080 {
    u8 pad00[0x150];
    s32 w150; /* 0x150 */
    s32 w154; /* 0x154 */
} Sub1080;

typedef struct Sub1310 {
    u8 pad00[0x20];
    s32 w20;   /* 0x20 */
    s32 w24;   /* 0x24 */
    float f28; /* 0x28 */
    float f2C; /* 0x2C */
} Sub1310;

typedef struct Sub12B0 {
    u8 pad00[0x20];
    float f20; /* 0x20 */
    float f24; /* 0x24 */
    float f28; /* 0x28 */
    float f2C; /* 0x2C */
} Sub12B0;

typedef struct Sub1040 {
    u8 pad00[0x34];
    u8 b34; /* 0x34 */
} Sub1040;

typedef struct Sub0FB0 {
    u8 pad00[0x30];
    s32 w30; /* 0x30 */
    s32 w34; /* 0x34 */
    s32 w38; /* 0x38 */
} Sub0FB0;

typedef struct Sub13A0 {
    u8 pad00[0x14C];
    u8 b14C; /* 0x14C */
} Sub13A0;

typedef struct Sub1740 {
    u8 pad00[0x38];
} Sub1740;

typedef struct Msg48A8 {
    void *p00;
    void *p04;
    s32 w08;
    u8 b0C;
    u8 pad0D[3];
} Msg48A8;

typedef struct Msg42C0 {
    void *p00;
    float f04;
    void *p08;
    s32 w0C;
} Msg42C0;

typedef struct Msg4250 {
    void *p00;
    void *p04;
    float f08;
} Msg4250;

typedef struct Msg41E0 {
    void *p00;
    float f04;
} Msg41E0;

extern void *D_01B005A0;
extern void *D_01B005A0_b;
extern s32 D_01B005A8;
extern u8 D_01B006D0[];
extern u8 D_01B00700[];
extern u8 D_01B00730[];
extern u8 D_01B00760[];
extern u8 D_01B00988[];
extern u8 D_01B00988_b[];
extern u8 D_01B00988_c[];
extern u8 D_01B00988_d[];
extern u8 D_01B00988_e[];
extern u8 D_01B009A8[];
extern void *D_01B00A44;
extern Sub0F10 D_01B00F10;
extern Sub0FB0 D_01B00FB0;
extern Sub1040 D_01B01040;
extern Sub1080 D_01B01080;
extern u8 D_01B011E0[];
extern u8 D_01B01270[];
extern Sub12B0 D_01B012B0;
extern Sub1310 D_01B01310;
extern Sub13A0 D_01B013A0;
extern u8 D_01B01640[];
extern Sub1740 D_01B01740[2];
extern u8 D_01B017B0[];
extern u8 D_01B0FDF0[];
extern void *D_01B0FE1C;

extern s32 MsGetChrHandle(s32);
extern void func_001CE050(s32, s32);
extern s32 MsEffectCheckMotion(s32);
extern void MsEffectEndMotion(s32, s32);

extern void func_01B02470(void *);
extern void func_01B041E0(void *);
extern void func_01B04250(void *);
extern void func_01B042C0(void *);
extern void func_01B048A8(void *);
extern void func_01B07648(void *);
extern void func_01B07B18(void *);
extern void func_01B08658(void *);
extern void func_01B092D8(void *);
extern void func_01B09B40(void *);
extern void func_01B0AA78(void *);
extern void func_01B0C330(void *);
extern void func_01B0D1A8(void *);
extern void func_01B0D1E0(void *);
extern void func_01B0DA50(void *);
extern void func_01B0EAA8(void *);

void func_01B02500(Arg2500 *a0)
{
    union {
        struct {
            union {
                void *w[4];
                Msg48A8 m48a8;
                Msg42C0 m42c0;
            } m0; /* sp+0x00 */
            union {
                void *w[6];
                float f[4];
            } m1; /* sp+0x10 */
        } a;
        struct {
            u8 pad00[0x20];
            union {
                void *w[6];
                Msg4250 m4250;
                Msg41E0 m41e0;
            } m2; /* sp+0x20 */
        } b;
        struct {
            u8 pad00[0x30];
            void *m3[6]; /* sp+0x30 */
        } c;
        struct {
            u8 pad00[0x50];
            void *m50; /* sp+0x50 */
        } d;
    } st;
#define msg0 (st.a.m0)
#define msg1 (st.a.m1)
#define msg2 (st.b.m2)
#define msg3 (st.c.m3)
#define msg50 (st.d.m50)
    Obj2500 *fp = a0->p04;

    {
        s32 state = fp->state;
        if (state == 12)
            goto case_12;
        if ((u32)state < 13) {
            {
                register s32 c10 __asm__("$4") = 10;
                if (state == c10)
                    goto case_10;
            }
            if ((u32)state >= 11)
                goto case_11;
            if (state == 0)
                goto case_0;
            goto done;
        }
        if (state == 61)
            goto case_61;
        if ((u32)state < 62) {
            if (state == 60)
                goto case_60;
            goto done;
        }
        if (state == 10000)
            goto case_10000;
        goto done;
    }

case_0:
    {
        register u32 h5a8 __asm__("$3");
        register u32 h6 __asm__("$4");
        s32 w08;
        register u8 *s1 __asm__("$17");
        register Sub0F10 *s6 __asm__("$22");
        register u32 h2 __asm__("$18");
        register u32 h5 __asm__("$21");
        register u32 h4 __asm__("$20");
        register u32 h3 __asm__("$19");
        register u32 h0 __asm__("$16");
        Sub1080 *s2;
        Sub1310 *s0;
        Sub0FB0 *s4;
        Sub1040 *s5;
        u8 *s3;
        void **s7;

        h5a8 = 0x01B00000;
        __asm__ volatile("" : "+r"(h5a8));
        h6 = 0x01B00000;
        __asm__ volatile("" : "+r"(h6), "+r"(h5a8));
        w08 = *(s32 *)(h5a8 + 0x05A8);
        __asm__ volatile("" : "+r"(w08), "+r"(h6));
        s1 = D_01B00988;
        __asm__ volatile("" : "+r"(s1), "+r"(h6));
        s6 = (Sub0F10 *)(h6 + 0x0F10);
        __asm__ volatile("" : "+r"(s6));
        h2 = 0x01B00000;
        __asm__ volatile("" : "+r"(h2));
        h5 = 0x01B00000;
        __asm__ volatile("" : "+r"(h5));
        h4 = 0x01B00000;
        __asm__ volatile("" : "+r"(h4));
        h3 = 0x01B00000;
        __asm__ volatile("" : "+r"(h3));
        h0 = 0x01B00000;
        __asm__ volatile("" : "+r"(h0));
        s2 = (Sub1080 *)(h2 + 0x1080);
        __asm__ volatile("" : "+r"(s2));
        s0 = (Sub1310 *)(h0 + 0x1310);
        __asm__ volatile("" : "+r"(s0));
        s4 = (Sub0FB0 *)(h4 + 0x0FB0);
        __asm__ volatile("" : "+r"(s4));
        s5 = (Sub1040 *)(h5 + 0x1040);
        __asm__ volatile("" : "+r"(s5));
        s3 = (u8 *)(h3 + 0x1270);
        __asm__ volatile("" : "+r"(s3));

        msg0.m48a8.w08 = w08;
        msg0.m48a8.p00 = s6;
        msg0.m48a8.p04 = s1;
        msg0.m48a8.b0C = 0;
        func_01B048A8(&msg0);

        {
            register void *v0 __asm__("$2") = D_01B006D0;
            register void *v1 __asm__("$3") = D_01B00730;
            register void *a1 __asm__("$5") = D_01B00700;
            s7 = msg1.w;
            s7[1] = s1;
            __asm__ volatile("" : : : "memory");
            s7[2] = v0;
            s7[3] = v1;
            s7[4] = a1;
            msg1.w[0] = s2;
            func_01B0C330(s7);
        }

        {
            register s32 v0 __asm__("$2") = s6->w58;
            register s32 v1 __asm__("$3") = 0xC;
            register void **a0m __asm__("$4");
            __asm__ volatile("" : "+r"(v0), "+r"(v1));
            s2->w154 = v1;
            a0m = msg0.w;
            __asm__ volatile("" : "+r"(v0), "+r"(a0m) : : "memory");
            s2->w150 = v0;
            __asm__ volatile("" : "+r"(a0m) : : "memory");
            msg0.w[0] = s0;
            msg0.w[1] = s1;
            func_01B07648(a0m);
        }

        {
            register float f1 __asm__("$f1") = 15.0f;
            register void **a0m __asm__("$4");
            register float f0 __asm__("$f0");
            __asm__ volatile("" : "+f"(f1));
            a0m = msg0.w;
            __asm__ volatile("" : "+f"(f1), "+r"(a0m));
            f0 = 1.0f;
            __asm__ volatile("" : "+f"(f1), "+f"(f0), "+r"(a0m));
            s0->f28 = f1;
            __asm__ volatile("" : "+f"(f0), "+r"(a0m) : : "memory");
            s0->f2C = f0;
            __asm__ volatile("" : "+r"(a0m) : : "memory");
            msg0.w[0] = s3;
            __asm__ volatile("" : "+r"(a0m) : : "memory");
            msg0.w[2] = s0;
            __asm__ volatile("" : "+r"(a0m) : : "memory");
            msg0.w[3] = s2;
            __asm__ volatile("" : "+r"(a0m) : : "memory");
            s0->w20 = 0;
            __asm__ volatile("" : "+r"(a0m) : : "memory");
            s0->w24 = 0;
            __asm__ volatile("" : "+r"(a0m) : : "memory");
            msg0.w[1] = s1;
            func_01B08658(a0m);
        }

        {
            register u32 hv0 __asm__("$2") = 0x01B00000;
            s32 r;
            register s32 c12 __asm__("$2");
            register void *d11e0 __asm__("$3");
            register void **a0m __asm__("$4");
            __asm__ volatile("" : "+r"(hv0));
            r = MsGetChrHandle(*(s32 *)(hv0 + 0x05A8));
            msg0.w[2] = (void *)r;
            __asm__ volatile("" : : : "memory");
            d11e0 = D_01B011E0;
            __asm__ volatile("" : "+r"(d11e0));
            c12 = 0xC;
            __asm__ volatile("" : "+r"(d11e0), "+r"(c12));
            msg0.w[0] = d11e0;
            a0m = msg0.w;
            __asm__ volatile("" : "+r"(a0m), "+r"(c12) : : "memory");
            msg0.w[3] = (void *)c12;
            __asm__ volatile("" : "+r"(a0m) : : "memory");
            msg0.w[1] = s1;
            func_01B07B18(a0m);
        }

        msg0.w[0] = s5;
        msg0.w[1] = s1;
        func_01B092D8(&msg0);

        {
            register u32 hv1 __asm__("$3") = 0x01B00000;
            register void **a0m __asm__("$4");
            u8 b;
            __asm__ volatile("" : "+r"(hv1));
            a0m = msg0.w;
            __asm__ volatile("" : "+r"(hv1), "+r"(a0m));
            b = *(u8 *)(hv1 + 0x05A8);
            msg0.w[1] = s1;
            s5->b34 = b;
            msg0.w[2] = s5;
            msg0.w[0] = s4;
            func_01B09B40(a0m);
        }

        {
            register s32 c5461 __asm__("$2") = 0x1555;
            register void *d17b0 __asm__("$4");
            __asm__ volatile("" : "+r"(c5461));
            d17b0 = D_01B017B0;
            s4->w30 = c5461;
            __asm__ volatile("" : "+r"(d17b0) : : "memory");
            s4->w38 = 0;
            __asm__ volatile("" : "+r"(d17b0) : : "memory");
            s4->w34 = 0;
            func_01B02470(d17b0);
        }

        {
            register s32 c10 __asm__("$4") = 10;
            fp->state = c10;
        }
    }
    /* fallthrough */

case_10:
    {
        {
            register u32 hv0 __asm__("$2") = 0x01B00000;
            register s32 a1v __asm__("$5");
            __asm__ volatile("" : "+r"(hv0));
            a1v = 0xB2;
            __asm__ volatile("" : "+r"(hv0), "+r"(a1v));
            func_001CE050(*(s32 *)(hv0 + 0x05A8), a1v);
        }

        {
            register u32 hv1 __asm__("$3") = 0x01B00000;
            register u32 hf10 __asm__("$4");
            register void *a44 __asm__("$5");
            register void *f10 __asm__("$2");
            register s32 cneg __asm__("$6");
            register void **a0m __asm__("$4");
            __asm__ volatile("" : "+r"(hv1));
            hf10 = 0x01B00000;
            __asm__ volatile("" : "+r"(hv1), "+r"(hf10));
            a44 = *(void **)(hv1 + 0x0A44);
            __asm__ volatile("" : "+r"(a44), "+r"(hf10));
            f10 = (void *)(hf10 + 0x0F10);
            __asm__ volatile("" : "+r"(a44), "+r"(f10));
            cneg = -0x71C;
            __asm__ volatile("" : "+r"(a44), "+r"(f10), "+r"(cneg));
            msg0.m42c0.p00 = f10;
            a0m = msg0.w;
            msg0.m42c0.p08 = a44;
            msg0.m42c0.w0C = cneg;
            func_01B042C0(a0m);
        }

        {
            float z = 0.0f;
            register Msg4250 *v0 __asm__("$2");
            register float f04 __asm__("$f1");
            register Msg4250 *a0m __asm__("$4");
            register void *p00 __asm__("$3");
            register float f02 __asm__("$f2");
            register float *s7 __asm__("$23") = msg1.f;
            __asm__ volatile("" : "+f"(z));
            v0 = &msg2.m4250;
            __asm__ volatile("" : "+r"(v0));
            f04 = msg0.m42c0.f04;
            a0m = v0;
            __asm__ volatile("" : "+f"(f04), "+r"(a0m), "+r"(v0));
            p00 = msg0.m42c0.p00;
            f02 = 0.02f;
            __asm__ volatile("" : "+f"(z), "+f"(f02), "+r"(p00));
            msg1.f[0] = z;
            msg1.f[1] = f04;
            __asm__ volatile("" : "+f"(z) : : "memory");
            msg1.f[3] = z;
            __asm__ volatile("" : "+f"(z) : : "memory");
            msg1.f[2] = z;
            __asm__ volatile("" : "+r"(p00), "+r"(v0), "+r"(a0m) : : "memory");
            msg2.m4250.p00 = p00;
            v0->p04 = s7;
            __asm__ volatile("" : "+f"(f02), "+r"(v0), "+r"(a0m) : : "memory");
            v0->f08 = f02;
            func_01B04250(a0m);
        }

        fp->timer = 0;
        fp->state++;
    }
    /* fallthrough */

case_11:
    if (fp->timer >= 0x19) {
        Sub12B0 *s0 = &D_01B012B0;
        register u32 h4 __asm__("$20");
        register u32 h5 __asm__("$21");
        register u32 h2 __asm__("$18");
        register u32 h3 __asm__("$19");
        Sub13A0 *s4;
        u8 *s2;
        Sub0FB0 *s3;
        u8 *s5;
        void **s1;
        register u32 hv0 __asm__("$2");
        register void *v0 __asm__("$2");

        hv0 = 0x01B00000;
        __asm__ volatile("" : "+r"(s0), "+r"(hv0));
        s1 = msg2.w;
        msg2.w[0] = s0;
        __asm__ volatile("" : "+r"(s1), "+r"(hv0) : : "memory");
        v0 = (void *)(hv0 + 0x0988);
        __asm__ volatile("" : "+r"(v0), "+r"(s1) : : "memory");
        h4 = 0x01B00000;
        __asm__ volatile("" : "+r"(h4));
        h5 = 0x01B00000;
        __asm__ volatile("" : "+r"(h5));
        h2 = 0x01B00000;
        __asm__ volatile("" : "+r"(h2));
        h3 = 0x01B00000;
        __asm__ volatile("" : "+r"(h3));
        s4 = (Sub13A0 *)(h4 + 0x13A0);
        __asm__ volatile("" : "+r"(s4));
        s2 = (u8 *)(h2 + 0x11E0);
        __asm__ volatile("" : "+r"(s2));
        s3 = (Sub0FB0 *)(h3 + 0x0FB0);
        __asm__ volatile("" : "+r"(s3));
        s5 = (u8 *)(h5 + 0x1640);
        __asm__ volatile("" : "+r"(s5));
        s1[1] = v0;
        func_01B07648(s1);

        {
            register u32 hd760 __asm__("$2");
            register void *d760 __asm__("$2");
            register float f0 __asm__("$f0");
            register void **q __asm__("$3");
            register float f1 __asm__("$f1");
            register void **a0m __asm__("$4");
            hd760 = 0x01B00000;
            __asm__ volatile("" : "+r"(hd760));
            msg3[0] = s4;
            f0 = 1.0f;
            __asm__ volatile("" : "+f"(f0), "+r"(hd760) : : "memory");
            q = msg3;
            __asm__ volatile("" : "+r"(q), "+r"(hd760));
            d760 = (void *)(hd760 + 0x0760);
            f1 = 0.15f;
            __asm__ volatile("" : "+f"(f1), "+r"(q), "+r"(d760) : : "memory");
            q[2] = d760;
            a0m = q;
            __asm__ volatile("" : "+r"(a0m), "+f"(f0), "+f"(f1) : : "memory");
            s0->f28 = f0;
            __asm__ volatile("" : "+f"(f1) : : "memory");
            {
                register void *d988 __asm__("$2") = D_01B00988_c;
                s0->f2C = f1;
                __asm__ volatile("" : "+r"(d988) : : "memory");
                msg3[3] = s2;
                msg3[4] = s3;
                msg3[5] = s0;
                s0->f20 = f0;
                __asm__ volatile("" : "+f"(f0) : : "memory");
                s0->f24 = f0;
                q[1] = d988;
                func_01B0AA78(a0m);
            }
        }

        {
            register void *fe1c __asm__("$6");
            register void *d9a8 __asm__("$3");
            register u8 one __asm__("$2");
            register void *fdf0 __asm__("$5");
            msg2.w[0] = s5;
            fe1c = D_01B0FE1C;
            __asm__ volatile("" : "+r"(fe1c) : : "memory");
            d9a8 = D_01B009A8;
            one = 1;
            __asm__ volatile("" : "+r"(d9a8), "+r"(one));
            s4->b14C = one;
            __asm__ volatile("" : "+r"(d9a8) : : "memory");
            fdf0 = D_01B0FDF0;
            s1[1] = d9a8;
            __asm__ volatile("" : "+r"(fdf0), "+r"(fe1c) : : "memory");
            msg2.w[3] = fe1c;
            s1[4] = fdf0;
            msg2.w[2] = s4;
            msg2.w[5] = 0;
            func_01B0DA50(s1);
        }

        {
            void *a0p = D_01B005A0;
            Sub1740 *p0 = &D_01B01740[0];
            register Sub1740 *p1 __asm__("$19");
            register u8 *d6d0 __asm__("$18");
            register void *d988 __asm__("$2");
            register void **a0m __asm__("$4");

            __asm__("" : "+r"(p0) : "r"(a0p));
            msg2.w[0] = p0;
            __asm__ volatile("" : "+r"(a0p) : : "memory");
            d6d0 = D_01B006D0;
            msg2.w[4] = a0p;
            __asm__ volatile("" : "+r"(d6d0) : : "memory");
            d988 = D_01B00988_d;
            a0m = s1;
            __asm__ volatile("" : "+r"(d988), "+r"(a0m));
            p1 = p0 + 1;
            __asm__ volatile("" : "+r"(d988), "+r"(p1), "+r"(a0m));
            s1[1] = d988;
            msg2.w[2] = s4;
            s1[3] = d6d0;
            msg2.w[5] = 0;
            func_01B0D1E0(a0m);

            msg2.w[0] = p0;
            msg2.w[1] = 0;
            func_01B0D1A8(s1);

            {
                register void *a0p2 __asm__("$2") = D_01B005A0_b;
                register void *d988_2 __asm__("$4") = D_01B00988_e;
                register void *one __asm__("$3");
                __asm__ volatile("" : "+r"(a0p2), "+r"(d988_2));
                s1[1] = d988_2;
                __asm__ volatile("" : "+r"(a0p2) : : "memory");
                one = (void *)1;
                __asm__ volatile("" : "+r"(one), "+r"(a0p2) : : "memory");
                msg2.w[2] = s4;
                a0m = s1;
                __asm__ volatile("" : "+r"(a0m), "+r"(one), "+r"(a0p2) : : "memory");
                s1[3] = d6d0;
                msg2.w[4] = a0p2;
                s1[5] = one;
                msg2.w[0] = p1;
                func_01B0D1E0(a0m);
            }

            msg2.w[0] = p1;
            msg2.w[1] = 0;
            func_01B0D1A8(s1);
        }

        fp->timer = 0;
        fp->state++;
    }
    goto done;

case_12:
    if (fp->timer >= 5) {
        fp->timer = 0;
        fp->state = 60;
    }
    goto done;

case_60:
    if (fp->timer >= 0x87) {
        Msg41E0 *v1;
        msg2.m41e0.p00 = &D_01B00F10;
        v1 = &msg2.m41e0;
        v1->f04 = 0.01f;
        func_01B041E0(v1);
        fp->state++;
    }
    goto done;

case_61:
    if (MsEffectCheckMotion(D_01B005A8) != 0) {
        MsEffectEndMotion(D_01B005A8, 0);
        fp->state = 10000;
    }
    goto done;

case_10000:
    msg50 = a0->p00;
    func_01B0EAA8(&msg50);

done:
    fp->timer++;
}
