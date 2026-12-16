/* PAL 0x01B02188, container 09222 (1,016 B). */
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
extern u8 D_01B009B0[];
extern u8 D_01B00A80[];
extern u8 D_01B00B20[];
extern u8 D_01B00E18[];
extern u8 D_01B01F00[];
extern u8 D_01B0F6D0[];
extern void *D_01B0F6FC;

extern void *func_001B4E58(s32);
extern float func_00110180(void *);
extern void *func_002B49A0(void *, s32, s32);
extern void func_002DCE08(void *, void *, float *);
extern void func_002DD0B0(void *, void *);

extern void func_01B06D88(void *);
extern void func_01B082E0(void *);
extern void func_01B08DF0(void *);
extern void func_01B09C10(void *);
extern void func_01B0AAA8(void *);
extern void func_01B0C360(void *);
extern void func_01B0CA88(void *);
extern void func_01B0CAC0(void *);
extern void func_01B0D330(void *);
extern void func_01B0E2E0(void *);
extern void func_01B0E6E8(void *);

void func_01B02188(u8 *s1)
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
    u8 *d5d0;
    u8 *d818;
    register u8 *de18 __asm__("$18"); /* DEBT(REG): pin to match ee-gcc register allocation */
    u8 *d540;
    float fval;
    float f20;
    u8 *part_ptr = s1 + 0x100;
    u8 *p160;
    u8 *p2f0;
    register u8 *p320 __asm__("$20"); /* DEBT(REG): pin to match ee-gcc register allocation */
    u8 *p130;
    u8 *p350;
    void *res;
    u8 *volatile effect;
    u8 *volatile p550;
    u8 *volatile p2b0;

    {
        register Param *a0m __asm__("$4") = p; /* DEBT(REG): pin to match ee-gcc register allocation */
        p160 = s1 + 0x160;
        p2f0 = s1 + 0x2F0;
        p320 = s1 + 0x320;
        p130 = s1 + 0x130;
        p350 = s1 + 0x350;
        __asm__("" : "+r"(a0m) : "r"(p160), "r"(p2f0), "r"(p320), "r"(p130), "r"(p350) : "lo"); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        p->p[1] = D_01B007F8;
        u.s10.u10.p[0] = part_ptr;
        func_01B06D88(a0m);
    }

    {
        float f0;
        u32 ha1;
        float f1;
        void *a0p;
        void *a1p;
        float *a2p;
        f20 = 1.0f;
        f0 = -7.5f;
        ha1 = 0x01B00000;
        f1 = -10.0f;
        a0p = s1 + 0x120;
        __asm__ volatile("" : "+r"(a0p), "+f"(f20), "+f"(f0), "+r"(ha1), "+f"(f1)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        u.v0[3] = f20;
        __asm__ volatile("" : "+r"(a0p), "+r"(ha1), "+f"(f0), "+f"(f1) : : "memory"); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        a1p = (void *)(ha1 + 0x09B0);
        __asm__ volatile("" : "+r"(a0p), "+r"(a1p), "+f"(f0), "+f"(f1)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        u.v0[1] = f0;
        a2p = u.v0;
        u.v0[2] = f1;
        u.v0[0] = 0.0f;
        func_002DCE08(a0p, a1p, a2p);
    }

    {
        register void *v1 __asm__("$3") = D_01B007F8_b; /* DEBT(REG): pin to match ee-gcc register allocation */
        u.s10.u10.p[0] = p130;
        p->p[1] = v1;
        func_01B06D88(p);
    }

    {
        u8 *a1;
        register u32 hv1 __asm__("$3"); /* DEBT(REG): pin to match ee-gcc register allocation */
        void *v1;
        Param *v0;
        float f0;
        u32 hs2;
        u.s20.u20.p[0] = p160;
        a1 = s1 + 0x3B0;
        *(float *)(s1 + 0x150) = f20;
        hv1 = 0x01B00000;
        __asm__ volatile("" : "+r"(a1), "+r"(hv1)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        effect = a1;
        v0 = &u.s20.u20;
        *(float *)(s1 + 0x154) = f20;
        a1 = s1 + 0x550;
        f0 = 0.6f;
        __asm__ volatile("" : "+r"(a1), "+f"(f0), "+r"(hv1), "+r"(v0) : : "memory"); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        v1 = (void *)(hv1 + 0x0880);
        __asm__ volatile("" : "+r"(a1), "+f"(f0), "+r"(v1), "+r"(v0)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        p550 = a1;
        hs2 = 0x01B00000;
        *(float *)(s1 + 0x158) = f20;
        a1 = s1 + 0x2B0;
        __asm__ volatile("" : "+r"(a1), "+r"(hs2), "+f"(f0), "+r"(v1), "+r"(v0) : : "memory"); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        *(float *)(s1 + 0x15C) = f0;
        d5d0 = (u8 *)(hs2 + 0x05D0);
        u.s20.u20.p[3] = part_ptr;
        {
            Param *a0m = v0;
            __asm__ volatile("" : "+r"(a0m), "+r"(a1), "+r"(v1), "+r"(v0) : : "memory"); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            p2b0 = a1;
            v0->p[4] = v1;
            __asm__ volatile("" : "+r"(a0m), "+r"(v0) : : "memory"); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            hv1 = 0x01B00000;
            __asm__ volatile("" : "+r"(a0m), "+r"(hv1), "+r"(v0) : : "memory"); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            u.s20.u20.p[5] = p130;
            v1 = (void *)(hv1 + 0x07F8);
            v0->p[2] = d5d0;
            __asm__ volatile("" : "+r"(a0m), "+r"(v1), "+r"(v0) : : "memory"); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            v0->p[1] = v1;
            func_01B0AAA8(a0m);
        }
    }

    d818 = D_01B00818;
    u.s10.u10.p[3] = D_01B0F6FC;
    p->p[4] = D_01B0F6D0;
    p->w[5] = 1;
    u.s10.u10.p[0] = s1;
    p->p[1] = d818;
    u.s10.u10.p[2] = p160;
    func_01B0D330(p);

    {
        register void *a1 __asm__("$5") = D_01B007F8_d; /* DEBT(REG): pin to match ee-gcc register allocation */
        u.s10.u10.p[0] = p2f0;
        p->p[1] = a1;
        func_01B06D88(p);
    }

    {
        int128 q = *(int128 *)(s1 + 0x120);
        Param *a0m;
        a0m = p;
        u.s10.u10.p[0] = p320;
        *(int128 *)(s1 + 0x310) = q;
        __asm__ volatile("" : "+r"(a0m) : : "memory"); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        p->p[1] = D_01B007F8_e;
        func_01B06D88(a0m);
    }

    {
        float f0 = 0.002f;
        u32 hv1;
        register void *v1 __asm__("$3"); /* DEBT(REG): pin to match ee-gcc register allocation */
        Param *a0m;
        hv1 = 0x01B00000;
        *(float *)(s1 + 0x348) = f20;
        __asm__ volatile("" : "+r"(hv1), "+f"(f0) : : "memory"); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        v1 = (void *)(hv1 + 0x07F8);
        *(float *)(s1 + 0x340) = f20;
        a0m = p;
        __asm__ volatile("" : "+r"(a0m), "+r"(v1), "+f"(f0)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        *(float *)(s1 + 0x344) = f20;
        __asm__ volatile("" : "+r"(a0m), "+r"(v1), "+f"(f0) : : "memory"); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        *(float *)(s1 + 0x34C) = f0;
        u.s10.u10.p[0] = p350;
        __asm__ volatile("" : "+r"(a0m), "+r"(v1) : : "memory"); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        p->p[1] = v1;
        func_01B08DF0(a0m);
    }

    *(unsigned long *)(s1 + 0x370) = 0;
    *(unsigned long *)(s1 + 0x378) = 0;

    {
        u8 *v0p = s1 + 0x380;
        Param *a0m = p;
        u.s10.u10.p[1] = p350;
        __asm__ volatile("" : "+r"(v0p), "+r"(a0m) : : "memory"); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        u.s10.u10.p[0] = v0p;
        func_01B09C10(a0m);
    }

    {
        u8 *a0e = effect;
        s32 v0c;
        s32 v1c;
        register u32 ha1 __asm__("$5"); /* DEBT(REG): pin to match ee-gcc register allocation */
        void *a1d;
        Param *a0m;
        v0c = 0x2000;
        v1c = 0x1000;
        ha1 = 0x01B00000;
        __asm__ volatile("" : "+r"(a0e), "+r"(v0c), "+r"(v1c), "+r"(ha1)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        u.s10.u10.p[0] = a0e;
        a1d = (void *)(ha1 + 0x07F8);
        p->p[2] = d5d0;
        a0m = p;
        *(unsigned long *)(s1 + 0x3A8) = 0;
        __asm__ volatile("" : "+r"(a0m), "+r"(v0c), "+r"(v1c), "+r"(a1d) : : "memory"); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        *(s32 *)(s1 + 0x3A0) = v0c;
        *(s32 *)(s1 + 0x3A4) = v1c;
        u.s10.u10.p[4] = p350;
        u.s10.u10.p[5] = p320;
        __asm__ volatile("" : "+r"(a0m), "+r"(a1d) : : "memory"); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        p->p[1] = a1d;
        u.s10.u10.p[3] = p2f0;
        func_01B0AAA8(a0m);
    }

    func_002DD0B0(p550, D_01B00A80);

    fval = func_00110180(func_001B4E58(D_01B00428));

    {
        u8 *v0p = s1 + 0x500;
        float f2 = 0.63f;
        register u8 *v1p __asm__("$3"); /* DEBT(REG): pin to match ee-gcc register allocation */
        Param *a0m;
        register float f1 __asm__("$f1"); /* DEBT(REG): pin to match ee-gcc register allocation */
        __asm__ volatile("" : "+r"(v0p), "+f"(f2)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        u.s10.u10.p[0] = v0p;
        v1p = s1 + 0x824;
        v0p = p550;
        a0m = p;
        f1 = 3.0f;
        u.s10.u10.p[1] = p2f0;
        u.s10.u10.f[3] = fval;
        u.s10.u10.p[2] = v0p;
        p->f[4] = f2;
        p->f[6] = f1;
        u.s10.u10.p[7] = v1p;
        u.s10.u10.w[5] = 0;
        func_01B082E0(a0m);
    }

    {
        float f0 = 0.5f;
        register u32 hv1 __asm__("$3"); /* DEBT(REG): pin to match ee-gcc register allocation */
        void *a0p;
        s32 a1v;
        s32 a2v;
        hv1 = 0x01B00000;
        __asm__ volatile("" : "+r"(hv1), "+f"(f0)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        a0p = *(void **)(hv1 + 0x0410);
        a1v = 4;
        __asm__ volatile("" : "+r"(a0p), "+r"(a1v), "+f"(f0)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        *(float *)(s1 + 0x534) = f0;
        a2v = 0;
        __asm__ volatile("" : "+r"(a0p), "+r"(a1v), "+r"(a2v), "+f"(f0) : : "memory"); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        *(float *)(s1 + 0x530) = f0;
        res = func_002B49A0(a0p, a1v, a2v);
    }

    {
        u8 *v1p;
        Param *a0m;
        u8 *a1e;
        p->p[1] = d818;
        v1p = s1 + 0x2C8;
        a0m = p;
        __asm__ volatile("" : "+r"(v1p), "+r"(a0m) : : "memory"); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        u.s10.u10.p[0] = v1p;
        a1e = effect;
        __asm__ volatile("" : "+r"(a1e), "+r"(a0m) : : "memory"); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        u.s10.u10.p[3] = res;
        u.s10.u10.p[2] = a1e;
        func_01B0C360(a0m);
    }

    {
        u8 *v1p = p2b0;
        register u32 hv0 __asm__("$2") = 0x01B00000; /* DEBT(REG): pin to match ee-gcc register allocation */
        register void *v0p __asm__("$2"); /* DEBT(REG): pin to match ee-gcc register allocation */
        __asm__ volatile("" : "+r"(v1p), "+r"(hv0)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        u.s10.u10.p[2] = s1;
        v0p = (void *)(hv0 + 0x1F00);
        __asm__ volatile("" : "+r"(v1p), "+r"(v0p) : : "memory"); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        u.s10.u10.p[0] = v1p;
        p->p[1] = v0p;
        func_01B0E2E0(p);
    }

    {
        register u8 *a0b __asm__("$4") = p2b0; /* DEBT(REG): pin to match ee-gcc register allocation */
        register void *v0p __asm__("$2"); /* DEBT(REG): pin to match ee-gcc register allocation */
        v0p = D_01B007E0;
        u.s10.u10.p[1] = a0b;
        u.s10.u10.p[0] = v0p;
        func_01B0E6E8(p);
    }

    {
        register u32 ha1 __asm__("$5") = 0x01B00000; /* DEBT(REG): pin to match ee-gcc register allocation */
        register u32 hv0 __asm__("$2"); /* DEBT(REG): pin to match ee-gcc register allocation */
        void *v1p;
        void *v0p;
        register u32 hs3 __asm__("$19"); /* DEBT(REG): pin to match ee-gcc register allocation */
        Param *a0m;
        register u8 *dde0_r __asm__("$21"); /* DEBT(REG): pin to match ee-gcc register allocation */
        hv0 = 0x01B00000;
        __asm__ volatile("" : "+r"(ha1), "+r"(hv0)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        v1p = *(void **)(ha1 + 0x0410);
        v0p = (void *)(hv0 + 0x0B20);
        p->p[2] = v0p;
        __asm__ volatile("" : "+r"(v1p) : : "memory"); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        de18 = D_01B00E18;
        __asm__ volatile("" : "+r"(de18), "+r"(v1p) : : "memory"); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        *(s16 *)(s1 + 0x560) = 0;
        hs3 = 0x01B00000;
        hv0 = 0x01B00000;
        __asm__ volatile("" : "+r"(hs3), "+r"(hv0), "+r"(de18), "+r"(v1p)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        d540 = (u8 *)(hs3 + 0x0540);
        u.s10.u10.p[0] = de18;
        __asm__ volatile("" : "+r"(d540), "+r"(hv0), "+r"(de18), "+r"(v1p) : : "memory"); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        u.s10.u10.p[4] = v1p;
        v0p = (void *)(hv0 + 0x07F8);
        p->p[3] = d540;
        a0m = p;
        __asm__ volatile("" : "+r"(a0m), "+r"(v0p), "+r"(de18) : : "memory"); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        p->p[1] = v0p;
        dde0_r = de18 - 0x38;
        u.s10.u10.w[5] = 0;
        func_01B0CAC0(a0m);

        u.s10.u10.p[0] = de18;
        u.s10.u10.w[1] = 0;
        func_01B0CA88(p);

        {
            void *v0c = D_01B00410_c;
            register void *a0f __asm__("$4") = D_01B007F8_i; /* DEBT(REG): pin to match ee-gcc register allocation */
            s32 v1c;
            __asm__ volatile("" : "+r"(v0c), "+r"(a0f)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            p->p[1] = a0f;
            v1c = 2;
            u.s10.u10.p[2] = p160;
            a0m = p;
            p->p[3] = d540;
            u.s10.u10.p[4] = v0c;
            p->w[5] = v1c;
            u.s10.u10.p[0] = dde0_r;
            func_01B0CAC0(a0m);
        }

        u.s10.u10.p[0] = dde0_r;
        u.s10.u10.w[1] = 0;
        func_01B0CA88(p);
    }

    *(s32 *)(s1 + 0x820) = 0;
}
