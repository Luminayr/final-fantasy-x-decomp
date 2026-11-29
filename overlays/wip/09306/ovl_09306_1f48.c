/* PAL 0x01B01F48, WIP. Only the order of two adjacent address calculations differs. */
#include "common.h"

typedef struct Obj1F48 {
    u8 pad00[0x18];
    u32 state; /* 0x18 */
    u8 pad1C[0x10];
    s32 timer; /* 0x2C */
} Obj1F48;

typedef struct Arg1F48 {
    void *p00;    /* 0x00 */
    Obj1F48 *p04; /* 0x04 */
} Arg1F48;

typedef struct Sub1340 {
    u8 pad00[0x30];
    u8 sub30[0x18]; /* 0x30 */
    float f48;      /* 0x48 */
    float f4C;      /* 0x4C */
    float f50;      /* 0x50 */
} Sub1340;

typedef struct Sub12E0 {
    u8 pad00[0x20];
    float f20; /* 0x20 */
    float f24; /* 0x24 */
    float f28; /* 0x28 */
    float f2C; /* 0x2C */
} Sub12E0;

typedef struct Sub14F0 {
    u8 pad00[0x148];
    void *p148; /* 0x148 */
    u8 b14C;    /* 0x14C */
} Sub14F0;

typedef struct Sub09F0 {
    u8 pad00[0x54];
    s32 w54; /* 0x54 */
} Sub09F0;

typedef struct Sub0FF0 {
    u8 pad00[0x30];
    s32 w30; /* 0x30 */
    s32 w34; /* 0x34 */
    s32 w38; /* 0x38 */
    s32 w3C; /* 0x3C */
    s32 w40; /* 0x40 */
    s32 w44; /* 0x44 */
} Sub0FF0;

typedef struct Sub1040 {
    u8 pad00[0x20];
    s32 w20; /* 0x20 */
    s32 w24; /* 0x24 */
    s32 w28; /* 0x28 */
} Sub1040;

extern s32 D_01B005A8;
extern u8 D_01B005B8;
extern u8 D_01B00760[];
extern u8 D_01B00988[];
extern Sub09F0 D_01B009F0;
extern Sub09F0 D_01B009F0_b;
extern Sub09F0 D_01B009F0_c;
extern Sub09F0 D_01B009F0_d;
extern Sub09F0 D_01B009F0_e;
extern void *D_01B00F68;
extern u8 D_01B00FB0[];
extern Sub0FF0 D_01B00FF0;
extern Sub1040 D_01B01040;
extern u8 D_01B011E0[];
extern u8 D_01B01230[];
extern u8 D_01B01270[];
extern Sub12E0 D_01B012E0;
extern Sub1340 D_01B01340;
extern Sub14F0 D_01B014F0;

extern s32 func_001ACEA0(void);
extern void MsSetBindToElem(s32 a0, s32 a1, s32 a2);
extern void func_001CE050(s32 a0, s32 a1);
extern void MsEffectSetSpeed(s32 a0, s32 a1);
extern void func_002DD0B0(void *a0, void *a1);

extern void func_01B02D68(void *msg);
extern void func_01B02D90(void *msg);
extern void func_01B03010(void *msg);
extern void func_01B03348(void *msg);
extern void func_01B03470(void *msg);
extern void func_01B041A8(void *msg);
extern void func_01B04410(void *msg);
extern void func_01B04480(void *msg);
extern void func_01B044F0(void *msg);
extern void func_01B07648(void *msg);
extern void func_01B080C8(void *msg);
extern void func_01B0AA78(void *msg);
extern void func_01B0EAA8(void *msg);

static inline Sub09F0 *get_09f0(void)
{
    Sub09F0 *p = &D_01B009F0;
    __asm__("" : "+r"(p));
    return p;
}

static inline void set_1340(Sub1340 *s, float a, float b, float c)
{
    s->f48 = a;
    s->f4C = b;
    s->f50 = c;
}

