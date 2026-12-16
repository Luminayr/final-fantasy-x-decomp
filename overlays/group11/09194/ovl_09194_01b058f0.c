/* WIP for PAL overlay 09194 at 0x01B058F0. */
#include "common.h"

typedef struct {
    void *p0;
    void *p4;
    float f8;
    float fC;
} Msg58F0;

typedef struct {
    void *p0;
    void *p4;
} Msg2_58F0;

typedef struct {
    u8 pad00[0x20];
    float pos[4]; /* 0x20 */
    u8 pad30[0x12C];
    void *p15C; /* 0x15C */
    u8 pad160[0x40];
    float f1A0; /* 0x1A0 */
    float f1A4; /* 0x1A4 */
    u8 pad1A8[0x34];
    float f1DC; /* 0x1DC */
    u8 pad1E0[0x20];
    s32 w200; /* 0x200 */
    s32 w204; /* 0x204 */
    u8 pad208[0x30];
    float f238; /* 0x238 */
    u8 pad23C[0x04];
    void *p240; /* 0x240 */
    u8 pad244[0x1C];
    void *p260; /* 0x260 */
    u8 b264;    /* 0x264 */
} CamObj58F0;

typedef struct {
    u8 pad00[0x20];
    float pos[4]; /* 0x20 */
} PosObj58F0;

typedef struct {
    u8 pad00[0x30];
    float f30;
    float f34;
    float f38;
    u8 pad3C[0x24];
    float f60;
    float f64;
    float f68;
    float f6C;
} FogObj58F0;

typedef struct {
    u8 pad00[0x1C];
    u8 b1C;
    u8 pad1D[3];
    float f20;
} FadeObj58F0;

extern u8 D_01B00000[];
extern float D_01B00670[];
extern void *D_01B00680;
extern float D_01B00688;
extern u8 D_01B00690;
extern u8 D_01B00830[];
extern u8 D_01B00A98[];
extern u8 D_01B00B00[];
extern u8 D_01B00B60[];
extern u8 D_01B00B80[];
extern u8 D_01B00C00[];
extern u8 D_01B00CD0[];
extern PosObj58F0 D_01B00CE0;
extern CamObj58F0 D_01B00D10;
extern u8 D_01B00FC0[];
extern u8 D_01B00FD0[];
extern u8 D_01B00FE0[];
extern void *D_01B00FF0;
extern s32 D_01B011E0;
extern s32 D_01B011E4;
extern float D_01B0121C;
extern FogObj58F0 D_01B01220;
extern u8 D_01B012E0[];
extern FadeObj58F0 D_01B01550;
extern s32 D_01B01574;
extern s32 D_01B01578;
extern s32 D_01B0157C;
extern float D_01B01580;
extern float D_01B01590;
extern float D_01B01594;
extern float D_01B01598;
extern float D_01B0159C;
extern float D_01B015A0;
extern float D_01B015B0[4];

extern void func_00110830(void *, void *);
extern void func_001A8128(void *, float);
extern void func_001A81E8(void *, float);
extern void func_001AAC18(float, float);
extern float func_001ACED8(void);
extern s32 func_001AF358(void);
extern float func_001B5400(s32);
extern int func_001B6FB8(int);
extern int func_001CE050(int id, int b);
extern s32 func_001CE940(void *);
extern void func_002DCE08(void *, void *, void *);
extern void func_002DCEC8(void *, void *);
extern void func_002DD020(void *, void *, void *);
extern void func_002DD068(void *, void *, float);
extern void func_002DD0B0(void *, void *);

extern void func_01B07E50(void *);
extern void func_01B08390(void *);
extern void func_01B08538(void *);
extern void func_01B0BF88(void *);
extern void func_01B0C420(void *);
extern void func_01B0C6C0(void *);
extern void func_01B0F7C0(void *);
extern void func_01B0F8A0(void *);
extern void func_01B10348(void *);
extern void func_01B16770(void *);

