/* PAL 0x01B01B78, container 09341. Effect state dispatcher. */
#include "common.h"

typedef struct {
    u8 pad00[0x18];
    u32 state; /* 0x18 */
    u8 pad1C[0x0C];
    s32 timer; /* 0x28 */
} OvlObj1B78;

typedef struct {
    void *w00;
    OvlObj1B78 *obj;
} OvlCtx1B78;

typedef struct {
    u8 pad00[0x20];
    float f20, f24, f28, f2C;
    float f30, f34, f38, f3C;
} ColorObj1B78;

typedef struct {
    u8 pad00[0x20];
    float f20, f24, f28, f2C;
} VecObj1B78;

typedef struct {
    u8 pad00[0x70];
    s32 w70;
} SubA60;

typedef struct {
    u8 pad00[0x44];
    u8 b44;
} SubB00;

extern u32 D_01B00578;
extern u8 D_01B00730[];
extern u8 D_01B00760[];
extern u8 D_01B00790[];
extern u8 D_01B009B8[];
extern u8 D_01B009D8[];
extern u32 D_01B009F4;
extern ColorObj1B78 D_01B00A00;
extern SubA60 D_01B00A60;
extern SubB00 D_01B00B00;
extern VecObj1B78 D_01B00B50[3];
extern u8 D_01B00BE0[3][0x150];
extern u8 D_01B00FD0[];
extern u8 D_01B010D0[];
extern u8 D_01B011D0[];
extern VecObj1B78 D_01B01210;
extern u8 D_01B01240[];
extern u8 D_01B01300[];
extern u8 D_01B0DEC0[];
extern u32 D_01B0DEEC;

extern void *func_002B49A0(u32, s32, s32);

extern void func_01B02580(void *);
extern void func_01B02878(void *);
extern void func_01B028B0(void *);
extern void func_01B02960(void *);
extern void func_01B029B8(void *);
extern void func_01B029E8(void *);
extern void func_01B02A28(void *);
extern void func_01B02A40(void *);
extern void func_01B03988(void *);
extern void func_01B03BE0(void *);
extern void func_01B04798(void *);
extern void func_01B04AE0(void *);
extern void func_01B04BC0(void *);
extern void func_01B04FB0(void *);
extern void func_01B05020(void *);
extern void func_01B050C0(void *);
extern void func_01B07DC0(void *);
extern void func_01B08290(void *);
extern void func_01B08D00(void *);
extern void func_01B099B8(void *);
extern void func_01B0B270(void *);
extern void func_01B0B2A8(void *);
extern void func_01B0BB18(void *);
extern void func_01B0CB70(void *);

