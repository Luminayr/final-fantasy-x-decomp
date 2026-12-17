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

typedef struct Sub1040_09306 {
    u8 pad00[0x34];
    u8 b34; /* 0x34 */
} Sub1040_09306;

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
extern Sub1040_09306 D_01B01040;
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

struct Chr;
extern void *MsGetChrHandle(int arg);
extern int func_001CE050(s32, s32);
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
            goto case_12; /* DEBT(GOTO): preserve ee-gcc CFG */
        if ((u32)state < 13) {
            {
                register s32 c10 __asm__("$4") = 10; /* DEBT(REG): pin to match ee-gcc register allocation */
                if (state == c10)
                    goto case_10; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
            if ((u32)state >= 11)
                goto case_11; /* DEBT(GOTO): preserve ee-gcc CFG */
            if (state == 0)
                goto case_0; /* DEBT(GOTO): preserve ee-gcc CFG */
            goto done;
        }
        if (state == 61)
            goto case_61; /* DEBT(GOTO): preserve ee-gcc CFG */
        if ((u32)state < 62) {
            if (state == 60)
                goto case_60; /* DEBT(GOTO): preserve ee-gcc CFG */
            goto done;
        }
        if (state == 10000)
            goto case_10000; /* DEBT(GOTO): preserve ee-gcc CFG */
        goto done;
    }

