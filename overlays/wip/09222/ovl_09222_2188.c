/* Unmatched work in progress. ee-gcc2.9-991111-01 -O2. Original 1016 B, compiled 1008 B. */
#include "common.h"

typedef int int128 __attribute__((mode(TI)));

typedef union {
    void *p[8];
    float f[8];
    s32 w[8];
} Param;

extern void *D_01B00410;
extern u8 D_01B00428;
extern u8 D_01B00540[];
extern u8 D_01B005D0[];
extern u8 D_01B007E0[];
extern u8 D_01B007F8[];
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
    Param *p2;
    register u8 *d5d0 __asm__("$18");
    u8 *d818;
    u8 *de18;
    u8 *dde0;
    u8 *d540;
    float fval;
    register u8 *part_ptr __asm__("$23") = s1 + 0x100;
    void *res;
    u8 *volatile effect;

    p->p[1] = D_01B007F8;
    u.s10.u10.p[0] = part_ptr;
    func_01B06D88(p);

    u.v0[0] = 0.0f;
    u.v0[1] = -7.5f;
    u.v0[2] = -10.0f;
    u.v0[3] = 1.0f;
    func_002DCE08(s1 + 0x120, D_01B009B0, u.v0);

    u.s10.u10.p[0] = s1 + 0x130;
    p->p[1] = D_01B007F8;
    func_01B06D88(p);

    effect = s1 + 0x3B0;
    u.s20.u20.p[0] = s1 + 0x160;
    *(float *)(s1 + 0x150) = 1.0f;
    *(float *)(s1 + 0x154) = 1.0f;
    *(float *)(s1 + 0x158) = 1.0f;
    *(float *)(s1 + 0x15C) = 0.6f;

    p2 = &u.s20.u20;
    d5d0 = D_01B005D0;
    u.s20.u20.p[3] = part_ptr;
    p2->p[4] = D_01B00880;
    u.s20.u20.p[5] = s1 + 0x130;
    p2->p[2] = d5d0;
    p2->p[1] = D_01B007F8;
    func_01B0AAA8(p2);

    d818 = D_01B00818;
    u.s10.u10.p[3] = D_01B0F6FC;
    p->p[4] = D_01B0F6D0;
    p->w[5] = 1;
    u.s10.u10.p[0] = s1;
    p->p[1] = d818;
    u.s10.u10.p[2] = s1 + 0x160;
    func_01B0D330(p);

    u.s10.u10.p[0] = s1 + 0x2F0;
    p->p[1] = D_01B007F8;
    func_01B06D88(p);

    *(int128 *)(s1 + 0x310) = *(int128 *)(s1 + 0x120);

    u.s10.u10.p[0] = s1 + 0x320;
    p->p[1] = D_01B007F8;
    func_01B06D88(p);

    *(float *)(s1 + 0x348) = 1.0f;
    *(float *)(s1 + 0x340) = 1.0f;
    *(float *)(s1 + 0x344) = 1.0f;
    *(float *)(s1 + 0x34C) = 0.002f;

    u.s10.u10.p[0] = s1 + 0x350;
    p->p[1] = D_01B007F8;
    func_01B08DF0(p);

    *(unsigned long *)(s1 + 0x370) = 0;
    *(unsigned long *)(s1 + 0x378) = 0;

    u.s10.u10.p[1] = s1 + 0x350;
    u.s10.u10.p[0] = s1 + 0x380;
    func_01B09C10(p);

    u.s10.u10.p[0] = effect;
    p->p[2] = d5d0;
    *(unsigned long *)(s1 + 0x3A8) = 0;
    *(s32 *)(s1 + 0x3A0) = 0x2000;
    *(s32 *)(s1 + 0x3A4) = 0x1000;
    u.s10.u10.p[4] = s1 + 0x350;
    u.s10.u10.p[5] = s1 + 0x320;
    p->p[1] = D_01B007F8;
    u.s10.u10.p[3] = s1 + 0x2F0;
    func_01B0AAA8(p);

    func_002DD0B0(s1 + 0x550, D_01B00A80);

    fval = func_00110180(func_001B4E58(D_01B00428));

    u.s10.u10.p[0] = s1 + 0x500;
    u.s10.u10.p[1] = s1 + 0x2F0;
    u.s10.u10.f[3] = fval;
    u.s10.u10.p[2] = s1 + 0x550;
    p->f[4] = 0.63f;
    p->f[6] = 3.0f;
    u.s10.u10.p[7] = s1 + 0x824;
    u.s10.u10.w[5] = 0;
    func_01B082E0(p);

    *(float *)(s1 + 0x530) = 0.5f;
    *(float *)(s1 + 0x534) = 0.5f;

    res = func_002B49A0(D_01B00410, 4, 0);

    p->p[1] = d818;
    u.s10.u10.p[0] = s1 + 0x2C8;
    u.s10.u10.p[3] = res;
    u.s10.u10.p[2] = effect;
    func_01B0C360(p);

    u.s10.u10.p[2] = s1;
    u.s10.u10.p[0] = s1 + 0x2B0;
    p->p[1] = D_01B01F00;
    func_01B0E2E0(p);

    u.s10.u10.p[1] = s1 + 0x2B0;
    u.s10.u10.p[0] = D_01B007E0;
    func_01B0E6E8(p);

    p->p[2] = D_01B00B20;
    *(s16 *)(s1 + 0x560) = 0;

    de18 = D_01B00E18;
    d540 = D_01B00540;
    dde0 = de18 - 0x38;

    u.s10.u10.p[0] = de18;
    u.s10.u10.p[4] = D_01B00410;
    p->p[3] = d540;
    p->p[1] = D_01B007F8;
    u.s10.u10.w[5] = 0;
    func_01B0CAC0(p);

    u.s10.u10.p[0] = de18;
    u.s10.u10.w[1] = 0;
    func_01B0CA88(p);

    p->p[1] = D_01B007F8;
    u.s10.u10.p[2] = s1 + 0x160;
    p->p[3] = d540;
    u.s10.u10.p[4] = D_01B00410;
    p->w[5] = 2;
    u.s10.u10.p[0] = dde0;
    func_01B0CAC0(p);

    u.s10.u10.p[0] = dde0;
    u.s10.u10.w[1] = 0;
    func_01B0CA88(p);

    *(s32 *)(s1 + 0x820) = 0;
}
