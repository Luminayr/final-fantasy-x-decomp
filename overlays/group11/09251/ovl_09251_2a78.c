/* PAL 0x01B02A78, matched. Recovered Antigravity effect dispatcher. */
#include "common.h"

typedef struct Obj2A78 {
    u8 pad00[0x18];
    u32 state; /* 0x18 */
    u8 pad1C[0x10];
    s32 timer; /* 0x2C */
} Obj2A78;

typedef struct Arg2A78 {
    void *p00;    /* 0x00 */
    Obj2A78 *p04; /* 0x04 */
} Arg2A78;

typedef struct Msg3E58 {
    void *p00;
    void *p04;
    void *p08;
    s32 w0C;
    u8 b10;
    u8 pad11[3];
} Msg3E58;

typedef struct Msg5408 {
    void *p00;
    void *p04;
    void *p08;
    u8 b0C;
    u8 pad0D[3];
} Msg5408;

typedef struct Sub0AD0 {
    u8 pad00[0x20];
    u8 sub20[0x54]; /* 0x20 */
    s32 w74;        /* 0x74 */
} Sub0AD0;

typedef struct Sub10E0 {
    u8 pad00[0x34];
    s32 w34; /* 0x34 */
    u8 pad38[0xC];
    u8 b44; /* 0x44 */
} Sub10E0;

typedef struct Sub09A0 {
    u8 pad00[0x30];
    float f30; /* 0x30 */
    float f34; /* 0x34 */
    float f38; /* 0x38 */
    u8 pad3C[0x24];
    float f60; /* 0x60 */
    float f64; /* 0x64 */
    float f68; /* 0x68 */
    float f6C; /* 0x6C */
} Sub09A0;

typedef struct Sub0A60 {
    u8 data[0x38];
} Sub0A60;

typedef struct Sub1010 {
    u8 pad00[0x20];
    s32 w20; /* 0x20 */
    s32 w24; /* 0x24 */
    s32 w28; /* 0x28 */
} Sub1010;

typedef struct Sub10A0 {
    u8 pad00[0x34];
    u8 b34; /* 0x34 */
} Sub10A0;

typedef struct Sub1200 {
    u8 pad00[0x20];
    float f20; /* 0x20 */
    float f24; /* 0x24 */
    float f28; /* 0x28 */
    float f2C; /* 0x2C */
} Sub1200;     /* size 0x30 */

typedef struct Sub19B0 {
    u8 pad00[0x14C];
    u8 b14C; /* 0x14C */
    u8 pad14D[3];
    s32 w150; /* 0x150 */
    s32 w154; /* 0x154 */
    u8 pad158[0x8];
} Sub19B0; /* size 0x160 */

typedef struct Sub1D70 {
    u8 data[0x100];
} Sub1D70;

extern u8 D_01B00000[];
extern void *D_01B00578;
extern void *D_01B0057C;
extern s32 D_01B00580;
extern s32 D_01B00580_b;
extern s32 D_01B00580_c;
extern s32 D_01B00580_d;
extern u8 D_01B00730[];
extern u8 D_01B00958[];
extern u8 D_01B00978[];
extern Sub09A0 D_01B009A0;
extern Sub0A60 D_01B00A60[2];
extern Sub0AD0 D_01B00AD0;
extern Sub1010 D_01B01010;
extern Sub1010 D_01B01040;
extern Sub1010 D_01B01070;
extern Sub1010 D_01B01070_b;
extern Sub1010 D_01B01070_c;
extern Sub10A0 D_01B010A0;
extern Sub10E0 D_01B010E0;
extern u8 D_01B01130[];
extern Sub1200 D_01B011D0;
extern Sub1200 D_01B01200[3];
extern Sub1200 D_01B01290[3];
extern Sub1200 D_01B012C0;
extern Sub1200 D_01B012C0_b;
extern Sub19B0 D_01B01320;
extern u8 D_01B01470[];
extern u8 D_01B015C0[];
extern u8 D_01B015C0_b[];
extern u8 D_01B01710[];
extern u8 D_01B01860[];
extern Sub19B0 D_01B019B0[2];
extern Sub19B0 D_01B01B10;
extern Sub19B0 D_01B01B10_b;
extern Sub19B0 D_01B01B10_c;
extern Sub19B0 D_01B01B10_d;
extern u8 D_01B01C70[];
extern Sub1D70 D_01B01D70[4];
extern u8 D_01B01E70[];
extern u8 D_01B02170[];
extern u8 D_01B02270[];
extern u8 D_01B10630[];
extern void *volatile D_01B1065C;
extern void *volatile D_01B1065C_b;
extern void *volatile D_01B1065C_c;
extern void *volatile D_01B1065C_d;

extern s32 MsGetChrHandle(s32 a0);
extern void func_001C5E90(s32 a0, s32 a1, s32 a2);
extern s32 func_001CE050(s32 a0, s32 a1);
extern s32 MsEffectCheckMotion(s32 a0);
extern void MsEffectEndMotion(s32 a0, s32 a1);
extern void MsSetMove(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, float f0, float f1, float f2,
                      float f3, float f4);

