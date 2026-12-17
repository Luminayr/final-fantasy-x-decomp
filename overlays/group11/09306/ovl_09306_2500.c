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

struct Chr;
extern struct Chr *MsGetChrHandle(int arg);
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

typedef struct { void *a; void *b; s32 c; u8 d; } Msg48A8;
typedef struct { void *a; u8 *b; u8 *c; u8 *d; u8 *e; } MsgC330;
typedef struct { u8 *a; u8 *b; void *c; s32 d; } Msg7B18;
typedef struct { void *a; u8 *b; void *c; } Msg9B40;
typedef struct { void *p00; float f04; void *p08; s32 w0C; } Msg42C0;
typedef struct { void *a; u8 *b; float c; } Msg4250;
typedef struct { void *a; float b; } Msg41E0;
typedef struct { void *a; u8 *b; void *c; void *d; u8 *e; s32 f; } MsgDA50;

typedef union {
    struct {
        union {
            void *w[4];
            Msg48A8 m48a8;
            Msg7B18 m7b18;
            Msg9B40 m9b40;
            Msg42C0 m42c0;
        } m0; /* sp+0x00 */
        union {
            void *w[6];
            MsgC330 mc330;
            float f[4];
        } m1; /* sp+0x10 */
    } a;
    struct {
        u8 pad00[0x20];
        union {
            void *w[6];
            Msg4250 m4250;
            Msg41E0 m41e0;
            MsgDA50 mda50;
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
} StackBuf;

void func_01B02500(Arg2500 *a0)
{
    register s32 r6 __asm__("$6"); /* DEBT(REG): pin to match ee-gcc allocation */
    register void *r5 __asm__("$5"); /* DEBT(REG): pin to match ee-gcc allocation */
    register void *r2 __asm__("$2"); /* DEBT(REG): pin to match ee-gcc allocation */
    StackBuf st;
    Obj2500 *fp = a0->p04;

    switch (fp->state) {
    case 0:
    {
        Sub0F10 *f10 = &D_01B00F10;
        Sub1080 *s1080 = &D_01B01080;
        Sub1040 *s1040 = &D_01B01040;
        Sub0FB0 *s0fb0 = &D_01B00FB0;
        u8 *s1270 = D_01B01270;
        Sub1310 *s1310 = &D_01B01310;

        {
            s32 w08 = D_01B005A8;
            st.a.m0.m48a8.c = w08;
            st.a.m0.m48a8.a = f10;
            st.a.m0.m48a8.b = D_01B00988;
            st.a.m0.m48a8.d = 0;
            func_01B048A8(&st.a.m0.m48a8);
        }
        {
            MsgC330 *s7 = &st.a.m1.mc330;
            s7->b = D_01B00988;
            s7->c = D_01B006D0;
            s7->d = D_01B00730;
            s7->e = D_01B00700;
            s7->a = s1080;
            func_01B0C330(s7);
        }

        s1080->w154 = 0xC;
        s1080->w150 = f10->w58;
        st.a.m0.w[0] = s1310;
        st.a.m0.w[1] = D_01B00988;
        func_01B07648(st.a.m0.w);

        s1310->f28 = 15.0f;
        s1310->f2C = 1.0f;
        s1310->w20 = 0;
        s1310->w24 = 0;
        st.a.m0.w[0] = s1270;
        st.a.m0.w[1] = D_01B00988;
        st.a.m0.w[2] = s1310;
        st.a.m0.w[3] = s1080;
        func_01B08658(st.a.m0.w);

        {
            r2 = MsGetChrHandle(D_01B005A8);
            st.a.m0.m7b18.c = r2;
            st.a.m0.m7b18.a = D_01B011E0;
            r2 = (void *)0xC;
            st.a.m0.m7b18.d = (s32)r2;
            st.a.m0.m7b18.b = D_01B00988;
            func_01B07B18(&st.a.m0.m7b18);
        }

        st.a.m0.w[0] = s1040;
        st.a.m0.w[1] = D_01B00988;
        func_01B092D8(st.a.m0.w);

        s1040->b34 = (u8)D_01B005A8;
        st.a.m0.m9b40.b = D_01B00988;
        st.a.m0.m9b40.c = s1040;
        st.a.m0.m9b40.a = s0fb0;
        func_01B09B40(&st.a.m0.m9b40);

        s0fb0->w30 = 0x1555;
        s0fb0->w34 = 0;
        s0fb0->w38 = 0;
        func_01B02470(D_01B017B0);
        fp->state = 10;
    }
    /* fallthrough */

    case 10:
    {
        register float *vp __asm__("$23") = st.a.m1.f; /* DEBT(REG): pin to match ee-gcc allocation */
        float z;
        func_001CE050(D_01B005A8, 0xB2);
        {
            void *f10;
            void *a0m;
            r5 = D_01B00A44;
            f10 = &D_01B00F10;
            r6 = -0x71C;

            st.a.m0.m42c0.p00 = f10;
            a0m = st.a.m0.w;
            st.a.m0.m42c0.p08 = r5;
            st.a.m0.m42c0.w0C = r6;
            func_01B042C0(a0m);
        }
        {
            float f04;
            void *p00;
            register float f02 __asm__("$f2"); /* DEBT(REG): pin to match ee-gcc allocation */
            Msg4250 *mp;
            void *a0m;
            z = 0.0f;
            mp = &st.b.m2.m4250;
            __asm__("" :  : "r"(mp)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            f04 = st.a.m0.m42c0.f04;
            a0m = mp;
            p00 = st.a.m0.m42c0.p00;
            f02 = 0.02f;
            __asm__ volatile("" : "+f"(f02), "+r"(a0m)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            st.a.m1.f[0] = z;
            __asm__(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            st.a.m1.f[1] = f04;

            st.a.m1.f[3] = z;
            st.a.m1.f[2] = z;
            st.b.m2.m4250.a = p00;
            mp->b = (u8 *)vp;
            __asm__("" :  : "f"(z), "r"(p00)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            mp->c = f02;
            func_01B04250(a0m);
        }
        fp->timer = 0;
        fp->state++;
    }
    /* fallthrough */

    case 11:
        if (fp->timer >= 0x19) {
            Sub12B0 *s12b0 = &D_01B012B0;
            u32 h4;
            register u32 h5 __asm__("$21"); /* DEBT(REG): pin to match ee-gcc allocation */
            u32 h2;
            register u32 h3 __asm__("$19"); /* DEBT(REG): pin to match ee-gcc allocation */
            Sub13A0 *s13a0;
            u8 *s11e0;
            Sub0FB0 *s0fb0;
            u8 *s1640;
            void **s1;
            u32 hv0;
            void *v0;

            hv0 = 0x01B00000;
            s1 = st.b.m2.w;
            st.b.m2.w[0] = s12b0;
            __asm__ volatile("" : "+r"(hv0) : "r"(s1)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            v0 = (void *)(hv0 + 0x0988);
            h4 = 0x01B00000;
            h5 = 0x01B00000;
            __asm__ volatile("" : "+r"(h4), "+r"(h5)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            h2 = 0x01B00000;
            h3 = 0x01B00000;
            __asm__("" : "+r"(h2), "+r"(h3)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            s13a0 = (Sub13A0 *)(h4 + 0x13A0);
            s11e0 = (u8 *)(h2 + 0x11E0);
            s0fb0 = (Sub0FB0 *)(h3 + 0x0FB0);
            s1640 = (u8 *)(h5 + 0x1640);
            __asm__(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            s1[1] = v0;
            func_01B07648(s1);

            {
                u32 hd760;
                void *d760;
                register float f0 __asm__("$f0"); /* DEBT(REG): pin to match ee-gcc allocation */
                void **q;
                float f1;
                void **a0m;
                hd760 = 0x01B00000;
                st.c.m3[0] = s13a0;
                f0 = 1.0f;
                q = st.c.m3;
                __asm__ volatile("" : "+r"(hd760) : "r"(s12b0), "r"(q)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                d760 = (void *)(hd760 + 0x0760);
                f1 = 0.15f;
                q[2] = d760;
                a0m = q;
                __asm__ volatile("" : "+r"(a0m), "+f"(f0)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                s12b0->f28 = f0;
                __asm__(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                {
                    u8 *d988 = D_01B00988_c;
                    s12b0->f2C = f1;
                    __asm__(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                    st.c.m3[3] = s11e0;
                    st.c.m3[4] = s0fb0;
                    st.c.m3[5] = s12b0;
                    s12b0->f20 = f0;
                    __asm__(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                    s12b0->f24 = f0;
                    q[1] = d988;
                    func_01B0AA78(a0m);
                }
            }

            {
                void *d9a8;
                st.b.m2.w[0] = s1640;
                r6 = (s32)D_01B0FE1C;
                d9a8 = D_01B009A8;
                r2 = (void *)1;
                s13a0->b14C = (u8)(u32)r2;
                r5 = D_01B0FDF0;
                s1[1] = d9a8;
                st.b.m2.w[3] = (void *)r6;
                s1[4] = r5;
                st.b.m2.w[2] = s13a0;
                st.b.m2.w[5] = 0;
                func_01B0DA50(s1);
            }

            {
                Sub1740 *p0;
                u8 *d6d0;
                r2 = D_01B005A0;
                p0 = &D_01B01740[0];
                __asm__(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                st.b.m2.w[0] = &p0[0];
                __asm__(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                d6d0 = D_01B006D0;
                st.b.m2.w[4] = r2;
                __asm__(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                s1[1] = D_01B00988_d;
                st.b.m2.w[2] = s13a0;
                s1[3] = d6d0;
                st.b.m2.w[5] = 0;
                func_01B0D1E0(s1);

                st.b.m2.w[0] = &p0[0];
                st.b.m2.w[1] = 0;
                func_01B0D1A8(s1);

                {
                    register void *rb2 __asm__("$4"); /* DEBT(REG): pin to match ee-gcc allocation */
                    r2 = D_01B005A0_b;
                    rb2 = D_01B00988_e;
                    s1[1] = rb2;
                    st.b.m2.w[2] = s13a0;
                    s1[3] = d6d0;
                    st.b.m2.w[4] = r2;
                    s1[5] = (void *)1;
                    st.b.m2.w[0] = &p0[1];
                    func_01B0D1E0(s1);
                }

                st.b.m2.w[0] = &p0[1];
                st.b.m2.w[1] = 0;
                func_01B0D1A8(s1);
            }

            fp->timer = 0;
            fp->state++;
        }
        break;

    case 12:
        if (fp->timer >= 5) {
            fp->timer = 0;
            fp->state = 60;
        }
        break;

    case 60:
        if (fp->timer >= 0x87) {
            Msg41E0 *m = &st.b.m2.m41e0;
            st.b.m2.m41e0.a = &D_01B00F10;
            m->b = 0.01f;
            func_01B041E0(m);
            fp->state++;
        }
        break;

    case 61:
        if (MsEffectCheckMotion(D_01B005A8) != 0) {
            MsEffectEndMotion(D_01B005A8, 0);
            fp->state = 10000;
        }
        break;

    case 10000:
        st.d.m50 = a0->p00;
        func_01B0EAA8(&st.d.m50);
        break;
    }

    fp->timer++;
}
