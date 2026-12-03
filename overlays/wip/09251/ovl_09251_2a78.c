/* PAL 0x01B02A78, WIP. Recovered Antigravity effect dispatcher. */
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
        register Sub19B0 *s2 __asm__("$18") = &D_01B019B0[0];
        register Sub1200 *s0 __asm__("$16") = &D_01B01200[0];
        register Sub1010 *s3 __asm__("$19") = &D_01B01010;
        Sub1200 *s4 = &s0[1];
        Sub1200 *s5;
        register u8 *s1 __asm__("$17");

        msg.w[0] = &D_01B00A60[0];
        msg.w[1] = 0;
        func_01B0D9F0(&msg);

        s1 = D_01B00958;
        s5 = &s0[2];
        msg.w[0] = s3;
        msg.w[1] = s1;
        func_01B09DA0(&msg);

        s3->w20 = 0;
        s3->w24 = -0x4000;
        s3->w28 = 0;

        msg.w[0] = s0;
        msg.w[1] = s1;
        func_01B08E60(&msg);

        s0->f20 = 1.0f;
        s0->f24 = 0.6f;
        s0->f28 = 1.0f;
        s0->f2C = 0.1f;

        msg.w[0] = s4;
        msg.w[1] = s1;
        func_01B08E60(&msg);

        s4->f20 = -2000.0f;
        s4->f24 = 0.0f;
        s4->f28 = 1200.0f;
        s4->f2C = 1.0f;

        msg.w[0] = s2;
        msg.w[1] = s1;
        msg.w[2] = s4;
        msg.w[3] = s3;
        msg.w[4] = s0;
        func_01B0CB78(&msg);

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
            register Sub19B0 *p0 __asm__("$5") = &D_01B01B10;
            s5->f20 = -2000.0f;
            s5->f28 = -1200.0f;
            s5->f2C = 1.0f;
            msg.w[1] = s1;
            msg.w[2] = s5;
            msg.w[3] = s3;
            msg.w[4] = s0;
            s5->f24 = 0.0f;
            __asm__("" : "+r"(p0));
            msg.w[0] = p0;
            func_01B0CB78(&msg);
        }

        {
            s32 arg1 = D_01B00580_c;
            register Sub19B0 *p1 __asm__("$3");
            register s32 one __asm__("$5") = 1;
            s32 h;
            register Sub19B0 *p2 __asm__("$5");
            register Sub19B0 *p3 __asm__("$3");
            p1 = &D_01B01B10_b;
            __asm__("" : "+r"(p1), "+r"(one));
            p1->b14C = one;
            h = MsGetChrHandle(arg1);
            {
                s32 arg2 = D_01B00580_d;
                p2 = &D_01B01B10_c;
                __asm__("" : "+r"(p2));
                p2->w154 = 0x36;
                p3 = &D_01B01B10_d;
                __asm__("" : "+r"(p3));
                p3->w150 = h;
                func_001CE050(arg2, 0xB3);
            }
        }
        fp->state++;
        fp->timer = 0;
    } break;

    case 21:
        if (fp->timer >= 3) {
            register Sub1D70 *s0 __asm__("$16") = D_01B01D70;
            register Sub1D70 *s6 __asm__("$22") = &s0[2];
            Sub1D70 *s0b = &s0[3];
            register Sub19B0 *s1 __asm__("$17") = D_01B019B0;
            register Sub19B0 *s7 __asm__("$23") = &s1[1];
            register u8 *s4 __asm__("$20") = D_01B00978;
            register u8 *s5 __asm__("$21") = D_01B10630;
            register u8 *s2 __asm__("$18") = D_01B01710;
            register u8 *s3 __asm__("$19");

            {
                register void *v0 __asm__("$2") = D_01B1065C;
                msg.w[0] = s0;
                msg.w[3] = v0;
                msg.w[1] = s4;
                msg.w[2] = s1;
                msg.w[4] = s5;
                msg.w[5] = 0;
                func_01B0E298(&msg);
            }

            s3 = D_01B00958;

            msg.w[0] = s2;
            msg.w[1] = s3;
            msg.w[2] = s1;
            func_01B03BA8(&msg);

            {
                register void *v0 __asm__("$2") = D_01B1065C_b;
                register s32 a1 __asm__("$5");
                msg.w[0] = s6;
                msg.w[2] = s2;
                msg.w[3] = v0;
                msg.w[1] = s4;
                msg.w[4] = s5;
                a1 = 3;
                __asm__("" : "+r"(a1));
                msg.w[5] = (void *)a1;
                func_01B0E298(&msg);
            }

            {
                register void *v0 __asm__("$2") = D_01B1065C_c;
                register u8 *a1 __asm__("$5") = D_01B01E70;
                msg.w[0] = a1;
                msg.w[3] = v0;
                msg.w[1] = s4;
                msg.w[2] = s7;
                msg.w[4] = s5;
                msg.w[5] = 0;
                func_01B0E298(&msg);
            }

            {
                register u8 *p1860 __asm__("$2") = D_01B01860;
                __asm__("" : "+r"(p1860));
                msg.w[1] = s3;
                msg.w[2] = s7;
                msg.w[0] = p1860;
                func_01B03BA8(&msg);
            }

            {
                register void *v0 __asm__("$2") = D_01B1065C_d;
                register u8 *p1860 __asm__("$5") = D_01B01860;
                register s32 c3 __asm__("$2");
                msg.w[0] = s0b;
                msg.w[3] = v0;
                c3 = 3;
                msg.w[1] = s4;
                msg.w[2] = p1860;
                msg.w[4] = s5;
                msg.w[5] = (void *)c3;
                func_01B0E298(&msg);
            }

            fp->state++;
        }
        break;

    case 22:
        if (MsEffectCheckMotion(D_01B00580) != 0) {
            register Sub19B0 *s4 __asm__("$20") = &D_01B019B0[0];
            register Sub1010 *s1 __asm__("$17") = &D_01B01040;
            register Sub1200 *s0 __asm__("$16") = D_01B01290;
            register u8 *s5 __asm__("$21") = D_01B01470;
            Sub1200 *s3 = &s0[2];
            register u8 *s2 __asm__("$18");

            D_01B009A0.f30 = 0.5f;
            msg.w[0] = &D_01B009A0;
            D_01B009A0.f6C = 0.5f;
            D_01B009A0.f68 = 0.5f;
            D_01B009A0.f64 = 0.5f;
            D_01B009A0.f60 = 0.5f;
            D_01B009A0.f38 = 0.5f;
            D_01B009A0.f34 = 0.5f;

            msg.w[1] = 0;
            msg.f[2] = 0.3f;
            func_01B082D8(&msg);

            s2 = D_01B00958;
            msg.w[0] = s3;
            msg.w[1] = s2;
            func_01B08E60(&msg);

            s3->f2C = 0.3f;
            s3->f20 = 1.0f;
            s3->f24 = 1.0f;
            s3->f28 = 1.0f;

            msg.w[0] = s1;
            msg.w[1] = s2;
            func_01B09DA0(&msg);

            s1->w20 = 0;
            s1->w28 = 0x8BB8;
            s1->w24 = 0;

            msg.w[0] = s0;
            msg.w[1] = s2;
            func_01B08E60(&msg);

            msg.w[2] = s4;
            s0->f20 = -1.5f;
            msg.w[3] = s0;
            msg.w[4] = s1;
            s0->f24 = 1.0f;
            s0->f28 = 0.0f;
            s0->f2C = 1.0f;
            msg.w[0] = s5;
            msg.w[1] = s2;
            msg.w[5] = s3;
            func_01B0B2C0(&msg);

            {
                register u8 *s0b __asm__("$16") = D_01B00978;
                register u8 *s1b __asm__("$17") = D_01B10630;
                {
                    register void *v0 __asm__("$2") = D_01B1065C;
                    register u8 *v1 __asm__("$3") = D_01B02170;
                    register s32 a1 __asm__("$5");
                    msg.w[0] = v1;
                    msg.w[2] = s5;
                    msg.w[3] = v0;
                    msg.w[1] = s0b;
                    msg.w[4] = s1b;
                    a1 = 1;
                    __asm__("" : "+r"(a1));
                    msg.w[5] = (void *)a1;
                    func_01B0E298(&msg);
                }

                {
                    msg.w[1] = s2;
                    msg.w[0] = &D_01B01070;
                    func_01B09DA0(&msg);
                }

                {
                    D_01B01070_b.w20 = 0;
                    D_01B01070_b.w28 = -0xBB8;
                    D_01B01070_b.w24 = 0;
                    msg.w[0] = &D_01B012C0;
                    msg.w[1] = s2;
                    func_01B08E60(&msg);
                }

                {
                    D_01B012C0_b.f20 = 1.5f;
                    D_01B012C0_b.f24 = -1.0f;
                    D_01B012C0_b.f2C = 1.0f;
                    msg.w[3] = &D_01B012C0_b;
                    msg.w[1] = s2;
                    msg.w[2] = &D_01B01B10;
                    msg.w[4] = &D_01B01070_c;
                    msg.w[5] = s3;
                    D_01B012C0_b.f28 = 0.0f;
                    msg.w[0] = D_01B015C0;
                    func_01B0B2C0(&msg);
                }

                {
                    register void *v0 __asm__("$2") = D_01B1065C_b;
                    register u8 *a1 __asm__("$5") = D_01B02270;
                    register s32 one __asm__("$5");
                    msg.w[0] = a1;
                    msg.w[1] = s0b;
                    msg.w[2] = D_01B015C0_b;
                    msg.w[3] = v0;
                    msg.w[4] = s1b;
                    one = 1;
                    __asm__("" : "+r"(one));
                    msg.w[5] = (void *)one;
                    func_01B0E298(&msg);
                }
            }

            func_001CE050(D_01B00580_b, 0xB4);
            fp->state++;
            fp->timer = 0;
        }
        break;

    case 23:
        if (fp->timer >= 4) {
            Sub10A0 *s2 = &D_01B010A0;
            u8 *s1 = D_01B00958;
            Sub1200 *s0 = &D_01B011D0;
            Sub19B0 *s4 = &D_01B01320;
            Sub10E0 *s3 = &D_01B010E0;
            u8 *s5 = D_01B01C70;
            register u8 *s7 __asm__("$23");

            msg.w[0] = s2;
            msg.w[1] = s1;
            func_01B0A358(&msg);

            s2->b34 = (u8)D_01B00580;

            msg.w[0] = s0;
            msg.w[1] = s1;
            func_01B08E60(&msg);

            s0->f20 = 1.0f;
            s0->f24 = 1.0f;
            s0->f28 = 1.0f;
            s0->f2C = 0.6f;

            msg.w[0] = s4;
            msg.w[1] = s1;
            msg.w[2] = D_01B00730;
            msg.w[3] = s3;
            msg.w[4] = s2;
            msg.w[5] = s0;
            func_01B0B2C0(&msg);

            s4->b14C = 1;

            msg.w[0] = s5;
            msg.w[1] = D_01B00978;
            msg.w[2] = s4;
            msg.w[3] = D_01B1065C;
            msg.w[4] = D_01B10630;
            msg.w[5] = (void *)2;
            func_01B0E298(&msg);

            func_001C5E90(D_01B00580, -5, 0);
            fp->state++;
            fp->timer = 0;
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