void ovl_09341_1b78(OvlCtx1B78 *ctx)
{
    union {
        u32 w[12];
        float f[12];
        u8 b[48];
        struct {
            u32 pad0[4];
            u32 w1[7];
        } s1;
        struct {
            u32 pad0[8];
            u32 w2[2];
        } s2;
    } msg;
    void *m30;
    void *m34;
    void *m38;
    OvlObj1B78 *obj = ctx->obj;

again:
    switch (obj->state) {
    case 0: {
        u32 *p1;
        register SubA60 *pA60 __asm__("$18") = &D_01B00A60;
        register u8 *p9b8 __asm__("$21") = D_01B009B8;
        register s32 one __asm__("$19") = 1;
        register SubB00 *pB00 __asm__("$22");
        register u8 *p1240 __asm__("$17");
        register u8 *p1300 __asm__("$16");
        register void *a0p __asm__("$4");
        __asm__ volatile("" : "+r"(pA60), "+r"(p9b8), "+r"(one), "+r"(obj) : : "$23");
        pB00 = (SubB00 *)0x01B00000;
        __asm__ volatile("" : "+r"(pB00));
        p1240 = (u8 *)0x01B00000;
        __asm__ volatile("" : "+r"(p1240));
        p1300 = (u8 *)0x01B00000;
        __asm__ volatile("" : "+r"(p1300));
        p1240 += 0x1240;
        __asm__ volatile("" : "+r"(p1240));
        pB00 = (SubB00 *)((u32)pB00 + 0xB00);
        __asm__ volatile("" : "+r"(pB00));
        p1300 += 0x1300;
        __asm__ volatile("" : "+r"(p1300));
        msg.w[2] = 0x14;
        msg.w[0] = (u32)pA60;
        __asm__ volatile("" : : "m"(msg.w[0]));
        a0p = &msg;
        __asm__ volatile("" : "+r"(a0p));
        msg.w[1] = (u32)p9b8;
        msg.b[12] = one;
        func_01B05020(a0p);

        pA60->w70 = one;
        msg.w[0] = (u32)pA60;
        msg.w[1] = 0;
        func_01B04798(&msg);

        msg.w[0] = (u32)p1300;
        msg.w[1] = (u32)p9b8;
        msg.w[2] = (u32)pA60;
        func_01B02580(&msg);

        msg.w[0] = (u32)p1240;
        msg.w[1] = (u32)D_01B009D8;
        msg.w[2] = (u32)pA60;
        msg.w[3] = (u32)p1300;
        func_01B02A40(&msg);

        p1 = msg.s1.w1;
        msg.s1.w1[1] = D_01B009F4;
        p1[2] = 0x000F0000;
        p1[3] = 0x000BB800;
        p1[6] = one;
        msg.s1.w1[0] = (u32)p1240;
        p1[4] = one;
        msg.s1.w1[5] = 0;
        func_01B028B0(p1);

        {
            register u32 h __asm__("$3") = 0x01B00000;
            register s32 a1 __asm__("$5") = 2;
            register u32 ret __asm__("$2");
            register s32 k2 __asm__("$3");
            __asm__ volatile("" : "+r"(h));
            __asm__ volatile("" : "+r"(a1));
            ret = (u32)func_002B49A0(*(u32 *)(h + 0x578), a1, 6);
            k2 = 2;
            a0p = &msg;
            __asm__ volatile("" : "+r"(k2), "+r"(a0p), "+r"(ret));
            msg.w[1] = k2;
            __asm__ volatile("" : : "m"(msg.w[1]));
            msg.w[2] = ret;
            __asm__ volatile("" : : "m"(msg.w[2]));
            msg.w[0] = (u32)p1240;
            func_01B02960(a0p);
        }

        {
            register u32 h __asm__("$2") = 0x01B00000;
            register s32 a1 __asm__("$5") = 3;
            __asm__ volatile("" : "+r"(h));
            __asm__ volatile("" : "+r"(a1));
            msg.w[1] = (u32)func_002B49A0(*(u32 *)(h + 0x578), a1, 6);
        }
        msg.w[0] = (u32)p1240;
        func_01B029B8(&msg);

        m30 = p1240;
        func_01B02A28(&m30);

        msg.w[0] = (u32)&D_01B00A00;
        msg.w[1] = (u32)D_01B009D8;
        func_01B03988(&msg);

        msg.w[0] = (u32)pB00;
        msg.w[1] = (u32)p9b8;
        msg.w[2] = (u32)pA60;
        func_01B08290(&msg);

        {
            register u32 h __asm__("$2") = 0x01B00000;
            register u32 d578 __asm__("$3");
            register u32 h11d0 __asm__("$16");
            register u32 h790 __asm__("$2");
            __asm__ volatile("" : "+r"(h));
            msg.w[1] = (u32)p9b8;
            __asm__ volatile("" : : "m"(msg.w[1]));
            d578 = *(u32 *)(h + 0x578);
            __asm__ volatile("" : "+r"(d578));
            h11d0 = 0x01B00000;
            __asm__ volatile("" : "+r"(h11d0));
            h790 = 0x01B00000;
            __asm__ volatile("" : "+r"(h790));
            msg.w[3] = (u32)pB00;
            __asm__ volatile("" : : "m"(msg.w[3]));
            h790 += 0x790;
            __asm__ volatile("" : "+r"(h790));
            msg.w[4] = d578;
            __asm__ volatile("" : : "m"(msg.w[4]));
            msg.w[2] = h790;
            __asm__ volatile("" : : "m"(msg.w[2]));
            h11d0 += 0x11D0;
            __asm__ volatile("" : "+r"(h11d0));
            pB00->b44 = 0;
            __asm__ volatile("" : : "m"(pB00->b44));
            a0p = &msg;
            __asm__ volatile("" : "+r"(a0p));
            msg.w[0] = h11d0;
            __asm__ volatile("" : : "m"(msg.w[0]));
            msg.w[5] = 0;
            func_01B0B2A8(a0p);

            msg.w[0] = h11d0;
            msg.w[1] = 0;
            func_01B0B270(&msg);
        }

        {
            register u32 st10 __asm__("$3") = 10;
            __asm__("" : "+r"(st10));
            obj->state = st10;
        }
        goto again;
    }

    case 10: {
        register float f255 __asm__("$f0");
        register float fz __asm__("$f1");
        register float f128 __asm__("$f3");
        register float f05 __asm__("$f2");
        register ColorObj1B78 *pa00 __asm__("$2");
        register s32 k1 __asm__("$3");
        register void *a0p __asm__("$4");
        msg.w[0] = (u32)&D_01B00A60;
        msg.w[1] = 0x10751051;
        func_01B04BC0(&msg);

        f255 = 255.0f;
        __asm__ volatile("" : "+f"(f255));
        pa00 = (ColorObj1B78 *)0x01B00000;
        __asm__ volatile("" : "+r"(pa00));
        fz = 0.0f;
        __asm__ volatile("" : "+f"(fz));
        pa00 = (ColorObj1B78 *)((u32)pa00 + 0xA00);
        __asm__ volatile("" : "+r"(pa00));
        f128 = 128.0f;
        __asm__ volatile("" : "+f"(f128));
        k1 = 1;
        __asm__ volatile("" : "+r"(k1));
        f05 = 0.05f;
        __asm__ volatile("" : "+f"(f05));
        a0p = &msg;
        __asm__ volatile("" : "+r"(a0p));
        pa00->f20 = f255;
        __asm__ volatile("" : : "m"(pa00->f20));
        pa00->f30 = fz;
        __asm__ volatile("" : : "m"(pa00->f30));
        pa00->f3C = f128;
        __asm__ volatile("" : : "m"(pa00->f3C));
        msg.w[0] = (u32)pa00;
        __asm__ volatile("" : : "m"(msg.w[0]));
        msg.f[1] = f05;
        __asm__ volatile("" : : "m"(msg.f[1]));
        msg.w[2] = k1;
        __asm__ volatile("" : : "m"(msg.w[2]));
        pa00->f28 = f255;
        __asm__ volatile("" : : "m"(pa00->f28));
        pa00->f24 = f255;
        __asm__ volatile("" : : "m"(pa00->f24));
        pa00->f2C = f128;
        __asm__ volatile("" : : "m"(pa00->f2C));
        pa00->f38 = fz;
        __asm__ volatile("" : : "m"(pa00->f38));
        pa00->f34 = fz;
        func_01B03BE0(a0p);

        obj->state++;
        break;
    }

    case 11:
        msg.w[0] = (u32)&D_01B00A60;
        func_01B04AE0(&msg);
        if (msg.w[1] != 0) {
            register u32 v0 __asm__("$2") = 0x10750000;
            register u32 *a0p __asm__("$4");
            __asm__ volatile("" : "+r"(v0));
            a0p = msg.s1.w1;
            __asm__ volatile("" : "+r"(a0p));
            v0 |= 0x1053;
            __asm__ volatile("" : "+r"(v0));
            msg.s1.w1[0] = (u32)&D_01B00A60;
            __asm__ volatile("" : : "m"(msg.s1.w1[0]));
            a0p[1] = v0;
            func_01B04BC0(a0p);
            obj->state = 20;
            obj->timer = 0;
            goto again;
        }
        break;

    case 20: {
        register u32 *p1 __asm__("$16");
        register VecObj1B78 *p1210 __asm__("$21");
        register u8 *p9b8 __asm__("$19");
        register u8 *pS2 __asm__("$18");
        register VecObj1B78 *pBB0 __asm__("$17");
        register u8 *pBE0 __asm__("$22");
        register u8 *pE80 __asm__("$23");
        register SubB00 *pB00 __asm__("$20");
        register float f1 __asm__("$f20");
        register void *a0p __asm__("$4");
        if (obj->timer < 20) {
            break;
        }
        p1210 = (VecObj1B78 *)0x01B00000;
        __asm__ volatile("" : "+r"(p1210));
        p9b8 = (u8 *)0x01B00000;
        __asm__ volatile("" : "+r"(p9b8));
        p1210 = (VecObj1B78 *)((u32)p1210 + 0x1210);
        __asm__ volatile("" : "+r"(p1210));
        p1 = msg.s1.w1;
        __asm__ volatile("" : "+r"(p1));
        p9b8 += 0x9B8;
        __asm__ volatile("" : "+r"(p9b8));
        msg.s1.w1[0] = (u32)p1210;
        __asm__ volatile("" : : "m"(msg.s1.w1[0]));
        pS2 = (u8 *)0x01B00000;
        __asm__ volatile("" : "+r"(pS2));
        pBB0 = (VecObj1B78 *)0x01B00000;
        __asm__ volatile("" : "+r"(pBB0));
        pBE0 = (u8 *)0x01B00000;
        __asm__ volatile("" : "+r"(pBE0));
        pB00 = (SubB00 *)0x01B00000;
        __asm__ volatile("" : "+r"(pB00));
        pBB0 = (VecObj1B78 *)((u32)pBB0 + 0xBB0);
        __asm__ volatile("" : "+r"(pBB0));
        pBE0 += 0xBE0;
        __asm__ volatile("" : "+r"(pBE0));
        pS2 += 0xA60;
        __asm__ volatile("" : "+r"(pS2));
        pB00 = (SubB00 *)((u32)pB00 + 0xB00);
        __asm__ volatile("" : "+r"(pB00));
        p1[1] = (u32)p9b8;
        __asm__ volatile("" : : "m"(p1[1]));
        func_01B08D00(p1);
        __asm__ volatile("");

        pE80 = pBE0 + 0x2A0;
        __asm__("" : "+r"(pE80), "+r"(pS2));
        {
            register float *pf20 __asm__("$2") = &p1210->f20;
            __asm__ volatile("" : "+r"(pf20));
            msg.s1.w1[0] = (u32)pS2;
            __asm__ volatile("" : : "m"(msg.s1.w1[0]));
            msg.s1.w1[1] = (u32)pf20;
            __asm__ volatile("" : : "m"(msg.s1.w1[1]));
            func_01B04FB0(p1);
        }
        __asm__ volatile("");

        f1 = 1.0f;
        __asm__ volatile("" : "+f"(f1));
        {
            register u32 h790 __asm__("$2") = 0x01B00000;
            register u32 h730 __asm__("$3");
            __asm__ volatile("" : "+r"(h790));
            msg.s1.w1[3] = (u32)pB00;
            __asm__ volatile("" : : "m"(msg.s1.w1[3]));
            msg.s1.w1[0] = (u32)pE80;
            __asm__ volatile("" : : "m"(msg.s1.w1[0]));
            h790 += 0x790;
            __asm__ volatile("" : "+r"(h790));
            p1[2] = h790;
            __asm__ volatile("" : : "m"(p1[2]));
            h730 = 0x01B00000;
            __asm__ volatile("" : "+r"(h730));
            msg.s1.w1[4] = (u32)p1210;
            __asm__ volatile("" : : "m"(msg.s1.w1[4]));
            h730 += 0x730;
            __asm__ volatile("" : "+r"(h730));
            a0p = p1;
            __asm__ volatile("" : "+r"(a0p));
            p1[5] = h730;
            __asm__ volatile("" : : "m"(p1[5]));
            p1[1] = (u32)p9b8;
            func_01B099B8(a0p);
        }

        pS2 = (u8 *)(pBB0 - 2);
        __asm__ volatile("" : "+r"(pS2));
        msg.s1.w1[0] = (u32)pBB0;
        p1[1] = (u32)p9b8;
        func_01B07DC0(p1);
        pBB0->f20 = 0.0f;
        pBB0->f24 = -10.0f;
        pBB0->f28 = -10.0f;
        pBB0->f2C = f1;

        msg.s1.w1[0] = (u32)pS2;
        p1[1] = (u32)p9b8;
        func_01B07DC0(p1);
        {
            register float f2 __asm__("$f0") = 2.0f;
            register u32 h760 __asm__("$2");
            __asm__ volatile("" : "+f"(f2));
            h760 = 0x01B00000;
            __asm__ volatile("" : "+r"(h760));
            ((VecObj1B78 *)pS2)->f28 = f1;
            __asm__ volatile("" : : "m"(((VecObj1B78 *)pS2)->f28));
            h760 += 0x760;
            __asm__ volatile("" : "+r"(h760));
            ((VecObj1B78 *)pS2)->f2C = f2;
            __asm__ volatile("" : : "m"(((VecObj1B78 *)pS2)->f2C));
            a0p = p1;
            __asm__ volatile("" : "+r"(a0p));
            p1[1] = (u32)p9b8;
            __asm__ volatile("" : : "m"(p1[1]));
            msg.s1.w1[2] = (u32)pE80;
            msg.s1.w1[3] = (u32)pBB0;
            p1[4] = h760;
            msg.s1.w1[5] = (u32)pS2;
            ((VecObj1B78 *)pS2)->f24 = f1;
            ((VecObj1B78 *)pS2)->f20 = f1;
            msg.s1.w1[0] = (u32)pBE0;
            func_01B099B8(a0p);
        }

        {
            register u32 h1 __asm__("$3") = 0x01B10000;
            register u32 h2 __asm__("$2") = 0x01B00000;
            register u32 deec __asm__("$6");
            register u32 h3 __asm__("$3");
            register u32 h4 __asm__("$5");
            __asm__ volatile("" : "+r"(h1));
            __asm__ volatile("" : "+r"(h2));
            deec = *(u32 *)(h1 - 0x2114);
            __asm__ volatile("" : "+r"(deec));
            h2 += 0x9D8;
            __asm__ volatile("" : "+r"(h2));
            h3 = 0x01B00000;
            __asm__ volatile("" : "+r"(h3));
            h4 = 0x01B10000;
            __asm__ volatile("" : "+r"(h4));
            h3 += 0xFD0;
            __asm__ volatile("" : "+r"(h3));
            h4 -= 0x2140;
            __asm__ volatile("" : "+r"(h4));
            msg.s1.w1[0] = h3;
            __asm__ volatile("" : : "m"(msg.s1.w1[0]));
            a0p = p1;
            __asm__ volatile("" : "+r"(a0p));
            p1[1] = h2;
            __asm__ volatile("" : : "m"(p1[1]));
            msg.s1.w1[2] = (u32)pBE0;
            __asm__ volatile("" : : "m"(msg.s1.w1[2]));
            msg.s1.w1[3] = deec;
            __asm__ volatile("" : : "m"(msg.s1.w1[3]));
            p1[4] = h4;
            __asm__ volatile("" : : "m"(p1[4]));
            msg.s1.w1[5] = 0;
            func_01B0BB18(a0p);
        }

        {
            register u32 h1240 __asm__("$2") = 0x01B00000;
            register float f100 __asm__("$f2");
            register float f200 __asm__("$f3");
            register float fm2000 __asm__("$f1");
            register float fm4 __asm__("$f0");
            __asm__ volatile("" : "+r"(h1240));
            f100 = 100.0f;
            __asm__ volatile("" : "+f"(f100));
            f200 = 200.0f;
            __asm__ volatile("" : "+f"(f200));
            h1240 += 0x1240;
            __asm__ volatile("" : "+r"(h1240));
            fm2000 = -2000.0f;
            __asm__ volatile("" : "+f"(fm2000));
            a0p = p1;
            __asm__ volatile("" : "+r"(a0p));
            fm4 = -4.0f;
            __asm__ volatile("" : "+f"(fm4));
            msg.s1.w1[0] = h1240;
            __asm__ volatile("" : : "m"(msg.s1.w1[0]));
            ((float *)p1)[1] = f100;
            __asm__ volatile("" : : "m"(((float *)p1)[1]));
            ((float *)p1)[2] = f200;
            __asm__ volatile("" : : "m"(((float *)p1)[2]));
            ((float *)p1)[3] = fm2000;
            __asm__ volatile("" : : "m"(((float *)p1)[3]));
            ((float *)p1)[4] = fm4;
            func_01B02878(a0p);
        }

        obj->timer = 0;
        obj->state++;
        break;
    }

    case 21: {
        register u32 *p1 __asm__("$16");
        register VecObj1B78 *pBB0 __asm__("$19");
        register VecObj1B78 *pB80 __asm__("$17");
        register u8 *p9b8 __asm__("$18");
        register u8 *pD30 __asm__("$20");
        register u8 *pE80 __asm__("$22");
        register u8 *p10D0 __asm__("$21");
        register void *a0p __asm__("$4");
        if (obj->timer < 125) {
            break;
        }
        pBB0 = (VecObj1B78 *)0x01B00000;
        __asm__ volatile("" : "+r"(pBB0));
        p9b8 = (u8 *)0x01B00000;
        __asm__ volatile("" : "+r"(p9b8));
        pBB0 = (VecObj1B78 *)((u32)pBB0 + 0xBB0);
        __asm__ volatile("" : "+r"(pBB0));
        p1 = msg.s1.w1;
        __asm__ volatile("" : "+r"(p1));
        pB80 = pBB0 - 1;
        __asm__ volatile("" : "+r"(pB80));
        p9b8 += 0x9B8;
        __asm__ volatile("" : "+r"(p9b8));
        msg.s1.w1[0] = (u32)pB80;
        __asm__ volatile("" : : "m"(msg.s1.w1[0]));
        pD30 = D_01B00BE0[1];
        p10D0 = D_01B010D0;
        __asm__ volatile("" : "+r"(pD30), "+r"(p10D0));
        a0p = p1;
        __asm__ volatile("" : "+r"(a0p));
        p1[1] = (u32)p9b8;
        __asm__ volatile("" : : "m"(p1[1]));
        func_01B07DC0(a0p);
        pE80 = pD30 + 0x150;
        __asm__ volatile("" : "+r"(pE80));
        {
            register float f1_21 __asm__("$f0") = 1.0f;
            register u32 h760 __asm__("$2");
            register float f325 __asm__("$f1");
            __asm__ volatile("" : "+f"(f1_21));
            h760 = 0x01B00000;
            __asm__ volatile("" : "+r"(h760));
            f325 = 0.325f;
            __asm__ volatile("" : "+f"(f325));
            h760 += 0x760;
            __asm__ volatile("" : "+r"(h760));
            pB80->f28 = f1_21;
            __asm__ volatile("" : : "m"(pB80->f28));
            a0p = p1;
            __asm__ volatile("" : "+r"(a0p));
            pB80->f2C = f325;
            __asm__ volatile("" : : "m"(pB80->f2C));
            p1[1] = (u32)p9b8;
            __asm__ volatile("" : : "m"(p1[1]));
            msg.s1.w1[2] = (u32)pE80;
            msg.s1.w1[3] = (u32)pBB0;
            p1[4] = h760;
            msg.s1.w1[5] = (u32)pB80;
            pB80->f24 = f1_21;
            pB80->f20 = f1_21;
            msg.s1.w1[0] = (u32)pD30;
            func_01B099B8(a0p);
        }

        {
            register u32 h1 __asm__("$3") = 0x01B10000;
            register u32 h2 __asm__("$2") = 0x01B00000;
            register u32 deec __asm__("$6");
            register u32 h4 __asm__("$5");
            register s32 k1 __asm__("$3");
            __asm__ volatile("" : "+r"(h1), "+r"(h2));
            deec = *(u32 *)(h1 - 0x2114);
            h2 += 0x9D8;
            __asm__ volatile("" : "+r"(deec), "+r"(h2));
            msg.s1.w1[0] = (u32)p10D0;
            __asm__ volatile("" : : "m"(msg.s1.w1[0]));
            h4 = 0x01B10000;
            __asm__ volatile("" : "+r"(h4));
            p1[1] = h2;
            __asm__ volatile("" : : "m"(p1[1]));
            h4 -= 0x2140;
            __asm__ volatile("" : "+r"(h4));
            msg.s1.w1[2] = (u32)pD30;
            __asm__ volatile("" : : "m"(msg.s1.w1[2]));
            k1 = 1;
            __asm__ volatile("" : "+r"(k1));
            msg.s1.w1[3] = deec;
            __asm__ volatile("" : : "m"(msg.s1.w1[3]));
            a0p = p1;
            __asm__ volatile("" : "+r"(a0p));
            p1[4] = h4;
            __asm__ volatile("" : : "m"(p1[4]));
            p1[5] = k1;
            func_01B0BB18(a0p);
        }

        msg.s1.w1[0] = (u32)D_01B01240;
        p1[1] = 0x78;
        p1[2] = 0x10;
        func_01B029E8(p1);

        obj->state++;
        break;
    }

    case 22: {
        u32 *p1 = msg.s1.w1;
        msg.s1.w1[0] = (u32)&D_01B00A60;
        func_01B04AE0(p1);
        if (msg.s1.w1[1] != 0) {
            register u32 v0 __asm__("$2") = 0x10750000;
            register u32 *a0p __asm__("$4");
            __asm__ volatile("" : "+r"(v0));
            a0p = msg.s2.w2;
            __asm__ volatile("" : "+r"(a0p));
            v0 |= 0x1054;
            __asm__ volatile("" : "+r"(v0));
            msg.s2.w2[0] = (u32)&D_01B00A60;
            __asm__ volatile("" : : "m"(msg.s2.w2[0]));
            a0p[1] = v0;
            func_01B04BC0(a0p);
            obj->state++;
        }
        break;
    }

    case 23:
        if (obj->timer >= 210) {
            obj->state = 10000;
            goto again;
        }
        break;

    case 10000:
        m34 = &D_01B00A60;
        func_01B050C0(&m34);
        m38 = ctx->w00;
        func_01B0CB70(&m38);
        break;
    }

    obj->timer++;
}