case_0:
    {
        register u32 h5a8 __asm__("$3"); /* DEBT(REG): pin to match ee-gcc register allocation */
        register u32 h6 __asm__("$4"); /* DEBT(REG): pin to match ee-gcc register allocation */
        s32 w08;
        u8 *s1;
        Sub0F10 *s6;
        register u32 h2 __asm__("$18"); /* DEBT(REG): pin to match ee-gcc register allocation */
        u32 h5;
        u32 h4;
        register u32 h3 __asm__("$19"); /* DEBT(REG): pin to match ee-gcc register allocation */
        u32 h0;
        Sub1080 *s2;
        Sub1310 *s0;
        Sub0FB0 *s4;
        Sub1040_09306 *s5;
        u8 *s3;
        void **s7;

        h5a8 = 0x01B00000;
        h6 = 0x01B00000;
        w08 = *(s32 *)(h5a8 + 0x05A8);
        __asm__ volatile("" : "+r"(h6), "+r"(h5a8), "+r"(w08)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        s1 = D_01B00988;
        __asm__ volatile("" : "+r"(s1), "+r"(h6)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        s6 = (Sub0F10 *)(h6 + 0x0F10);
        h2 = 0x01B00000;
        h5 = 0x01B00000;
        __asm__ volatile("" : "+r"(h2), "+r"(h5)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        h4 = 0x01B00000;
        h3 = 0x01B00000;
        __asm__ volatile("" : "+r"(h4), "+r"(h3)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        h0 = 0x01B00000;
        __asm__ volatile("" : "+r"(h0)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        s2 = (Sub1080 *)(h2 + 0x1080);
        s0 = (Sub1310 *)(h0 + 0x1310);
        __asm__ volatile("" : "+r"(s0)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        s4 = (Sub0FB0 *)(h4 + 0x0FB0);
        s5 = (Sub1040_09306 *)(h5 + 0x1040);
        s3 = (u8 *)(h3 + 0x1270);
        __asm__ volatile("" : "+r"(s3)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */

        msg0.m48a8.w08 = w08;
        msg0.m48a8.p00 = s6;
        msg0.m48a8.p04 = s1;
        msg0.m48a8.b0C = 0;
        func_01B048A8(&msg0);

        {
            void *v0 = D_01B006D0;
            void *v1 = D_01B00730;
            void *a1 = D_01B00700;
            s7 = msg1.w;
            s7[1] = s1;
            __asm__ volatile("" : : : "memory"); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            s7[2] = v0;
            s7[3] = v1;
            s7[4] = a1;
            msg1.w[0] = s2;
            func_01B0C330(s7);
        }

        {
            s32 v0 = s6->w58;
            s32 v1 = 0xC;
            void **a0m;
            s2->w154 = v1;
            a0m = msg0.w;
            s2->w150 = v0;
            msg0.w[0] = s0;
            msg0.w[1] = s1;
            func_01B07648(a0m);
        }

        {
            float f1 = 15.0f;
            void **a0m;
            float f0;
            a0m = msg0.w;
            f0 = 1.0f;
            s0->f28 = f1;
            s0->f2C = f0;
            msg0.w[0] = s3;
            msg0.w[2] = s0;
            __asm__ volatile("" : "+f"(f0), "+r"(a0m) :  : "memory"); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            msg0.w[3] = s2;
            s0->w20 = 0;
            __asm__ volatile("" : "+r"(a0m) : : "memory"); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            s0->w24 = 0;
            msg0.w[1] = s1;
            func_01B08658(a0m);
        }

        {
            u32 hv0 = 0x01B00000;
            s32 r;
            s32 c12;
            void *d11e0;
            void **a0m;
            __asm__ volatile("" : "+r"(hv0)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            r = (int)MsGetChrHandle(*(s32 *)(hv0 + 0x05A8));
            msg0.w[2] = (void *)r;
            d11e0 = D_01B011E0;
            c12 = 0xC;
            msg0.w[0] = d11e0;
            a0m = msg0.w;
            msg0.w[3] = (void *)c12;
            msg0.w[1] = s1;
            func_01B07B18(a0m);
        }

        msg0.w[0] = s5;
        msg0.w[1] = s1;
        func_01B092D8(&msg0);

        {
            register u32 hv1 __asm__("$3") = 0x01B00000; /* DEBT(REG): pin to match ee-gcc register allocation */
            void **a0m;
            u8 b;
            a0m = msg0.w;
            __asm__ volatile("" : "+r"(hv1), "+r"(a0m)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            b = *(u8 *)(hv1 + 0x05A8);
            msg0.w[1] = s1;
            s5->b34 = b;
            msg0.w[2] = s5;
            msg0.w[0] = s4;
            func_01B09B40(a0m);
        }

        {
            s32 c5461 = 0x1555;
            void *d17b0;
            __asm__ volatile("" : "+r"(c5461)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            d17b0 = D_01B017B0;
            s4->w30 = c5461;
            s4->w38 = 0;
            __asm__ volatile("" : "+r"(d17b0) : : "memory"); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            s4->w34 = 0;
            func_01B02470(d17b0);
        }

        {
            register s32 c10 __asm__("$4") = 10; /* DEBT(REG): pin to match ee-gcc register allocation */
            fp->state = c10;
        }
    }
    /* fallthrough */

case_10:
    {
        {
            u32 hv0 = 0x01B00000;
            s32 a1v;
            a1v = 0xB2;
            __asm__ volatile("" : "+r"(hv0), "+r"(a1v)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            func_001CE050(*(s32 *)(hv0 + 0x05A8), a1v);
        }

        {
            u32 hv1 = 0x01B00000;
            register u32 hf10 __asm__("$4"); /* DEBT(REG): pin to match ee-gcc register allocation */
            register void *a44 __asm__("$5"); /* DEBT(REG): pin to match ee-gcc register allocation */
            register void *f10 __asm__("$2"); /* DEBT(REG): pin to match ee-gcc register allocation */
            register s32 cneg __asm__("$6"); /* DEBT(REG): pin to match ee-gcc register allocation */
            void **a0m;
            hf10 = 0x01B00000;
            __asm__ volatile("" : "+r"(hv1), "+r"(hf10)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            a44 = *(void **)(hv1 + 0x0A44);
            f10 = (void *)(hf10 + 0x0F10);
            cneg = -0x71C;
            __asm__ volatile("" : "+r"(a44), "+r"(f10), "+r"(cneg)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            msg0.m42c0.p00 = f10;
            a0m = msg0.w;
            msg0.m42c0.p08 = a44;
            msg0.m42c0.w0C = cneg;
            func_01B042C0(a0m);
        }

        {
            float z = 0.0f;
            register Msg4250 *v0 __asm__("$2"); /* DEBT(REG): pin to match ee-gcc register allocation */
            register float f04 __asm__("$f1"); /* DEBT(REG): pin to match ee-gcc register allocation */
            Msg4250 *a0m;
            void *p00;
            float f02;
            register float *s7 __asm__("$23") = msg1.f; /* DEBT(REG): pin to match ee-gcc register allocation */
            v0 = &msg2.m4250;
            __asm__ volatile("" : "+r"(v0)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            f04 = msg0.m42c0.f04;
            a0m = v0;
            p00 = msg0.m42c0.p00;
            f02 = 0.02f;
            __asm__ volatile("" : "+f"(z), "+f"(f02), "+r"(p00)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            msg1.f[0] = z;
            msg1.f[1] = f04;
            __asm__ volatile("" : "+f"(z) : : "memory"); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            msg1.f[3] = z;
            __asm__ volatile("" : "+f"(z), "+r"(p00), "+r"(v0), "+r"(a0m) :  : "memory"); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            msg1.f[2] = z;
            msg2.m4250.p00 = p00;
            v0->p04 = s7;
            __asm__ volatile("" : "+f"(f02), "+r"(v0), "+r"(a0m) : : "memory"); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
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
        u32 h4;
        register u32 h5 __asm__("$21"); /* DEBT(REG): pin to match ee-gcc register allocation */
        u32 h2;
        register u32 h3 __asm__("$19"); /* DEBT(REG): pin to match ee-gcc register allocation */
        Sub13A0 *s4;
        u8 *s2;
        Sub0FB0 *s3;
        u8 *s5;
        void **s1;
        u32 hv0;
        void *v0;

        hv0 = 0x01B00000;
        s1 = msg2.w;
        msg2.w[0] = s0;
        __asm__ volatile("" : "+r"(s1), "+r"(hv0) : : "memory"); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        v0 = (void *)(hv0 + 0x0988);
        h4 = 0x01B00000;
        h5 = 0x01B00000;
        __asm__ volatile("" : "+r"(h4), "+r"(h5)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        h2 = 0x01B00000;
        h3 = 0x01B00000;
        __asm__ volatile("" : "+r"(h2), "+r"(h3)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        s4 = (Sub13A0 *)(h4 + 0x13A0);
        s2 = (u8 *)(h2 + 0x11E0);
        s3 = (Sub0FB0 *)(h3 + 0x0FB0);
        s5 = (u8 *)(h5 + 0x1640);
        __asm__ volatile("" : "+r"(s5)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        s1[1] = v0;
        func_01B07648(s1);

        {
            u32 hd760;
            void *d760;
            register float f0 __asm__("$f0"); /* DEBT(REG): pin to match ee-gcc register allocation */
            void **q;
            float f1;
            void **a0m;
            hd760 = 0x01B00000;
            msg3[0] = s4;
            f0 = 1.0f;
            q = msg3;
            __asm__ volatile("" : "+r"(q), "+r"(hd760)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            d760 = (void *)(hd760 + 0x0760);
            f1 = 0.15f;
            q[2] = d760;
            a0m = q;
            __asm__ volatile("" : "+r"(a0m), "+f"(f0), "+f"(f1) : : "memory"); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            s0->f28 = f0;
            __asm__ volatile("" : "+f"(f1) : : "memory"); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            {
                void *d988 = D_01B00988_c;
                s0->f2C = f1;
                __asm__ volatile("" : "+r"(d988) : : "memory"); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                msg3[3] = s2;
                msg3[4] = s3;
                msg3[5] = s0;
                s0->f20 = f0;
                __asm__ volatile("" : "+f"(f0) : : "memory"); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                s0->f24 = f0;
                q[1] = d988;
                func_01B0AA78(a0m);
            }
        }

        {
            register void *fe1c __asm__("$6"); /* DEBT(REG): pin to match ee-gcc register allocation */
            void *d9a8;
            register u8 one __asm__("$2"); /* DEBT(REG): pin to match ee-gcc register allocation */
            register void *fdf0 __asm__("$5"); /* DEBT(REG): pin to match ee-gcc register allocation */
            msg2.w[0] = s5;
            fe1c = D_01B0FE1C;
            d9a8 = D_01B009A8;
            one = 1;
            s4->b14C = one;
            fdf0 = D_01B0FDF0;
            s1[1] = d9a8;
            msg2.w[3] = fe1c;
            s1[4] = fdf0;
            msg2.w[2] = s4;
            msg2.w[5] = 0;
            func_01B0DA50(s1);
        }

        {
            void *a0p = D_01B005A0;
            Sub1740 *p0 = &D_01B01740[0];
            Sub1740 *p1;
            u8 *d6d0;
            void *d988;
            void **a0m;

            __asm__("" : "+r"(p0) : "r"(a0p)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            msg2.w[0] = p0;
            __asm__ volatile("" : "+r"(a0p) : : "memory"); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            d6d0 = D_01B006D0;
            msg2.w[4] = a0p;
            __asm__ volatile("" : "+r"(d6d0) : : "memory"); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            d988 = D_01B00988_d;
            a0m = s1;
            p1 = p0 + 1;
            s1[1] = d988;
            msg2.w[2] = s4;
            s1[3] = d6d0;
            msg2.w[5] = 0;
            func_01B0D1E0(a0m);

            msg2.w[0] = p0;
            msg2.w[1] = 0;
            func_01B0D1A8(s1);

            {
                void *a0p2 = D_01B005A0_b;
                register void *d988_2 __asm__("$4") = D_01B00988_e; /* DEBT(REG): pin to match ee-gcc register allocation */
                register void *one __asm__("$3"); /* DEBT(REG): pin to match ee-gcc register allocation */
                s1[1] = d988_2;
                one = (void *)1;
                __asm__ volatile("" : "+r"(one), "+r"(a0p2) : : "memory"); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                msg2.w[2] = s4;
                a0m = s1;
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
    goto done; /* DEBT(GOTO): preserve ee-gcc CFG */

case_12:
    if (fp->timer >= 5) {
        fp->timer = 0;
        fp->state = 60;
    }
    goto done; /* DEBT(GOTO): preserve ee-gcc CFG */

case_60:
    if (fp->timer >= 0x87) {
        Msg41E0 *v1;
        msg2.m41e0.p00 = &D_01B00F10;
        v1 = &msg2.m41e0;
        v1->f04 = 0.01f;
        func_01B041E0(v1);
        fp->state++;
    }
    goto done; /* DEBT(GOTO): preserve ee-gcc CFG */

case_61:
    if (MsEffectCheckMotion(D_01B005A8) != 0) {
        MsEffectEndMotion(D_01B005A8, 0);
        fp->state = 10000;
    }
    goto done; /* DEBT(GOTO): preserve ee-gcc CFG */

case_10000:
    msg50 = a0->p00;
    func_01B0EAA8(&msg50);

done:
    fp->timer++;
}