static __inline__ void init_particle_msg(void *data, void **q, float one, void *node)
{
    __asm__("" : : "r"(q), "r"(node));
    q[0] = node;
    __asm__("" : : "r"(q));
}
void func_01B01F48(Arg1F48 *a0)
{
    void *msg0[4]; /* sp+0x00 */
    void *msg1[6]; /* sp+0x10 */
    void *msg30;   /* sp+0x30 */
    void *msg34;   /* sp+0x34 */
    void *msg38;   /* sp+0x38 */
    void *msg3C;   /* sp+0x3C */
    register Obj1F48 *fp __asm__("$30") = a0->p04;
    register u32 st __asm__("$4") = fp->state;
    register u32 c12 __asm__("$3") = 12;

    if (st == c12) {
        goto case_12;
    } else if (st < 13) {
        if (st == 1)
            goto case_1;
        if (st == 0)
            goto case_0;
        if (st == 10)
            goto case_10;
        if (st == 11)
            goto case_11;
        goto done;
    } else {
        if (st == 21)
            goto case_21;
        if (st < 22) {
            if (st == 13)
                goto case_13;
            if (st == 20)
                goto case_20;
            goto done;
        }
        if (st == 22)
            goto case_22;
        if (st == 10000)
            goto case_10000;
        goto done;
    }

    {
        register u32 next __asm__("$2");
    case_0:
        __asm__("" : "+r"(st));
        next = st + 1;
        goto set_state_timer0;

    case_1:
        if (fp->timer >= 30) {
            fp->state = 10;
        }
        goto done;

    case_10:
        fp->state = 11;
    case_11:
        if (fp->timer >= 45) {
            register Sub1340 *s1 __asm__("$17") = &D_01B01340;
            u8 *v0 = D_01B011E0;
            register u8 *s2 __asm__("$18") = D_01B00988;
            Sub14F0 *s3 = &D_01B014F0;
            Sub12E0 *s0 = &D_01B012E0;
            u8 *s4 = D_01B00FB0;
            __asm__("" : "+r"(s3) : "r"(s0));
            msg0[0] = s1;
            msg0[1] = s2;
            msg0[2] = v0;
            func_01B02D90(msg0);

            {
                register void *p __asm__("$3") = &D_01B009F0;
                msg0[1] = s1->sub30;
                msg0[0] = p;
                func_01B044F0(msg0);
            }

            s1->f4C = 0.0005f;
            msg0[0] = s0;
            msg0[1] = s2;
            func_01B07648(msg0);

            {
                register float f0 __asm__("$f0") = 0.001f;
                register void *d760 __asm__("$3");
                register float f1 __asm__("$f1");
                register void **q __asm__("$2");
                __asm__ volatile("" : "+f"(f0));
                f1 = 1.0f;
                init_particle_msg(D_01B00760, msg1, 1.0f, s3);
                d760 = D_01B00760;
                q = msg1;
                __asm__ volatile("" : "+r"(q), "+f"(f0), "+r"(d760), "+f"(f1) : : "memory");
                s0->f28 = f0;
                {
                    register void **a0m __asm__("$4") = q;
                    __asm__ volatile("" : "+r"(a0m), "+f"(f1));
                    s0->f2C = f1;
                    __asm__ volatile("" : "+r"(a0m), "+r"(q), "+r"(d760) : : "memory");
                    q[2] = d760;
                    q[1] = s2;
                    msg1[4] = s4;
                    msg1[5] = s0;
                    __asm__ volatile("" : "+r"(a0m), "+f"(f0) : : "memory");
                    s0->f24 = f0;
                    s0->f20 = f0;
                    msg1[3] = s1;
                    func_01B0AA78(a0m);
                }
            }

            {
                register u8 one __asm__("$2") = 1;
                register void **a0m __asm__("$4");
                msg0[1] = s3;
                s3->b14C = one;
                a0m = msg0;
                __asm__ volatile("" : "+r"(a0m) : : "memory");
                msg0[0] = &D_01B009F0_b;
                func_01B041A8(a0m);
            }

            {
                register void *p __asm__("$3") = &D_01B009F0_c;
                msg0[1] = (void *)0x51;
                msg0[0] = p;
                func_01B04480(msg0);
            }

            {
                Sub09F0 *p = &D_01B009F0_d;
                __asm__("" : "+r"(p));
                func_001CE050(p->w54, 0x51);
            }
            {
                register Sub09F0 *p __asm__("$3") = &D_01B009F0_e;
                __asm__("" : "+r"(p));
                MsEffectSetSpeed(p->w54, 0x200);
            }
            s1->f50 = 0.000005f;
            fp->state++;
            fp->timer = 0;
        }
        goto done;

    case_12:
        if (fp->timer >= 90) {
            Sub09F0 *p = &D_01B009F0;
            __asm__("" : "+r"(p));
            MsEffectSetSpeed(p->w54, 0x300);
            D_01B01340.f50 = 0.00008f;
            fp->state++;
            fp->timer = 0;
        }
        goto done;

    case_13:
        D_01B012E0.f2C -= 1.0f / 60.0f;
        if (fp->timer >= 30) {
            fp->state = 20;
        }
        goto done;

    case_20:
        {
            void *f68 = D_01B00F68;
            register u8 *s4 __asm__("$20") = D_01B01230;
            register u8 *s6 __asm__("$22") = D_01B00988;
            register void *f15 __asm__("$2") = (void *)0xF;
            register Sub1340 *s0 __asm__("$16");
            register u8 *s3 __asm__("$19");
            register Sub14F0 *s7 __asm__("$23");
            register Sub0FF0 *s1 __asm__("$17");
            register Sub1040 *s5 __asm__("$21");
            register s32 one __asm__("$18");
            register void **a0m __asm__("$4");

            __asm__ volatile("" : "+r"(s4), "+r"(s6), "+r"(f15));
            s0 = &D_01B01340;
            s3 = D_01B01270;
            s7 = &D_01B014F0;
            s1 = &D_01B00FF0;
            s5 = &D_01B01040;
            __asm__("" : : "r"(s3));
            __asm__("" : : "r"(s0));

            msg0[2] = f68;
            __asm__("" : : "r"(s7));
            msg0[3] = f15;
            __asm__ volatile("" : : : "memory");
            a0m = msg0;
            msg0[0] = s4;
            __asm__ volatile("" : "+r"(a0m) : : "memory");
            one = 1;
            __asm__ volatile("" : "+r"(one), "+r"(a0m) : : "memory");
            msg0[1] = s6;
            func_01B080C8(a0m);

            func_002DD0B0(s0->sub30, s3 + 0x20);

            msg0[0] = s0;
            msg0[1] = s4;
            func_01B02D68(msg0);

            {
                register float z __asm__("$f2") = 0.0f;
                register void **a0m2 __asm__("$4") = msg0;
                __asm__ volatile("" : "+f"(z), "+r"(a0m2));
                s0->f50 = z;
                s0->f48 = 0.4f;
                s0->f4C = z;
                msg0[0] = s1;
                msg0[1] = s6;
                ((float *)msg0)[2] = 0.95f;
                func_01B03010(a0m2);
            }

            {
                s32 a = s5->w20;
                s32 b = s5->w24;
                s32 c = s5->w28;
                s1->w30 = a;
                s1->w34 = b;
                s1->w38 = c;
            }

            {
                register s32 v0 __asm__("$2") = one - (func_001ACEA0() & 2);
                s1->w3C = v0 << 16;
            }
            {
                register s32 v0 __asm__("$2") = one - (func_001ACEA0() & 2);
                s1->w40 = -(v0 << 15);
            }
            {
                s32 r = func_001ACEA0() & 2;
                s7->p148 = s1;
                {
                    register void *v0 __asm__("$2");
                    register s32 s2r __asm__("$18") = one - r;
                    register void *v1 __asm__("$3") = (void *)0x10;
                    register void **a0m3 __asm__("$4");
                    __asm__ volatile("" : "+r"(s2r), "+r"(v1));
                    v0 = &D_01B009F0;
                    s2r <<= 14;
                    a0m3 = msg0;
                    __asm__ volatile("" : "+r"(s2r), "+r"(v0), "+r"(a0m3));
                    msg0[0] = v0;
                    __asm__ volatile("" : "+r"(s2r), "+r"(a0m3) : : "memory");
                    s1->w44 = s2r;
                    msg0[1] = v1;
                    func_01B04480(a0m3);
                }
            }

            fp->state++;
            fp->timer = 0;
        }
        goto done;

    case_21:
        D_01B012E0.f2C += 0.1f;
        if (D_01B012E0.f2C >= 1.0f) {
            D_01B012E0.f2C = 1.0f;
        }
        if (fp->timer >= 10) {
            next = 22;
            goto set_state_timer0;
        }
        goto done;

    case_22:
        if (fp->timer >= 50) {
            register void *v __asm__("$3") = &D_01B009F0;
            msg30 = v;
            func_01B04410(&msg30);
            next = 10000;
        set_state_timer0:
            fp->timer = 0;
            __asm__("");
            fp->state = next;
        }
        goto done;
    }

case_10000:
    {
        register u32 a __asm__("$4");
        register s32 b __asm__("$5");
        register s32 c __asm__("$6");
        register u8 *p __asm__("$2");
        u8 *s0;
        register s32 *src __asm__("$3");
        src = &D_01B005A8;
        c = 15;
        a = D_01B005B8;
        __asm__ volatile("" : "+r"(a));
        p = (u8 *)&D_01B009F0;
        s0 = p - 0x20;
        b = *src;
        MsSetBindToElem(a, b, c);
        msg34 = s0;
        func_01B03470(&msg34);
        msg38 = s0;
        func_01B03348(&msg38);
        msg3C = a0->p00;
        func_01B0EAA8(&msg3C);
    }

done:
    fp->timer++;
}