extern void func_01B03BA8(void *msg);
extern void func_01B03E58(void *msg);
extern void func_01B05408(void *msg);
extern void func_01B081A8(void *msg);
extern void func_01B082D8(void *msg);
extern void func_01B083B8(void *msg);
extern void func_01B08E60(void *msg);
extern void func_01B09330(void *msg);
extern void func_01B09DA0(void *msg);
extern void func_01B0A358(void *msg);
extern void func_01B0B2C0(void *msg);
extern void func_01B0CB78(void *msg);
extern void func_01B0D9F0(void *msg);
extern void func_01B0DA28(void *msg);
extern void func_01B0E298(void *msg);
extern void func_01B0F2F0(void *msg);

void func_01B02A78(Arg2A78 *a0)
{
    union {
        void *w[6];
        float f[6];
        Msg3E58 m3e58;
        Msg5408 m5408;
    } msg;       /* sp+0x00 */
    void *msg20; /* sp+0x20 */
    Obj2A78 *fp = a0->p04;

retry:
    switch (fp->state) {
    case 0: {
        Sub0AD0 *s0 = &D_01B00AD0;
        register u8 *s3 __asm__("$19") = D_01B00958;
        register Sub10E0 *s2 __asm__("$18") = &D_01B010E0;
        register s32 s5 __asm__("$21") = 1;

        msg.m3e58.p00 = s0;
        msg.m3e58.p04 = s3;
        msg.m3e58.p08 = D_01B0057C;
        msg.m3e58.w0C = 0;
        msg.m3e58.b10 = s5;
        func_01B03E58(&msg);

        msg.m5408.p00 = D_01B01130;
        msg.m5408.p04 = s3;
        msg.m5408.p08 = (void *)D_01B00580;
        msg.m5408.b0C = 0;
        func_01B05408(&msg);

        msg.w[0] = s2;
        msg.w[1] = s3;
        msg.w[2] = s0->sub20;
        func_01B09330(&msg);

        msg.w[0] = &D_01B009A0;
        s2->b44 = 3;
        msg.w[1] = D_01B00978;
        s2->w34 = 0;
        func_01B081A8(&msg);

        {
            Sub0A60 *a = D_01B00A60;
            u8 *s1 = D_01B00730;

            msg.w[0] = &a[0];
            msg.w[1] = s3;
            msg.w[2] = s1;
            msg.w[3] = s2;
            msg.w[4] = D_01B00578;
            msg.w[5] = 0;
            func_01B0DA28(&msg);

            msg.w[0] = &a[1];
            msg.w[1] = s3;
            msg.w[2] = s1;
            msg.w[3] = s2;
            msg.w[4] = D_01B00578;
            msg.w[5] = (void *)s5;
            func_01B0DA28(&msg);

            msg.w[0] = &a[1];
            msg.w[1] = 0;
            func_01B0D9F0(&msg);
        }

        fp->state = 10;
    } break;

    case 10: {
        Sub0AD0 *s0 = &D_01B00AD0;
        s32 r = func_001CE050(D_01B00580, 0xB2);
        MsSetMove(D_01B00580, 2, s0->w74, r, 0, 0, 0.0f, 10.0f, 1.0f, 0.0f, 0.0f);
        fp->state++;
    } break;

    case 11:
        if (MsEffectCheckMotion(D_01B00580) != 0) {
            fp->state = 20;
            goto retry;
        }
        break;

    case 20: {
        register u32 hs2 __asm__("$18") = 0x01B00000;
        register Sub0A60 *pv0 __asm__("$2") = &D_01B00A60[0];
        register u32 hs0 __asm__("$16");
        register u32 hs3 __asm__("$19");
        register Sub1200 *s0 __asm__("$16");
        register Sub1010 *s3 __asm__("$19");
        register Sub19B0 *s2 __asm__("$18");
        Sub1200 *s4;
        Sub1200 *s5;
        register u8 *s1 __asm__("$17");
        register float f1_20 __asm__("$f20");
        register float fm2000 __asm__("$f21");
        __asm__ volatile("" : "+r"(hs2), "+r"(pv0));
        hs0 = 0x01B00000;
        hs3 = 0x01B00000;
        __asm__ volatile("" : "+r"(hs0), "+r"(hs3));
        s0 = (Sub1200 *)(hs0 + 0x1200);
        __asm__ volatile("" : "+r"(s0));
        s3 = (Sub1010 *)(hs3 + 0x1010);
        __asm__ volatile("" : "+r"(s3));
        s2 = (Sub19B0 *)(hs2 + 0x19B0);
        __asm__ volatile("" : "+r"(s2));
        s4 = &s0[1];

        msg.w[0] = pv0;
        msg.w[1] = 0;
        func_01B0D9F0(&msg);

        f1_20 = 1.0f;
        __asm__ volatile("" : "+f"(f1_20));
        s1 = D_01B00958;
        msg.w[0] = s3;
        msg.w[1] = s1;
        s5 = &s0[2];
        func_01B09DA0(&msg);

        fm2000 = -2000.0f;
        __asm__ volatile("" : "+f"(fm2000));
        s3->w20 = 0;
        s3->w24 = -0x4000;
        s3->w28 = 0;

        msg.w[0] = s0;
        msg.w[1] = s1;
        func_01B08E60(&msg);

        s0->f20 = f1_20;
        s0->f24 = 0.6f;
        s0->f28 = f1_20;
        s0->f2C = 0.1f;

        msg.w[0] = s4;
        msg.w[1] = s1;
        func_01B08E60(&msg);

        {
            register float f1200 __asm__("$f0") = 1200.0f;
            register void *a0p __asm__("$4");
            __asm__ volatile("" : "+f"(f1200));
            a0p = &msg;
            __asm__ volatile("" : "+r"(a0p));
            msg.w[2] = s4;
            __asm__ volatile("" : : "m"(msg.w[2]));
            s4->f28 = f1200;
            __asm__ volatile("" : : "m"(s4->f28));
            s4->f20 = fm2000;
            __asm__ volatile("" : : "m"(s4->f20));
            s4->f24 = 0.0f;
            __asm__ volatile("" : : "m"(s4->f24));
            s4->f2C = f1_20;
            __asm__ volatile("" : : "m"(s4->f2C));
            msg.w[0] = s2;
            msg.w[1] = s1;
            msg.w[3] = s3;
            msg.w[4] = s0;
            func_01B0CB78(a0p);
        }
        __asm__ volatile("" : "+r"(s4));
        __asm__ volatile("" : "+r"(s4));
        __asm__ volatile("" : "+r"(s4));

        {
            s32 arg = D_01B00580_b;
            register s32 one __asm__("$3") = 1;
            __asm__("" : "+r"(one));
            s2->b14C = one;
            s2->w150 = MsGetChrHandle(arg);
        }
        s2->w154 = 0x16;

        msg.w[0] = s5;
        msg.w[1] = s1;
        func_01B08E60(&msg);

        {
            register float fm1200 __asm__("$f0") = -1200.0f;
            register u32 ha1 __asm__("$5") = 0x01B00000;
            register Sub19B0 *p0 __asm__("$5");
            register void *a0p __asm__("$4");
            __asm__ volatile("" : "+f"(fm1200), "+r"(ha1));
            s5->f20 = fm2000;
            __asm__ volatile("" : : "m"(s5->f20));
            p0 = (Sub19B0 *)(ha1 + 0x1B10);
            __asm__ volatile("" : "+r"(p0));
            s5->f28 = fm1200;
            __asm__ volatile("" : : "m"(s5->f28));
            a0p = &msg;
            __asm__ volatile("" : "+r"(a0p));
            s5->f2C = f1_20;
            __asm__ volatile("" : : "m"(s5->f2C));
            msg.w[1] = s1;
            __asm__ volatile("" : : "m"(msg.w[1]));
            msg.w[2] = s5;
            __asm__ volatile("" : : "m"(msg.w[2]));
            msg.w[3] = s3;
            __asm__ volatile("" : : "m"(msg.w[3]));
            msg.w[4] = s0;
            __asm__ volatile("" : : "m"(msg.w[4]));
            s5->f24 = 0.0f;
            __asm__ volatile("" : "+r"(p0) : "m"(s5->f24));
            msg.w[0] = p0;
            func_01B0CB78(a0p);
        }

        {
            register u32 hv0 __asm__("$2") = 0x01B00000;
            register u32 hv1_1 __asm__("$3") = 0x01B00000;
            register s32 arg1 __asm__("$4");
            register Sub19B0 *p1 __asm__("$3");
            register s32 one __asm__("$5");
            register s32 h __asm__("$2");
            register s32 arg2 __asm__("$4");
            register Sub19B0 *p2 __asm__("$5");
            register s32 c36 __asm__("$3");
            register Sub19B0 *p3 __asm__("$3");
            register s32 cb3 __asm__("$5");
            __asm__ volatile("" : "+r"(hv0), "+r"(hv1_1));
            arg1 = *(s32 *)(hv0 + 0x0580);
            one = 1;
            p1 = (Sub19B0 *)(hv1_1 + 0x1B10);
            __asm__ volatile("" : "+r"(arg1), "+r"(p1), "+r"(one));
            p1->b14C = one;
            h = MsGetChrHandle(arg1);
            {
                register u32 hv1 __asm__("$3") = 0x01B00000;
                register u32 ha1 __asm__("$5") = 0x01B00000;
                __asm__ volatile("" : "+r"(hv1), "+r"(ha1), "+r"(h));
                arg2 = *(s32 *)(hv1 + 0x0580);
                p2 = (Sub19B0 *)(ha1 + 0x1B10);
                __asm__ volatile("" : "+r"(arg2), "+r"(p2));
                c36 = 0x36;
                __asm__ volatile("" : "+r"(c36));
                p2->w154 = c36;
                __asm__ volatile("" : : "m"(p2->w154));
                p3 = &D_01B01B10_d;
                cb3 = 0xB3;
                __asm__ volatile("" : "+r"(p3), "+r"(cb3));
                p3->w150 = h;
                func_001CE050(arg2, cb3);
            }
        }
        fp->state++;
        fp->timer = 0;
    } break;

    case 21:
        if (fp->timer >= 3) {
            register u32 ha1_0 __asm__("$5") = 0x01B10000;
            register Sub1D70 *s0 __asm__("$16");
            register void *v0_0 __asm__("$2");
            register Sub19B0 *s1 __asm__("$17");
            register u8 *s4 __asm__("$20");
            register u8 *s5 __asm__("$21");
            register Sub1D70 *s6 __asm__("$22");
            register u8 *s2 __asm__("$18");
            register Sub19B0 *s7 __asm__("$23");
            register u8 *s3 __asm__("$19");

            {
                register u32 hs1 __asm__("$17");
                register void *a0p __asm__("$4");
                __asm__ volatile("" : "+r"(ha1_0));
                s0 = D_01B01D70;
                __asm__ volatile("" : "+r"(s0));
                v0_0 = *(void *volatile *)(ha1_0 + 0x065C);
                __asm__ volatile("" : "+r"(v0_0));
                hs1 = 0x01B00000;
                __asm__ volatile("" : "+r"(hs1));
                s4 = D_01B00978;
                s5 = D_01B10630;
                __asm__ volatile("" : "+r"(s4), "+r"(s5));
                s1 = (Sub19B0 *)(hs1 + 0x19B0);
                __asm__ volatile("" : "+r"(s1));
                s6 = &s0[2];
                __asm__ volatile("" : "+r"(s6));
                msg.w[0] = s0;
                __asm__ volatile("" : : "m"(msg.w[0]));
                s2 = D_01B01710;
                s0 = &s0[3];
                __asm__ volatile("" : "+r"(s2), "+r"(s0));
                msg.w[3] = v0_0;
                __asm__ volatile("" : : "m"(msg.w[3]));
                msg.w[1] = s4;
                __asm__ volatile("" : : "m"(msg.w[1]));
                a0p = &msg;
                __asm__ volatile("" : "+r"(a0p));
                msg.w[2] = s1;
                __asm__ volatile("" : : "m"(msg.w[2]));
                s7 = &s1[1];
                __asm__ volatile("" : "+r"(s7));
                msg.w[4] = s5;
                __asm__ volatile("" : : "m"(msg.w[4]));
                msg.w[5] = 0;
                func_01B0E298(a0p);
            }

            s3 = D_01B00958;

            msg.w[0] = s2;
            msg.w[1] = s3;
            msg.w[2] = s1;
            func_01B03BA8(&msg);

            {
                register u32 hv1 __asm__("$3") = 0x01B10000;
                register s32 a1 __asm__("$5") = 3;
                register void *v0 __asm__("$2");
                register void *a0p __asm__("$4");
                __asm__ volatile("" : "+r"(hv1), "+r"(a1));
                v0 = *(void *volatile *)(hv1 + 0x065C);
                a0p = &msg;
                __asm__ volatile("" : "+r"(v0), "+r"(a0p));
                msg.w[0] = s6;
                __asm__ volatile("" : : "m"(msg.w[0]));
                msg.w[2] = s2;
                __asm__ volatile("" : : "m"(msg.w[2]));
                msg.w[3] = v0;
                __asm__ volatile("" : : "m"(msg.w[3]));
                msg.w[1] = s4;
                __asm__ volatile("" : : "m"(msg.w[1]));
                msg.w[4] = s5;
                __asm__ volatile("" : "+r"(a1) : "m"(msg.w[4]));
                msg.w[5] = (void *)a1;
                func_01B0E298(a0p);
            }

            {
                register u32 hv1 __asm__("$3") = 0x01B10000;
                register u32 ha1 __asm__("$5") = 0x01B00000;
                register void *v0 __asm__("$2");
                register u8 *a1 __asm__("$5");
                register void *a0p __asm__("$4");
                __asm__ volatile("" : "+r"(hv1), "+r"(ha1));
                v0 = *(void *volatile *)(hv1 + 0x065C);
                a1 = (u8 *)(ha1 + 0x1E70);
                __asm__ volatile("" : "+r"(v0), "+r"(a1));
                a0p = &msg;
                __asm__ volatile("" : "+r"(a0p));
                msg.w[0] = a1;
                __asm__ volatile("" : : "m"(msg.w[0]));
                msg.w[3] = v0;
                __asm__ volatile("" : : "m"(msg.w[3]));
                msg.w[1] = s4;
                __asm__ volatile("" : : "m"(msg.w[1]));
                msg.w[2] = s7;
                __asm__ volatile("" : : "m"(msg.w[2]));
                msg.w[4] = s5;
                __asm__ volatile("" : : "m"(msg.w[4]));
                msg.w[5] = 0;
                func_01B0E298(a0p);
            }

            {
                register u32 hv0 __asm__("$2") = 0x01B00000;
                register u8 *p1860 __asm__("$2");
                register void *a0p __asm__("$4");
                __asm__ volatile("" : "+r"(hv0));
                msg.w[1] = s3;
                __asm__ volatile("" : : "m"(msg.w[1]));
                p1860 = (u8 *)(hv0 + 0x1860);
                a0p = &msg;
                __asm__ volatile("" : "+r"(p1860), "+r"(a0p));
                msg.w[2] = s7;
                __asm__ volatile("" : "+r"(p1860) : "m"(msg.w[2]));
                msg.w[0] = p1860;
                func_01B03BA8(a0p);
            }

            {
                register u32 hv1 __asm__("$3") = 0x01B10000;
                register u32 ha1 __asm__("$5") = 0x01B00000;
                register void *v0 __asm__("$2");
                register u8 *p1860 __asm__("$5");
                register void *a0p __asm__("$4");
                register s32 c3 __asm__("$2");
                __asm__ volatile("" : "+r"(hv1), "+r"(ha1));
                v0 = *(void *volatile *)(hv1 + 0x065C);
                p1860 = (u8 *)(ha1 + 0x1860);
                __asm__ volatile("" : "+r"(v0), "+r"(p1860));
                a0p = &msg;
                __asm__ volatile("" : "+r"(a0p));
                msg.w[0] = s0;
                __asm__ volatile("" : : "m"(msg.w[0]));
                msg.w[3] = v0;
                __asm__ volatile("" : : "m"(msg.w[3]));
                c3 = 3;
                __asm__ volatile("" : "+r"(c3));
                msg.w[1] = s4;
                __asm__ volatile("" : : "m"(msg.w[1]));
                msg.w[2] = p1860;
                __asm__ volatile("" : : "m"(msg.w[2]));
                msg.w[4] = s5;
                __asm__ volatile("" : "+r"(c3) : "m"(msg.w[4]));
                msg.w[5] = (void *)c3;
                func_01B0E298(a0p);
            }

            fp->state++;
        }
        break;

    case 22: {
        register u32 hv1_chk __asm__("$3") = 0x01B00000;
        __asm__ volatile("" : "+r"(hv1_chk));
        if (MsEffectCheckMotion(*(s32 *)(hv1_chk + 0x0580)) != 0) {
            register Sub19B0 *s4 __asm__("$20");
            register Sub1010 *s1 __asm__("$17");
            register Sub1200 *s0 __asm__("$16");
            register u8 *s5 __asm__("$21");
            Sub1200 *s3;
            register u8 *s2 __asm__("$18");
            register float f21 __asm__("$f21");
            register float f20 __asm__("$f20");

            {
                register Sub09A0 *p9a0 __asm__("$2") = &D_01B009A0;
                register float f0 __asm__("$f0") = 0.5f;
                register u32 hs4 __asm__("$20");
                register u32 hs1 __asm__("$17");
                register u32 hs0 __asm__("$16");
                register u32 hs5 __asm__("$21");
                register void *a0p __asm__("$4");
                f21 = 0.3f;
                __asm__ volatile("" : "+r"(p9a0), "+f"(f0), "+f"(f21));
                p9a0->f30 = f0;
                hs4 = 0x01B00000;
                __asm__ volatile("" : "+r"(hs4) : "m"(p9a0->f30));
                msg.w[0] = p9a0;
                hs1 = 0x01B00000;
                __asm__ volatile("" : "+r"(hs1) : "m"(msg.w[0]));
                p9a0->f6C = f0;
                hs0 = 0x01B00000;
                __asm__ volatile("" : "+r"(hs0) : "m"(p9a0->f6C));
                p9a0->f68 = f0;
                hs5 = 0x01B00000;
                __asm__ volatile("" : "+r"(hs5) : "m"(p9a0->f68));
                p9a0->f64 = f0;
                s0 = (Sub1200 *)(hs0 + 0x1290);
                __asm__ volatile("" : "+r"(s0) : "m"(p9a0->f64));
                p9a0->f60 = f0;
                s1 = (Sub1010 *)(hs1 + 0x1040);
                __asm__ volatile("" : "+r"(s1) : "m"(p9a0->f60));
                p9a0->f38 = f0;
                s5 = (u8 *)(hs5 + 0x1470);
                __asm__ volatile("" : "+r"(s5) : "m"(p9a0->f38));
                p9a0->f34 = f0;
                s4 = (Sub19B0 *)(hs4 + 0x19B0);
                __asm__ volatile("" : "+r"(s4) : "m"(p9a0->f34));

                a0p = &msg;
                __asm__ volatile("" : "+r"(a0p));
                msg.w[1] = 0;
                __asm__ volatile("" : : "m"(msg.w[1]));
                msg.f[2] = f21;
                __asm__ volatile("" : : "m"(msg.f[2]));
                func_01B082D8(a0p);
            }

            s3 = &s0[2];
            f20 = 1.0f;
            __asm__ volatile("" : "+f"(f20));
            s2 = D_01B00958;
            msg.w[0] = s3;
            msg.w[1] = s2;
            func_01B08E60(&msg);

            s3->f2C = f21;
            {
                register void *a0p __asm__("$4") = &msg;
                __asm__ volatile("" : "+r"(a0p) : "m"(s3->f2C));
                s3->f20 = f20;
                __asm__ volatile("" : : "m"(s3->f20));
                s3->f24 = f20;
                __asm__ volatile("" : : "m"(s3->f24));
                s3->f28 = f20;
                __asm__ volatile("" : : "m"(s3->f28));
                msg.w[0] = s1;
                __asm__ volatile("" : : "m"(msg.w[0]));
                msg.w[1] = s2;
                func_01B09DA0(a0p);
            }

            s1->w20 = 0;
            s1->w28 = 0x8BB8;
            s1->w24 = 0;

            msg.w[0] = s0;
            msg.w[1] = s2;
            func_01B08E60(&msg);

            {
                register float fm15 __asm__("$f0") = -1.5f;
                register void *a0p __asm__("$4");
                __asm__ volatile("" : "+f"(fm15));
                a0p = &msg;
                __asm__ volatile("" : "+r"(a0p));
                msg.w[2] = s4;
                __asm__ volatile("" : : "m"(msg.w[2]));
                s0->f20 = fm15;
                __asm__ volatile("" : : "m"(s0->f20));
                msg.w[3] = s0;
                __asm__ volatile("" : : "m"(msg.w[3]));
                msg.w[4] = s1;
                __asm__ volatile("" : : "m"(msg.w[4]));
                s0->f24 = f20;
                __asm__ volatile("" : : "m"(s0->f24));
                s0->f28 = 0.0f;
                __asm__ volatile("" : : "m"(s0->f28));
                s0->f2C = f20;
                __asm__ volatile("" : : "m"(s0->f2C));
                msg.w[0] = s5;
                msg.w[1] = s2;
                msg.w[5] = s3;
                func_01B0B2C0(a0p);
            }

            {
                register u8 *s0b __asm__("$16");
                register u8 *s1b __asm__("$17");
                {
                    register u32 ha1 __asm__("$5") = 0x01B10000;
                    register u32 hs0 __asm__("$16");
                    register void *v0 __asm__("$2");
                    register u32 hs1 __asm__("$17");
                    register u32 hv1 __asm__("$3");
                    register u8 *v1 __asm__("$3");
                    register s32 a1 __asm__("$5");
                    register void *a0p __asm__("$4");
                    __asm__ volatile("" : "+r"(ha1));
                    hs0 = 0x01B00000;
                    __asm__ volatile("" : "+r"(hs0));
                    v0 = *(void *volatile *)(ha1 + 0x065C);
                    __asm__ volatile("" : "+r"(v0));
                    hs1 = 0x01B10000;
                    hv1 = 0x01B00000;
                    __asm__ volatile("" : "+r"(hs1), "+r"(hv1));
                    s0b = (u8 *)(hs0 + 0x0978);
                    s1b = (u8 *)(hs1 + 0x0630);
                    v1 = (u8 *)(hv1 + 0x2170);
                    a1 = 1;
                    __asm__ volatile("" : "+r"(s0b), "+r"(s1b), "+r"(v1), "+r"(a1));
                    msg.w[0] = v1;
                    __asm__ volatile("" : : "m"(msg.w[0]));
                    msg.w[2] = s5;
                    __asm__ volatile("" : : "m"(msg.w[2]));
                    a0p = &msg;
                    __asm__ volatile("" : "+r"(a0p));
                    msg.w[3] = v0;
                    __asm__ volatile("" : : "m"(msg.w[3]));
                    msg.w[1] = s0b;
                    __asm__ volatile("" : : "m"(msg.w[1]));
                    msg.w[4] = s1b;
                    __asm__ volatile("" : "+r"(a1) : "m"(msg.w[4]));
                    msg.w[5] = (void *)a1;
                    func_01B0E298(a0p);
                }

                {
                    register u32 hv0 __asm__("$2") = 0x01B00000;
                    register void *a0p __asm__("$4");
                    register Sub1010 *p1070 __asm__("$2");
                    __asm__ volatile("" : "+r"(hv0));
                    a0p = &msg;
                    __asm__ volatile("" : "+r"(a0p));
                    p1070 = (Sub1010 *)(hv0 + 0x1070);
                    __asm__ volatile("" : "+r"(p1070));
                    msg.w[1] = s2;
                    __asm__ volatile("" : "+r"(p1070) : "m"(msg.w[1]));
                    msg.w[0] = p1070;
                    func_01B09DA0(a0p);
                }

                {
                    register u32 hv1 __asm__("$3") = 0x01B00000;
                    register s32 v0_m3000 __asm__("$2") = -0xBB8;
                    register Sub1010 *p1070 __asm__("$3");
                    register u32 ha1 __asm__("$5");
                    register Sub1200 *p12c0 __asm__("$5");
                    register void *a0p __asm__("$4");
                    __asm__ volatile("" : "+r"(hv1), "+r"(v0_m3000));
                    p1070 = (Sub1010 *)(hv1 + 0x1070);
                    ha1 = 0x01B00000;
                    __asm__ volatile("" : "+r"(p1070), "+r"(ha1));
                    p1070->w20 = 0;
                    p12c0 = (Sub1200 *)(ha1 + 0x12C0);
                    __asm__ volatile("" : "+r"(p12c0) : "m"(p1070->w20));
                    p1070->w28 = v0_m3000;
                    a0p = &msg;
                    __asm__ volatile("" : "+r"(a0p) : "m"(p1070->w28));
                    p1070->w24 = 0;
                    __asm__ volatile("" : "+r"(p12c0) : "m"(p1070->w24));
                    msg.w[0] = p12c0;
                    __asm__ volatile("" : : "m"(msg.w[0]));
                    msg.w[1] = s2;
                    func_01B08E60(a0p);
                }

                {
                    register float f1 __asm__("$f1") = 1.5f;
                    register u32 hv0 __asm__("$2") = 0x01B00000;
                    register float f0 __asm__("$f0") = -1.0f;
                    register Sub1200 *p12c0 __asm__("$2");
                    register u32 hv1 __asm__("$3");
                    register u32 ha1 __asm__("$5");
                    register Sub19B0 *p1b10 __asm__("$3");
                    register Sub1010 *p1070 __asm__("$5");
                    register void *a0p __asm__("$4");
                    register u8 *p15c0 __asm__("$2");
                    __asm__ volatile("" : "+f"(f1), "+r"(hv0), "+f"(f0));
                    p12c0 = (Sub1200 *)(hv0 + 0x12C0);
                    hv1 = 0x01B00000;
                    ha1 = 0x01B00000;
                    __asm__ volatile("" : "+r"(p12c0), "+r"(hv1), "+r"(ha1));
                    p12c0->f20 = f1;
                    p1b10 = (Sub19B0 *)(hv1 + 0x1B10);
                    __asm__ volatile("" : "+r"(p1b10) : "m"(p12c0->f20));
                    p12c0->f24 = f0;
                    p1070 = (Sub1010 *)(ha1 + 0x1070);
                    __asm__ volatile("" : "+r"(p1070) : "m"(p12c0->f24));
                    p12c0->f2C = f20;
                    a0p = &msg;
                    __asm__ volatile("" : "+r"(a0p) : "m"(p12c0->f2C));
                    msg.w[3] = p12c0;
                    __asm__ volatile("" : : "m"(msg.w[3]));
                    msg.w[1] = s2;
                    __asm__ volatile("" : : "m"(msg.w[1]));
                    msg.w[2] = p1b10;
                    __asm__ volatile("" : : "m"(msg.w[2]));
                    msg.w[4] = p1070;
                    __asm__ volatile("" : : "m"(msg.w[4]));
                    msg.w[5] = s3;
                    __asm__ volatile("" : : "m"(msg.w[5]));
                    p12c0->f28 = 0.0f;
                    __asm__ volatile("" : : "m"(p12c0->f28));
                    p15c0 = D_01B015C0;
                    __asm__ volatile("" : "+r"(p15c0));
                    msg.w[0] = p15c0;
                    func_01B0B2C0(a0p);
                }

                {
                    register u32 hv1 __asm__("$3") = 0x01B10000;
                    register u32 ha1 __asm__("$5") = 0x01B00000;
                    register void *v0 __asm__("$2");
                    register u8 *a1 __asm__("$5");
                    register u8 *p15c0 __asm__("$3");
                    register s32 one __asm__("$5");
                    register void *a0p __asm__("$4");
                    __asm__ volatile("" : "+r"(hv1), "+r"(ha1));
                    v0 = *(void *volatile *)(hv1 + 0x065C);
                    a1 = (u8 *)(ha1 + 0x2270);
                    __asm__ volatile("" : "+r"(v0), "+r"(a1));
                    msg.w[0] = a1;
                    __asm__ volatile("" : : "m"(msg.w[0]));
                    p15c0 = D_01B015C0_b;
                    __asm__ volatile("" : "+r"(p15c0));
                    one = 1;
                    a0p = &msg;
                    __asm__ volatile("" : "+r"(one), "+r"(a0p));
                    msg.w[1] = s0b;
                    __asm__ volatile("" : : "m"(msg.w[1]));
                    msg.w[2] = p15c0;
                    __asm__ volatile("" : : "m"(msg.w[2]));
                    msg.w[3] = v0;
                    __asm__ volatile("" : : "m"(msg.w[3]));
                    msg.w[4] = s1b;
                    __asm__ volatile("" : "+r"(one) : "m"(msg.w[4]));
                    msg.w[5] = (void *)one;
                    func_01B0E298(a0p);
                }
            }

            func_001CE050(D_01B00580_b, 0xB4);
            fp->state++;
            fp->timer = 0;
        }
        break;
    }

    case 23:
        if (fp->timer >= 4) {
            register Sub10A0 *s2 __asm__("$18") = &D_01B010A0;
            register u8 *s1 __asm__("$17") = D_01B00958;
            register u32 hs4 __asm__("$20") = 0x01B00000;
            register u32 hs3 __asm__("$19") = 0x01B00000;
            register u32 hs0 __asm__("$16") = 0x01B00000;
            register u32 hs5 __asm__("$21") = 0x01B00000;
            register Sub1200 *s0 __asm__("$16");
            register Sub19B0 *s4 __asm__("$20");
            register Sub10E0 *s3 __asm__("$19");
            register u8 *s5 __asm__("$21");
            register u32 s7_hi __asm__("$23");
            __asm__ volatile("" : "+r"(s2), "+r"(s1), "+r"(hs4));
            __asm__ volatile("" : "+r"(hs3), "+r"(hs0), "+r"(hs5));
            s0 = (Sub1200 *)(hs0 + 0x11D0);
            __asm__ volatile("" : "+r"(s0));
            s4 = (Sub19B0 *)(hs4 + 0x1320);
            __asm__ volatile("" : "+r"(s4));
            s3 = (Sub10E0 *)(hs3 + 0x10E0);
            __asm__ volatile("" : "+r"(s3));
            s5 = (u8 *)(hs5 + 0x1C70);
            __asm__ volatile("" : "+r"(s5));

            msg.w[0] = s2;
            msg.w[1] = s1;
            func_01B0A358(&msg);

            s7_hi = 0x01B00000;
            __asm__ volatile("" : "+r"(s7_hi));
            {
                register u8 b __asm__("$2") = *(u8 *)(s7_hi + 0x0580);
                register void *a0p __asm__("$4");
                __asm__ volatile("" : "+r"(b));
                a0p = &msg;
                __asm__ volatile("" : "+r"(a0p));
                msg.w[0] = s0;
                __asm__ volatile("" : : "m"(msg.w[0]));
                s2->b34 = b;
                __asm__ volatile("" : : "m"(s2->b34));
                msg.w[1] = s1;
                func_01B08E60(a0p);
            }

            {
                register float f0 __asm__("$f0") = 1.0f;
                register u32 hv0 __asm__("$2");
                register float f1 __asm__("$f1");
                register u8 *p730 __asm__("$2");
                register void *a0p __asm__("$4");
                __asm__ volatile("" : "+f"(f0));
                hv0 = 0x01B00000;
                __asm__ volatile("" : "+r"(hv0));
                f1 = 0.6f;
                __asm__ volatile("" : "+f"(f1));
                p730 = (u8 *)(hv0 + 0x0730);
                __asm__ volatile("" : "+r"(p730));
                s0->f28 = f0;
                a0p = &msg;
                __asm__ volatile("" : "+r"(a0p) : "m"(s0->f28));
                s0->f2C = f1;
                __asm__ volatile("" : : "m"(s0->f2C));
                msg.w[1] = s1;
                __asm__ volatile("" : : "m"(msg.w[1]));
                msg.w[2] = p730;
                __asm__ volatile("" : : "m"(msg.w[2]));
                msg.w[3] = s3;
                __asm__ volatile("" : : "m"(msg.w[3]));
                msg.w[4] = s2;
                __asm__ volatile("" : : "m"(msg.w[4]));
                msg.w[5] = s0;
                __asm__ volatile("" : : "m"(msg.w[5]));
                s0->f20 = f0;
                __asm__ volatile("" : : "m"(s0->f20));
                s0->f24 = f0;
                __asm__ volatile("" : : "m"(s0->f24));
                msg.w[0] = s4;
                func_01B0B2C0(a0p);
            }

            {
                register u32 hv0 __asm__("$2") = 0x01B10000;
                register u32 hv1 __asm__("$3") = 0x01B00000;
                register void *a3 __asm__("$7");
                register u32 ha1 __asm__("$5");
                register s32 c1 __asm__("$2");
                register u8 *p978 __asm__("$3");
                register u8 *p630 __asm__("$5");
                register s32 c2 __asm__("$6");
                register void *a0p __asm__("$4");
                __asm__ volatile("" : "+r"(hv0), "+r"(hv1));
                a3 = *(void *volatile *)(hv0 + 0x065C);
                ha1 = 0x01B10000;
                __asm__ volatile("" : "+r"(a3), "+r"(ha1));
                c1 = 1;
                p978 = (u8 *)(hv1 + 0x0978);
                __asm__ volatile("" : "+r"(c1), "+r"(p978));
                s4->b14C = c1;
                p630 = (u8 *)(ha1 + 0x0630);
                __asm__ volatile("" : "+r"(p630) : "m"(s4->b14C));
                c2 = 2;
                a0p = &msg;
                __asm__ volatile("" : "+r"(c2), "+r"(a0p));
                msg.w[0] = s5;
                __asm__ volatile("" : : "m"(msg.w[0]));
                msg.w[1] = p978;
                __asm__ volatile("" : : "m"(msg.w[1]));
                msg.w[2] = s4;
                __asm__ volatile("" : : "m"(msg.w[2]));
                msg.w[3] = a3;
                __asm__ volatile("" : : "m"(msg.w[3]));
                msg.w[4] = p630;
                __asm__ volatile("" : "+r"(c2) : "m"(msg.w[4]));
                msg.w[5] = (void *)c2;
                func_01B0E298(a0p);
            }

            func_001C5E90(*(s32 *)(s7_hi + 0x0580), -5, 0);
            {
                register u32 st __asm__("$3") = fp->state;
                fp->timer = 0;
                fp->state = st + 1;
            }
        }
        break;

    case 24:
        if (fp->timer >= 16) {
            D_01B009A0.f6C = 1.0f;
            D_01B009A0.f68 = 1.0f;
            D_01B009A0.f64 = 1.0f;
            D_01B009A0.f60 = 1.0f;
            D_01B009A0.f38 = 1.0f;
            D_01B009A0.f34 = 1.0f;
            D_01B009A0.f30 = 1.0f;

            msg.w[0] = &D_01B009A0;
            msg.w[1] = 0;
            msg.f[2] = 0.05f;
            msg.f[3] = 1.0f;
            func_01B083B8(&msg);

            func_001CE050(D_01B00580, 0xB5);
            fp->state++;
        }
        break;

    case 25:
        if (MsEffectCheckMotion(D_01B00580) != 0) {
            fp->state = 30;
            goto retry;
        }
        break;

    case 30: {
        Sub0AD0 *s0 = &D_01B00AD0;
        s32 r = func_001CE050(D_01B00580, 0xB6);
        MsSetMove(D_01B00580, 1, s0->w74, r, 0, 0, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f);
        fp->state++;
    } break;

    case 31:
        if (MsEffectCheckMotion(D_01B00580) != 0) {
            func_001CE050(D_01B00580, 0xB7);
            fp->state++;
        }
        break;

    case 32:
        if (MsEffectCheckMotion(D_01B00580) != 0) {
            fp->state = 10000;
            goto retry;
        }
        break;

    case 10000:
        MsEffectEndMotion(D_01B00580, 0);
        msg20 = a0->p00;
        func_01B0F2F0(&msg20);
        break;
    }

    fp->timer++;
}
