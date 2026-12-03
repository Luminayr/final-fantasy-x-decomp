/* PAL 0x01B021B0, container 09464 (1,040 B). */
#include "common.h"

typedef int int128 __attribute__((mode(TI)));

typedef union {
    void *p[8];
    float f[8];
    s32 w[8];
} Param;

extern void *D_01B00410;
extern void *D_01B00410_b;
extern void *D_01B00410_c;
extern u8 D_01B00428;
extern u8 D_01B00540[];
extern u8 D_01B005D0[];
extern u8 D_01B007E0[];
extern u8 D_01B007F8[];
extern u8 D_01B007F8_b[];
extern u8 D_01B007F8_c[];
extern u8 D_01B007F8_d[];
extern u8 D_01B007F8_e[];
extern u8 D_01B007F8_f[];
extern u8 D_01B007F8_g[];
extern u8 D_01B007F8_h[];
extern u8 D_01B007F8_i[];
extern u8 D_01B00818[];
extern u8 D_01B00880[];
extern u8 D_01B00CA0[];
extern void func_01B03B70(void *);
extern void func_0014D3F0(int, int, void *);
extern void *D_01B00410_d;
extern u8 D_01B00A80[];
extern u8 D_01B00B20[];
extern u8 D_01B00E18[];
extern u8 D_01B01F00[];
extern u8 D_01B0F778[];
extern void *D_01B0F7A4;

extern void *func_001B4E58(s32);
extern float func_00110180(void *);
extern void *func_002B49A0(void *, s32, s32);
extern void func_002DCE08(void *, void *, float *);
extern void func_002DD0B0(void *, void *);

extern void func_01B06E18(void *);
extern void func_01B08370(void *);
extern void func_01B08E80(void *);
extern void func_01B09CA0(void *);
extern void func_01B0AB38(void *);
extern void func_01B0C3F0(void *);
extern void func_01B0CB18(void *);
extern void func_01B0CB50(void *);
extern void func_01B0D3C0(void *);
extern void func_01B0E370(void *);
extern void func_01B0E778(void *);