void func_01B058F0(void **arg0)
{
    union {
        float v[4];
        void *m[2];
    } u00;
    union {
        float v[4];
        Msg58F0 m;
    } u10;
    union {
        Msg2_58F0 m2;
        Msg58F0 m4;
    } u20;
    void *m30[1];
    void *m34[1];
    void *m38[1];
    void *m3C[1];
    void *m40[1];
    void *m44[1];
    void *m48[1];

    D_01B01580 += 1.0f / 30.0f;

retry:
    switch (D_01B01574) {
    case 0:
        u00.m[0] = &D_01B00D10;
        u00.m[1] = D_01B00A98;
        func_01B08390(u00.m);
        func_001A81E8(D_01B00D10.p260, 600.0f);
        func_00110830(D_01B00FF0, D_01B00B80);
        func_001CE050((int)D_01B00680, 0xB9);
        D_01B01574++;
        /* fallthrough */
    case 1: {
        float invScale = 1.0f / D_01B0121C;
        D_01B00D10.p240 = D_01B00B00;
        D_01B00D10.b264 |= 1;
        u00.v[0] = invScale * 40000.0f;
        u00.v[1] = 0.0f;
        u00.v[2] = invScale * -50000.0f;
        u00.v[3] = 1.0f;
        func_002DCE08(D_01B00D10.pos, D_01B00C00, u00.v);
        D_01B00D10.pos[1] = func_001B5400((s32)D_01B00680) - 8.0f;
        if (func_001AF358() == 0x00D40000) {
            D_01B00D10.pos[1] -= 20.0f;
        }
        {
            u8 *p12e0 = D_01B012E0;
            u10.v[0] = invScale * 20000.0f;
            u10.v[1] = 0.0f;
            u10.v[2] = invScale * -25000.0f;
            u10.v[3] = 1.0f;
            func_002DCE08(u10.v, D_01B00C00, u10.v);
            if (func_001CE940(D_01B00680) == 0xFF) {
                u10.v[1] = func_001B5400(1);
            } else {
                u10.v[1] = func_001B5400(func_001CE940(D_01B00680));
            }
            {
                Msg2_58F0 *p = &u20.m2;
                u20.m2.p0 = p12e0;
                p->p4 = u10.v;
                func_01B0C420(p);
            }
            m30[0] = p12e0;
            func_01B0BF88(m30);
        }
        D_01B01574++;
        break;
    }
    case 2:
        D_01B00D10.pos[0] += 0.1f;
        if (D_01B01580 >= 1.3f) {
            D_01B01574 = 3;
        }
        break;
    case 3: {
        float invScale;
        {
            Msg58F0 *p = &u10.m;
            float half = 0.5f;
            register FogObj58F0 *fog __asm__("$2") = &D_01B01220; /* DEBT(REG): pin to match ee-gcc register allocation */
            register float denom __asm__("$f1") = D_01B0121C; /* DEBT(REG): pin to match ee-gcc register allocation */
            float angle = 0.02f;
            fog->f30 = half;
            invScale = 1.0f / denom;
            u10.m.p0 = fog;
            p->f8 = angle;
            fog->f68 = half;
            fog->f64 = half;
            fog->f60 = half;
            fog->f38 = half;
            fog->f34 = half;
            fog->f6C = half;
            u10.m.p4 = 0;
            func_01B0F7C0(p);
        }
        {
            float prod = invScale * -90000.0f;
            CamObj58F0 *cam = &D_01B00D10;
            register unsigned int flags __asm__("$6") = cam->b264; /* DEBT(REG): pin to match ee-gcc register allocation */
            register u32 hv1 __asm__("$3") = 0x01B00000; /* DEBT(REG): pin to match ee-gcc register allocation */
            float offset = -12.0f;
            float height;
            register u32 ha1 __asm__("$5"); /* DEBT(REG): pin to match ee-gcc register allocation */
            int state;
            register u8 *resource __asm__("$5"); /* DEBT(REG): pin to match ee-gcc register allocation */
            int w200;
            register int w204 __asm__("$8"); /* DEBT(REG): pin to match ee-gcc register allocation */
            u8 *p12e0;
            Msg2_58F0 *p;
            register u32 ht1 __asm__("$9"); /* DEBT(REG): pin to match ee-gcc register allocation */
            void *a0p;
            __asm__ volatile("" : "+f"(prod), "+f"(offset), "+r"(hv1), "+r"(flags)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            height = *(float *)(hv1 + 0x0670);
            ha1 = 0x01B00000;
            state = D_01B01574;
            __asm__ volatile("" : "+f"(height), "+r"(ha1), "+r"(state)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            flags &= 0xfc;
            resource = (u8 *)(ha1 + 0x0B60);
            w200 = 0x1c78;
            __asm__ volatile("" : "+r"(w200)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            w204 = 0x400;
            {
                register u32 hs1 __asm__("$17") = 0x01B00000; /* DEBT(REG): pin to match ee-gcc register allocation */
                __asm__ volatile("" : "+r"(hs1)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                cam->b264 = flags;
                p12e0 = (u8 *)(hs1 + 0x12E0);
            }
            cam->w200 = w200;
            __asm__ volatile("" : : "m"(cam->w200)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            p = &u20.m2;
            cam->w204 = w204;
            __asm__ volatile("" : : "m"(cam->w204)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            state++;
            cam->f1DC = height;
            ht1 = 0x01B00000;
            __asm__ volatile("" : "+r"(ht1)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            cam->p15C = resource;
            a0p = p;
            cam->f1A4 = offset;
            cam->f238 = prod;
            __asm__ volatile("" : "+r"(a0p) : "m"(cam->f1A4), "m"(cam->f238)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            u20.m2.p0 = p12e0;
            *(s32 *)(ht1 + 0x1578) = 0;
            D_01B01574 = state;
            p->p4 = &u10.m;
            func_01B0C6C0(a0p);
            u20.m2.p0 = p12e0;
            p->p4 = &u10.m;
            func_01B0C420(p);
        }
        /* fallthrough */
    }
    case 4:
        D_01B00D10.f1DC -= 0.0015f;
        D_01B00D10.f1A0 -= 0.09f;
        D_01B00D10.w200 -= 0x82;
        D_01B00D10.w204 -= 0x64;
        if (D_01B01580 >= 4.5f) {
            D_01B01574++;
            D_01B01550.b1C = 0x40;
            D_01B01550.f20 = 0.9f;
        }
        break;
    case 5: {
        s32 cnt = D_01B01578;
        D_01B01578 = cnt + 1;
        D_01B00D10.f1DC = D_01B00670[0] + D_01B00670[1] * (float)cnt;
        D_01B00D10.w200 -= 0x64;
        D_01B00D10.w204 -= 0x64;
        if (cnt < 12) {
            break;
        }
        if (D_01B011E0 == 1) {
            D_01B01574 = 100;
            goto retry;
        }
        func_002DCEC8(u10.v, D_01B00FC0);
        {
            Msg2_58F0 *p = &u20.m2;
            u20.m2.p0 = &D_01B00CE0;
            p->p4 = D_01B00A98;
            func_01B10348(p);
        }
        func_002DD0B0(D_01B00CE0.pos, D_01B00FD0);
        D_01B00CE0.pos[1] = D_01B00688;
        func_001A81E8(D_01B00D10.p260, 600.0f);
        D_01B00D10.b264 |= 1;
        D_01B00D10.p15C = D_01B00830;
        D_01B00D10.f1DC = 1.0f;
        D_01B00D10.p240 = &D_01B00CE0;
        func_002DD0B0(D_01B00D10.pos, D_01B00FD0);
        D_01B00D10.pos[0] -= u10.v[0] * 90.0f;
        D_01B00D10.pos[2] -= u10.v[2] * 90.0f;
        D_01B00D10.pos[1] = D_01B00688 - 15.0f;
        {
            s32 area = func_001AF358();
            if (area != 0x02470000) {
                if (area == 0x024A0000) {
                    D_01B00D10.pos[0] -= u10.v[0] * 30.0f;
                    D_01B00D10.pos[2] -= u10.v[2] * 30.0f;
                    D_01B00D10.pos[1] -= 100.0f;
                }
            } else {
                D_01B00D10.pos[0] -= u10.v[0] * 60.0f;
                D_01B00D10.pos[2] -= u10.v[2] * 60.0f;
                D_01B00D10.pos[1] -= 200.0f;
            }
        }
        if (D_01B011E0 == 2) {
            D_01B00D10.pos[1] -= 20.0f;
        }
        func_002DCEC8(D_01B015B0, D_01B00FE0);
        func_002DD068(D_01B015B0, D_01B015B0, 20.0f);
        D_01B01590 = 0.31415927f;
        D_01B01594 = 1.0f;
        D_01B01598 = 30.0f;
        D_01B0159C = 0.5f;
        D_01B015A0 = 0.5f;
        D_01B01574++;
        break;
    }
    case 6:
        D_01B00CE0.pos[0] += D_01B015B0[0];
        D_01B00CE0.pos[2] += D_01B015B0[2];
        D_01B01550.b1C = 0;
        D_01B01550.f20 = 1.0f;
        func_002DD068(D_01B015B0, D_01B015B0, 0.75f);
        func_001A8128(D_01B00D10.p260, 0.31415927f - D_01B01590);
        D_01B01590 *= 0.9f;
        if (D_01B01580 >= 6.3f) {
            if (D_01B0157C != 0) {
                Msg58F0 *p = &u10.m;
                u10.m.p0 = &D_01B01220;
                p->f8 = 0.02f;
                p->fC = 1.0f;
                D_01B01220.f68 = 1.0f;
                D_01B01220.f64 = 1.0f;
                D_01B01220.f60 = 1.0f;
                D_01B01220.f38 = 1.0f;
                D_01B01220.f34 = 1.0f;
                D_01B01220.f30 = 1.0f;
                D_01B01220.f6C = 1.0f;
                u10.m.p4 = 0;
                func_01B0F8A0(p);
                D_01B0157C = 0;
            }
            D_01B01550.b1C = (u8)(s32)((D_01B015A0 + D_01B0159C) * 120.0f);
            func_001AAC18(0.0f, (func_001ACED8() - 1.49f) * D_01B01598);
            D_01B01598 *= 0.9f;
            D_01B0159C *= 0.9f;
        }
        if (D_01B01580 >= 6.7f) {
            D_01B00CE0.pos[1] -= D_01B01594;
            D_01B01594 *= 0.9f;
        }
        if (D_01B01580 >= 7.5f) {
            D_01B015A0 *= 0.78f;
        }
        if (D_01B01580 >= 8.0f) {
            m34[0] = &D_01B00D10;
            func_01B08538(m34);
            m38[0] = &D_01B01550;
            func_01B07E50(m38);
            m3C[0] = arg0[0];
            func_01B16770(m3C);
        }
        break;
    case 100: {
        float dist;
        float pushDist;
        float sideDist;
        float height;
        float speed;
        func_002DCEC8(u10.v, D_01B00FC0);
        {
            Msg2_58F0 *p = &u20.m2;
            p->p4 = D_01B00A98;
            u20.m2.p0 = &D_01B00CE0;
            func_01B10348(p);
        }
        func_002DD0B0(D_01B00CE0.pos, D_01B00CD0);
        func_001A81E8(D_01B00D10.p260, 800.0f);
        D_01B00D10.b264 |= 1;
        D_01B00D10.p15C = D_01B00830;
        D_01B00D10.f1DC = 1.0f;
        D_01B00D10.p240 = &D_01B00CE0;
        switch (D_01B011E4) {
        case 0x1089:
            speed = -5.0f;
            dist = -150.0f;
            height = 40.0f;
            pushDist = -80.0f;
            sideDist = 100.0f;
            break;
        case 0x1088:
            speed = 5.0f;
            dist = -170.0f;
            height = 40.0f;
            pushDist = 80.0f;
            sideDist = -100.0f;
            break;
        case 0x108C:
            speed = 5.0f;
            dist = -300.0f;
            height = 40.0f;
            pushDist = 80.0f;
            sideDist = -100.0f;
            break;
        default:
            switch (func_001B6FB8(D_01B00690)) {
            case 0:
                speed = 4.0f;
                dist = -600.0f;
                height = 40.0f;
                pushDist = 100.0f;
                sideDist = 130.0f;
                break;
            case 2:
                speed = 4.0f;
                dist = -600.0f;
                height = -50.0f;
                pushDist = 100.0f;
                sideDist = 130.0f;
                break;
            default:
                pushDist = 80.0f;
                speed = 4.0f;
                dist = -600.0f;
                sideDist = -50.0f;
                height = 80.0f;
                break;
            }
            break;
        }

        func_002DD0B0(D_01B00D10.pos, D_01B00CD0);
        D_01B00D10.pos[0] += u10.v[0] * dist;
        D_01B00D10.pos[2] += u10.v[2] * dist;
        D_01B00D10.pos[1] -= height;
        func_002DCEC8(u10.v, D_01B00FC0);
        {
            float vx = u10.v[0];
            float vz = u10.v[2];
            u10.v[0] = vz;
            u10.v[1] = 0.0f;
            u10.v[2] = -vx;
            u10.v[3] = 0.0f;
        }
        func_002DD068(u10.v, u10.v, sideDist);
        func_002DD020(D_01B00D10.pos, D_01B00D10.pos, u10.v);
        func_002DCEC8(D_01B015B0, D_01B00FE0);
        D_01B00CE0.pos[0] += D_01B015B0[0] * pushDist;
        D_01B00CE0.pos[2] += D_01B015B0[2] * pushDist;
        func_002DD068(D_01B015B0, D_01B015B0, speed);
        func_001A8128(D_01B00D10.p260, 0.23561947f);
        D_01B01594 = 1.0f;
        D_01B01598 = 60.0f;
        D_01B0159C = 0.5f;
        D_01B015A0 = 0.5f;
        D_01B01574++;
        /* fallthrough */
    }
    case 101:
        D_01B00CE0.pos[0] -= D_01B015B0[0];
        D_01B00CE0.pos[2] -= D_01B015B0[2];
        D_01B01550.b1C = 0;
        D_01B01550.f20 = 1.0f;
        func_002DD068(D_01B015B0, D_01B015B0, 0.95f);
        if (D_01B01580 >= 6.3f) {
            if (D_01B0157C != 0) {
                Msg58F0 *p = &u20.m4;
                u20.m4.p0 = &D_01B01220;
                p->f8 = 0.02f;
                p->fC = 1.0f;
                D_01B01220.f68 = 1.0f;
                D_01B01220.f64 = 1.0f;
                D_01B01220.f60 = 1.0f;
                D_01B01220.f38 = 1.0f;
                D_01B01220.f34 = 1.0f;
                D_01B01220.f30 = 1.0f;
                D_01B01220.f6C = 1.0f;
                u20.m4.p4 = 0;
                func_01B0F8A0(p);
                D_01B0157C = 0;
            }
            D_01B01550.b1C = (u8)(s32)((D_01B015A0 + D_01B0159C) * 120.0f);
            func_001AAC18(0.0f, (func_001ACED8() - 1.49f) * D_01B01598);
            D_01B01598 *= 0.9f;
            D_01B0159C *= 0.9f;
        }
        if (D_01B01580 >= 6.7f) {
            D_01B00CE0.pos[1] -= D_01B01594;
            D_01B01594 *= 0.9f;
        }
        if (D_01B01580 >= 7.0f) {
            D_01B015A0 *= 0.78f;
        }
        if (D_01B01580 >= 7.5f) {
            m40[0] = &D_01B00D10;
            func_01B08538(m40);
            m44[0] = &D_01B01550;
            func_01B07E50(m44);
            m48[0] = arg0[0];
            func_01B16770(m48);
        }
        break;
    }
}
