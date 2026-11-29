#include "common.h"
#include "vu0.h"

#define COPY_VEC(dst, src) { MMI_COPY_LQ_A3(dst, src); MMI_COPY_SQ_A3(dst); }

typedef struct {
    u8 pad00[0xD0];
    float vD0[4];
    u8 padE0[0x24];
    void *p104;
    u8 pad108[0x10];
    s32 s118;
} Item3A78;

typedef struct {
    float v00[4];
    float f10;
    float f14;
    float f18;
    float f1C;
    float f20;
    float f24;
    float f28;
    float f2C;
    s32 s30[3];
    float f3C;
    float f40;
    u8 pad44[0x8];
    s32 s4C;
    s32 s50;
    s32 s54;
    s32 s58;
    s32 s5C;
    s32 s60;
    u8 pad64[0x7];
    u8 b6B;
} Part3A78;

extern u8 D_01B0D6B8[];

extern void func_002DD128(float (*)[4]);
extern void func_002DD318(float (*)[4], float (*)[4], float);
extern void func_002DCE08(float *, float (*)[4], float *);
extern float func_002B3DB0(float);
extern float func_002B3DF8(float);
extern Part3A78 *func_01B0CD08(void);
extern void **func_01B090A8(void *, s32);
extern void func_01B09EE0(void *, void *);

void func_01B03A78(Item3A78 *s2)
{
    float m00[4][4];
    float m40[4][4];
    float v80[4];
    float v90[4];
    register s32 i __asm__("$17");
    s32 n;

    if (s2->s118 >= 0x15) {
        s2->p104 = 0;
        return;
    }

    func_002DD128(m00);
    v90[0] = 0.0f;
    v90[1] = 0.0f;
    v90[3] = 1.0f;

    {
        float *pos;
        i = 0;
        pos = s2->vD0;
        for (; i < 8; i++) {
            Part3A78 *p = func_01B0CD08();
            if (p == 0) {
                break;
            }
            func_01B09EE0(p->s30, *func_01B090A8(D_01B0D6B8, 0));
            COPY_VEC(p->v00, pos);
            p->v00[1] += func_002B3DB0(100.0f);
            func_002DD318(m40, m00, func_002B3DB0(3.1415927f));
            v90[2] = func_002B3DB0(80.0f);
            func_002DCE08(v80, m40, v90);
            p->v00[0] += v80[0];
            p->v00[2] += v80[2];
            p->f10 = v80[0] * 0.01f + func_002B3DB0(0.3f);
            p->f14 = func_002B3DB0(0.3f);
            p->f18 = v80[2] * 0.01f + func_002B3DB0(0.3f);
            p->f1C = func_002B3DB0(3.1415927f);
            p->f20 = 0.0f;
            p->f24 = 0.05f;
            p->f28 = 0.0f;
            p->f2C = 1.0f;
            {
                float sz = (func_002B3DB0(0.2f) + 1.0f) * 0.15f;
                register float half __asm__("$f2") = 0.5f;
                *(volatile s32 *)&p->s60 = 0;
                __asm__("" : "+f"(sz), "+f"(half));
                *(volatile float *)&p->f40 = half;
                *(volatile s32 *)&p->s58 = 0x40;
                *(volatile s32 *)&p->s5C = 0;
                *(volatile float *)&p->f3C = sz;
                *(volatile s32 *)&p->s4C = 0x40;
                *(volatile s32 *)&p->s50 = 0x40;
                *(volatile u8 *)&p->b6B = 0;
            }
        }
    }

    n = s2->s118;
    __asm__ volatile("" : "+r"(s2));
    if (n < 0xB) {
        float *pos = s2->vD0;
        for (i = 0; i < 2; i++) {
            Part3A78 *p = func_01B0CD08();
            if (p == 0) {
                break;
            }
            func_01B09EE0(p->s30, *func_01B090A8(D_01B0D6B8, 5));
            COPY_VEC(p->v00, pos);
            p->v00[1] += func_002B3DB0(100.0f);
            func_002DD318(m40, m00, func_002B3DB0(3.1415927f));
            v90[2] = func_002B3DF8(40.0f) + 30.0f;
            func_002DCE08(v80, m40, v90);
            p->v00[0] += v80[0];
            p->v00[2] += v80[2];
            p->f10 = v80[0] * 0.03f + func_002B3DB0(0.2f);
            p->f14 = func_002B3DB0(0.2f);
            p->f18 = v80[2] * 0.03f + func_002B3DB0(0.2f);
            p->f1C = func_002B3DB0(3.1415927f);
            p->f20 = 0.0f;
            p->f24 = 0.02f;
            p->f28 = 0.0f;
            p->f2C = 1.0f;
            {
                float sz = func_002B3DB0(0.2f) + 1.0f;
                register float half __asm__("$f1") = 0.5f;
                register s32 r2 __asm__("$2") = 0x18;
                register s32 r3 __asm__("$3") = 0xC;
                register s32 r4 __asm__("$4") = -0xC;
                __asm__("" : "+f"(half) : "f"(sz));
                __asm__("" : "+r"(r2) : "f"(half));
                __asm__("" : "+r"(r3) : "r"(r2));
                __asm__("" : "+r"(r4) : "r"(r3));
                *(volatile s32 *)&p->s4C = r2;
                __asm__("" : "+f"(sz) : "r"(r4));
                sz *= half;
                __asm__("" : "+r"(r3) : "f"(sz));
                *(volatile s32 *)&p->s50 = r3;
                *(volatile s32 *)&p->s54 = r4;
                *(volatile s32 *)&p->s60 = 0;
                *(volatile float *)&p->f3C = sz;
                *(volatile u8 *)&p->b6B = 0;
            }
        }
    }
}