void func_01B021B0(u8 *s1)
{
    union {
        float v0[4];
        struct {
            u32 pad[4];
            Param u10;
        } s10;
        struct {
            u32 pad[8];
            Param u20;
        } s20;
    } u;
    Param *p = &u.s10.u10;
    register u8 *d5d0 __asm__("$18");
    register u8 *d818 __asm__("$19");
    register u8 *de18 __asm__("$18");
    register u8 *d540 __asm__("$19");
    float fval;
    register float f20 __asm__("$f20");
    register u8 *part_ptr __asm__("$23") = s1 + 0x100;
    register u8 *p160 __asm__("$30");
    register u8 *p2f0 __asm__("$22");
    register u8 *p320 __asm__("$20");
    register u8 *p130 __asm__("$19");
    register u8 *p350 __asm__("$21");
    void *res;
    u8 *volatile effect;
    u8 *volatile p550;
    u8 *volatile p2b0;

    {
        register Param *a0m __asm__("$4") = p;
        __asm__("" : "+r"(a0m));
        part_ptr = s1 + 0x100;
        p160 = s1 + 0x160;
        p2f0 = s1 + 0x2F0;
        p320 = s1 + 0x320;
        p130 = s1 + 0x130;
        p350 = s1 + 0x350;
        __asm__("" : "+r"(a0m) : "r"(part_ptr), "r"(p160), "r"(p2f0), "r"(p320), "r"(p130), "r"(p350) : "lo");
        p->p[1] = D_01B007F8;
        u.s10.u10.p[0] = part_ptr;
        func_01B06E18(a0m);
    }

    {
        register u32 hv0 __asm__("$2");
        register s32 v1c __asm__("$3");
        register void *v0p __asm__("$2");
        register u8 *a1p __asm__("$5");
        f20 = 1.0f;
        __asm__ volatile("" : "+f"(f20));
        hv0 = 0x01B00000;
        v1c = 11;
        __asm__ volatile("" : "+r"(hv0), "+r"(v1c));
        v0p = (void *)(hv0 + 0x0CA0);
        a1p = s1 + 0x120;
        __asm__ volatile("" : "+r"(v0p), "+r"(v1c), "+r"(a1p));
        u.s10.u10.p[0] = v0p;
        p->w[1] = v1c;
        u.s10.u10.p[2] = a1p;
        func_01B03B70(p);
    }

    {
        register u32 hv1 __asm__("$3");
        register void *v1 __asm__("$3");
        register Param *a0m __asm__("$4");
        *(float *)(s1 + 0x12C) = f20;
        __asm__ volatile("" : : : "memory");
        hv1 = 0x01B00000;
        __asm__ volatile("" : "+r"(hv1));
        u.s10.u10.p[0] = p130;
        v1 = (void *)(hv1 + 0x07F8);
        a0m = p;
        __asm__ volatile("" : "+r"(v1), "+r"(a0m) : : "memory");
        p->p[1] = v1;
        func_01B06E18(a0m);
    }

    {
        register u8 *a1 __asm__("$5");
        register u32 hv1 __asm__("$3");
        register void *v1 __asm__("$3");
        register Param *v0 __asm__("$2");
        register float f0 __asm__("$f0");
        register u32 hs2 __asm__("$18");
        u.s20.u20.p[0] = p160;
        __asm__ volatile("" : : : "memory");
        a1 = s1 + 0x3B0;
        __asm__ volatile("" : "+r"(a1));
        *(float *)(s1 + 0x150) = f20;
        __asm__ volatile("" : "+r"(a1) : : "memory");
        hv1 = 0x01B00000;
        __asm__ volatile("" : "+r"(a1), "+r"(hv1));
        effect = a1;
        v0 = &u.s20.u20;
        __asm__ volatile("" : "+r"(v0), "+r"(hv1) : : "memory");
        *(float *)(s1 + 0x154) = f20;
        a1 = s1 + 0x550;
        __asm__ volatile("" : "+r"(a1), "+r"(hv1), "+r"(v0) : : "memory");
        p550 = a1;
        v1 = (void *)(hv1 + 0x0880);
        __asm__ volatile("" : "+r"(v1), "+r"(v0) : : "memory");
        *(float *)(s1 + 0x158) = f20;
        a1 = s1 + 0x2B0;
        f0 = 0.6f;
        hs2 = 0x01B00000;
        __asm__ volatile("" : "+r"(a1), "+f"(f0), "+r"(hs2), "+r"(v1), "+r"(v0) : : "memory");
        p2b0 = a1;
        d5d0 = (u8 *)(hs2 + 0x05D0);
        __asm__ volatile("" : "+f"(f0), "+r"(d5d0), "+r"(v1), "+r"(v0) : : "memory");
        *(float *)(s1 + 0x15C) = f0;
        {
            register Param *a0m __asm__("$4") = v0;
            __asm__ volatile("" : "+r"(a0m), "+r"(d5d0), "+r"(v1), "+r"(v0) : : "memory");
            u.s20.u20.p[3] = part_ptr;
            __asm__ volatile("" : "+r"(a0m), "+r"(d5d0), "+r"(v1), "+r"(v0) : : "memory");
            v0->p[4] = v1;
            __asm__ volatile("" : "+r"(a0m), "+r"(d5d0), "+r"(v0) : : "memory");
            hv1 = 0x01B00000;
            __asm__ volatile("" : "+r"(a0m), "+r"(d5d0), "+r"(hv1), "+r"(v0) : : "memory");
            u.s20.u20.p[5] = p130;
            v1 = (void *)(hv1 + 0x07F8);
            __asm__ volatile("" : "+r"(a0m), "+r"(d5d0), "+r"(v1), "+r"(v0) : : "memory");
            v0->p[2] = d5d0;
            __asm__ volatile("" : "+r"(a0m), "+r"(v1), "+r"(v0) : : "memory");
            v0->p[1] = v1;
            func_01B0AB38(a0m);
        }
    }

    d818 = D_01B00818;
    u.s10.u10.p[3] = D_01B0F7A4;
    p->p[4] = D_01B0F778;
    p->w[5] = 1;
    u.s10.u10.p[0] = s1;
    p->p[1] = d818;
    u.s10.u10.p[2] = p160;
    func_01B0D3C0(p);

    {
        register u32 ha1 __asm__("$5") = 0x01B00000;
        register s32 a2v __asm__("$6");
        register void *a0p __asm__("$4");
        register s32 a1v __asm__("$5");
        __asm__ volatile("" : "+r"(ha1));
        a2v = 0;
        __asm__ volatile("" : "+r"(ha1), "+r"(a2v));
        a0p = *(void **)(ha1 + 0x0410);
        __asm__ volatile("" : "+r"(a0p), "+r"(a2v));
        a1v = 5;
        func_0014D3F0(7, 0, func_002B49A0(a0p, a1v, a2v));
    }

    {
        register void *v0 __asm__("$2") = D_01B007F8_d;
        u.s10.u10.p[0] = p2f0;
        p->p[1] = v0;
        func_01B06E18(p);
    }

    {
        register int128 q __asm__("$2") = *(int128 *)(s1 + 0x120);
        register u32 hv1 __asm__("$3");
        register void *v1 __asm__("$3");
        register Param *a0m __asm__("$4");
        __asm__ volatile("" : "+r"(q));
        hv1 = 0x01B00000;
        __asm__ volatile("" : "+r"(q), "+r"(hv1));
        u.s10.u10.p[0] = p320;
        v1 = (void *)(hv1 + 0x07F8);
        a0m = p;
        __asm__ volatile("" : "+r"(q), "+r"(v1), "+r"(a0m) : : "memory");
        *(int128 *)(s1 + 0x310) = q;
        __asm__ volatile("" : "+r"(v1), "+r"(a0m) : : "memory");
        p->p[1] = v1;
        func_01B06E18(a0m);
    }

    {
        register float f0 __asm__("$f0") = 0.0015f;
        register u32 ha1 __asm__("$5");
        register void *a1 __asm__("$5");
        register Param *a0m __asm__("$4");
        __asm__ volatile("" : "+f"(f0));
        ha1 = 0x01B00000;
        *(float *)(s1 + 0x348) = f20;
        __asm__ volatile("" : "+r"(ha1), "+f"(f0) : : "memory");
        a1 = (void *)(ha1 + 0x07F8);
        *(float *)(s1 + 0x340) = f20;
        __asm__ volatile("" : "+r"(a1), "+f"(f0) : : "memory");
        a0m = p;
        __asm__ volatile("" : "+r"(a0m), "+r"(a1), "+f"(f0));
        *(float *)(s1 + 0x344) = f20;
        __asm__ volatile("" : "+r"(a0m), "+r"(a1), "+f"(f0) : : "memory");
        *(float *)(s1 + 0x34C) = f0;
        __asm__ volatile("" : "+r"(a0m), "+r"(a1) : : "memory");
        u.s10.u10.p[0] = p350;
        __asm__ volatile("" : "+r"(a0m), "+r"(a1) : : "memory");
        p->p[1] = a1;
        func_01B08E80(a0m);
    }

    *(unsigned long *)(s1 + 0x370) = 0;
    *(unsigned long *)(s1 + 0x378) = 0;

    {
        register u8 *v0p __asm__("$2") = s1 + 0x380;
        register Param *a0m __asm__("$4") = p;
        __asm__ volatile("" : "+r"(v0p), "+r"(a0m) : : "memory");
        u.s10.u10.p[1] = p350;
        __asm__ volatile("" : "+r"(v0p), "+r"(a0m) : : "memory");
        u.s10.u10.p[0] = v0p;
        func_01B09CA0(a0m);
    }

    {
        register u8 *v0e __asm__("$2") = effect;
        register s32 v1c __asm__("$3");
        register Param *a0m __asm__("$4");
        register s32 v0c __asm__("$2");
        register u32 hv1 __asm__("$3");
        register void *v1d __asm__("$3");
        __asm__ volatile("" : "+r"(v0e));
        v1c = 0x1000;
        a0m = p;
        __asm__ volatile("" : "+r"(v0e), "+r"(v1c), "+r"(a0m));
        u.s10.u10.p[0] = v0e;
        __asm__ volatile("" : "+r"(v1c), "+r"(a0m) : : "memory");
        *(s32 *)(s1 + 0x3A4) = v1c;
        v0c = 0x2000;
        __asm__ volatile("" : "+r"(v0c), "+r"(a0m) : : "memory");
        p->p[2] = d5d0;
        hv1 = 0x01B00000;
        __asm__ volatile("" : "+r"(v0c), "+r"(hv1), "+r"(a0m) : : "memory");
        *(unsigned long *)(s1 + 0x3A8) = 0;
        v1d = (void *)(hv1 + 0x07F8);
        __asm__ volatile("" : "+r"(v0c), "+r"(v1d), "+r"(a0m) : : "memory");
        *(s32 *)(s1 + 0x3A0) = v0c;
        __asm__ volatile("" : "+r"(v1d), "+r"(a0m) : : "memory");
        u.s10.u10.p[4] = p350;
        __asm__ volatile("" : "+r"(v1d), "+r"(a0m) : : "memory");
        u.s10.u10.p[5] = p320;
        __asm__ volatile("" : "+r"(v1d), "+r"(a0m) : : "memory");
        p->p[1] = v1d;
        __asm__ volatile("" : "+r"(a0m) : : "memory");
        u.s10.u10.p[3] = p2f0;
        func_01B0AB38(a0m);
    }

    func_002DD0B0(p550, D_01B00A80);

    fval = func_00110180(func_001B4E58(D_01B00428));

    {
        register u8 *a1p __asm__("$5") = p550;
        register u8 *v0p __asm__("$2");
        register float f2 __asm__("$f2");
        register u8 *v1p __asm__("$3");
        register float f1 __asm__("$f1");
        register Param *a0m __asm__("$4");
        __asm__ volatile("" : "+r"(a1p));
        v0p = s1 + 0x500;
        __asm__ volatile("" : "+r"(a1p), "+r"(v0p));
        f2 = 0.63f;
        __asm__ volatile("" : "+r"(a1p), "+r"(v0p), "+f"(f2));
        v1p = s1 + 0x824;
        __asm__ volatile("" : "+r"(a1p), "+r"(v0p), "+r"(v1p), "+f"(f2));
        f1 = 3.0f;
        __asm__ volatile("" : "+r"(a1p), "+r"(v0p), "+r"(v1p) : "f"(f2), "f"(f1));
        a0m = p;
        __asm__ volatile("" : "+r"(a1p), "+r"(v0p), "+r"(v1p), "+r"(a0m) : "f"(f2), "f"(f1) : "memory");
        u.s10.u10.p[1] = p2f0;
        u.s10.u10.f[3] = fval;
        u.s10.u10.p[0] = v0p;
        u.s10.u10.p[2] = a1p;
        p->f[4] = f2;
        p->f[6] = f1;
        u.s10.u10.p[7] = v1p;
        u.s10.u10.w[5] = 0;
        func_01B08370(a0m);
    }

    {
        register float f0 __asm__("$f0") = 0.5f;
        register u32 hv0 __asm__("$2");
        register void *a0p __asm__("$4");
        register s32 a1v __asm__("$5");
        register s32 a2v __asm__("$6");
        __asm__ volatile("" : "+f"(f0));
        hv0 = 0x01B00000;
        __asm__ volatile("" : "+r"(hv0), "+f"(f0));
        a0p = *(void **)(hv0 + 0x0410);
        a1v = 4;
        __asm__ volatile("" : "+r"(a0p), "+r"(a1v), "+f"(f0));
        *(float *)(s1 + 0x534) = f0;
        a2v = 0;
        __asm__ volatile("" : "+r"(a0p), "+r"(a1v), "+r"(a2v), "+f"(f0) : : "memory");
        *(float *)(s1 + 0x530) = f0;
        res = func_002B49A0(a0p, a1v, a2v);
    }

    {
        register u8 *v1p __asm__("$3");
        register Param *a0m __asm__("$4");
        register u8 *v1e __asm__("$3");
        p->p[1] = d818;
        v1p = s1 + 0x2C8;
        __asm__ volatile("" : "+r"(v1p) : : "memory");
        u.s10.u10.p[0] = v1p;
        a0m = p;
        v1e = effect;
        __asm__ volatile("" : "+r"(v1e), "+r"(a0m) : : "memory");
        u.s10.u10.p[3] = res;
        __asm__ volatile("" : "+r"(v1e), "+r"(a0m) : : "memory");
        u.s10.u10.p[2] = v1e;
        func_01B0C3F0(a0m);
    }

    {
        register u8 *a0b __asm__("$4") = p2b0;
        register u32 hv0 __asm__("$2") = 0x01B00000;
        register void *v0p __asm__("$2");
        register Param *a0m __asm__("$4");
        __asm__ volatile("" : "+r"(a0b), "+r"(hv0));
        u.s10.u10.p[2] = s1;
        v0p = (void *)(hv0 + 0x1F00);
        __asm__ volatile("" : "+r"(a0b), "+r"(v0p) : : "memory");
        u.s10.u10.p[0] = a0b;
        p->p[1] = v0p;
        __asm__ volatile("" : : : "memory");
        a0m = p;
        func_01B0E370(a0m);
    }

    {
        register u8 *a1b __asm__("$5") = p2b0;
        register void *v0p __asm__("$2");
        register Param *a0m __asm__("$4");
        __asm__ volatile("" : "+r"(a1b));
        v0p = D_01B007E0;
        __asm__ volatile("" : "+r"(a1b), "+r"(v0p));
        a0m = p;
        __asm__ volatile("" : "+r"(a1b), "+r"(v0p), "+r"(a0m));
        u.s10.u10.p[1] = a1b;
        __asm__ volatile("" : "+r"(v0p), "+r"(a0m) : : "memory");
        u.s10.u10.p[0] = v0p;
        func_01B0E778(a0m);
    }

    {
        register u32 hv0 __asm__("$2") = 0x01B00000;
        register u32 hs2 __asm__("$18");
        register void *v1p __asm__("$3");
        register void *v0p __asm__("$2");
        register u32 hs3 __asm__("$19");
        register Param *a0m __asm__("$4");
        register u32 hv1 __asm__("$3");
        register void *v1f __asm__("$3");
        register u8 *dde0_r __asm__("$21");
        __asm__ volatile("" : "+r"(hv0));
        hs2 = 0x01B00000;
        __asm__ volatile("" : "+r"(hv0), "+r"(hs2));
        v1p = *(void **)(hv0 + 0x0410);
        de18 = (u8 *)(hs2 + 0x0E18);
        hv0 = 0x01B00000;
        __asm__ volatile("" : "+r"(v1p), "+r"(de18), "+r"(hv0));
        *(s16 *)(s1 + 0x560) = 0;
        v0p = (void *)(hv0 + 0x0B20);
        hs3 = 0x01B00000;
        __asm__ volatile("" : "+r"(v1p), "+r"(de18), "+r"(v0p), "+r"(hs3) : : "memory");
        p->p[2] = v0p;
        d540 = (u8 *)(hs3 + 0x0540);
        __asm__ volatile("" : "+r"(v1p), "+r"(de18), "+r"(d540) : : "memory");
        u.s10.u10.p[4] = v1p;
        a0m = p;
        hv1 = 0x01B00000;
        __asm__ volatile("" : "+r"(a0m), "+r"(hv1), "+r"(de18), "+r"(d540) : : "memory");
        u.s10.u10.p[0] = de18;
        v1f = (void *)(hv1 + 0x07F8);
        __asm__ volatile("" : "+r"(a0m), "+r"(v1f), "+r"(de18), "+r"(d540) : : "memory");
        p->p[3] = d540;
        __asm__ volatile("" : "+r"(a0m), "+r"(v1f), "+r"(de18) : : "memory");
        p->p[1] = v1f;
        dde0_r = de18 - 0x38;
        __asm__ volatile("" : "+r"(a0m), "+r"(dde0_r) : : "memory");
        u.s10.u10.w[5] = 0;
        func_01B0CB50(a0m);

        u.s10.u10.p[0] = de18;
        u.s10.u10.w[1] = 0;
        func_01B0CB18(p);

        {
            register u32 ha0 __asm__("$4") = 0x01B00000;
            register u32 ha1 __asm__("$5");
            register void *v0c __asm__("$2");
            register void *a1f __asm__("$5");
            register s32 v1c __asm__("$3");
            __asm__ volatile("" : "+r"(ha0));
            ha1 = 0x01B00000;
            __asm__ volatile("" : "+r"(ha0), "+r"(ha1));
            v0c = *(void **)(ha0 + 0x0410);
            a1f = (void *)(ha1 + 0x07F8);
            __asm__ volatile("" : "+r"(v0c), "+r"(a1f));
            p->p[1] = a1f;
            v1c = 2;
            u.s10.u10.p[2] = p160;
            a0m = p;
            __asm__ volatile("" : "+r"(a0m), "+r"(v0c), "+r"(v1c) : : "memory");
            p->p[3] = d540;
            u.s10.u10.p[4] = v0c;
            p->w[5] = v1c;
            u.s10.u10.p[0] = dde0_r;
            func_01B0CB50(a0m);
        }

        u.s10.u10.p[0] = dde0_r;
        u.s10.u10.w[1] = 0;
        func_01B0CB18(p);
    }

    *(s32 *)(s1 + 0x820) = 0;
}
