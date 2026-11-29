#include "common.h"

typedef struct {
    void *task;
    u8 *work;
} TaskArg63B8;

typedef struct {
    void *p0;
    void *p4;
    void *p8;
    void *pC;
    void *p10;
    void *p14;
} Msg63B8;

extern void *D_01B00668;
extern u8 D_01B007A0[];
extern u8 D_01B00800[];
extern u8 D_01B00830[];
extern u8 D_01B00A78[];
extern u8 D_01B00B00[];
extern u8 D_01B00CB0[];
extern u8 D_01B00F80[];
extern u8 D_01B01000[];
extern u8 D_01B012E0[];
extern u8 D_01B01490[];

extern void func_0014D3F0(s32, s32, void *);
extern void *func_002B49A0(void *, s32, s32);
extern void func_01B054A0(void *, void *);
extern void func_01B08028(void *);
extern void func_01B0C280(void *);
extern void func_01B0C388(void *);
extern void func_01B0FC38(void *);
extern void func_01B107A0(void *);
extern void func_01B12030(void *);
extern void func_01B14760(void *);
extern void func_01B14798(void *);
extern void func_01B16060(void *);

void func_01B063B8(TaskArg63B8 *s2) {
    void *m00[4];
    Msg63B8 m10;
    void *m30[1];
    void *m34[1];
    void *m38[1];
    void *m3C[1];
    void *m40[1];
    u8 *s4 = s2->work;

    *(float *)(s4 + 0x18) += 1.0f / 30.0f;
    switch (*(u8 *)(s4 + 0x1C)) {
    case 0: {
        void *tex = func_002B49A0(D_01B00668, 5, 0);
        func_0014D3F0(7, 1, tex);
        *(float *)(s4 + 0x18) = 0.0f;
        *(u8 *)(s4 + 0x1C) = 1;
    }
    case 1:
        *(u8 *)(s4 + 0x1C) = 2;
    case 2: {
        u8 *s1 = s4 + 0x390;
        m00[0] = s1;
        m00[1] = D_01B00A78;
        func_01B0FC38(m00);

        {
            Msg63B8 *p = &m10;
            register u8 *dF80 __asm__("$3") = D_01B00F80;
            *(volatile void **)&m10.p0 = s4 + 0x3C0;
            *(volatile void **)&p->pC = dF80;
            *(float *)(s4 + 0x3B0) = 1.0f;
            *(float *)(s4 + 0x3B4) = 1.0f;
            *(float *)(s4 + 0x3B8) = 1.0f;
            *(float *)(s4 + 0x3BC) = 0.6f;
            *(volatile void **)&p->p4 = D_01B00A78;
            {
                register u8 *d830 __asm__("$2") = D_01B00830;
                register u8 *d800 __asm__("$6") = D_01B00800;
                *(volatile void **)&p->p8 = d830;
                *(volatile void **)&p->p10 = d800;
            }
            m10.p14 = s1;
            func_01B12030(p);
        }

        *(u8 *)(s4 + 0x1C) = 3;
    }
    case 3: {
        register float *pB00 __asm__("$2") = (float *)D_01B00B00;
        float f;
        float c1 = 76.0f;
        float c2 = 0.1f;
        s32 v4;
        __asm__("" : "+r"(pB00));
        __asm__ volatile("" : "+f"(c1), "+f"(c2));
        f = pB00[9];
        v4 = 4;
        __asm__ volatile("" : "+f"(f), "+r"(v4));
        pB00[9] = f - c1;
        *(float *)(s4 + 0x64) = c2;
        *(u8 *)(s4 + 0x1C) = v4;
    }
    case 4: {
        u8 *p110 = s4 + 0x110;
        u8 *pE0 = s4 + 0xE0;
        m00[0] = p110;
        m00[1] = D_01B00A78;
        func_01B107A0(m00);

        m00[0] = pE0;
        m00[1] = D_01B00A78;
        func_01B0FC38(m00);

        *(float *)(s4 + 0x100) = 1.0f;
        *(float *)(s4 + 0x104) = 1.0f;
        *(float *)(s4 + 0x108) = 1.0f;
        *(float *)(s4 + 0x10C) = 0.13f;

        {
            void **p = m00;
            p[0] = s4 + 0x140;
            p[1] = D_01B00A78;
            p[2] = D_01B00830;
            p[3] = D_01B01000;
            p[4] = p110;
            p[5] = pE0;
            func_01B12030(p);
        }

        *(u8 *)(s4 + 0x28C) = 1;
        m00[0] = s4 + 0x80;
        m00[1] = p110;
        m00[2] = D_01B00CB0;
        m00[3] = D_01B01000;
        func_01B08028(m00);

        *(float *)(s4 + 0xC4) = 1.0f;
        *(float *)(s4 + 0xC8) = 1.0f;
        *(float *)(s4 + 0xCC) = 1.0f;
        *(u8 *)(s4 + 0x1C) = 5;
        break;
    }
    case 5: {
        u8 *p140 = s4 + 0x140;
        func_01B054A0(s4 + 0x620, p140);
        {
            void **p = m00;
            p[0] = D_01B01490;
            p[1] = D_01B00A78;
            p[2] = p140;
            p[3] = D_01B007A0;
            p[4] = D_01B00668;
            p[5] = (void *)2;
            func_01B14798(p);
        }
        m00[0] = D_01B01490;
        m00[1] = 0;
        func_01B14760(m00);
        *(u8 *)(s4 + 0x1C) += 1;
        break;
    }
    case 6: {
        u8 *p0 = D_01B012E0;
        u8 *p1 = p0 + 0xA0;
        m30[0] = p0;
        func_01B0C388(m30);
        m34[0] = p0;
        func_01B0C280(m34);
        m38[0] = p1;
        func_01B0C388(m38);
        m3C[0] = p1;
        func_01B0C280(m3C);
        m40[0] = s2->task;
        func_01B16060(m40);
        break;
    }
    }
}
