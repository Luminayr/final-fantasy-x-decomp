#include "common.h"

typedef struct {
    u8 pad0000[0x0464];
    float f0464;
    u8 pad0468[0x025C];
    float f06C4;
    u8 pad06C8[0x0E3C];
    float f1504;
    u8 pad1508[0x000C];
    float f1514;
    u8 pad1518[0x02F0];
    float f1808;
} OvlState2228;

extern u8 D_01B01030[];
extern OvlState2228 *D_01B0A568;
extern float func_01B06890(void *, int, int, float);

void func_01B02228(void)
{
    OvlState2228 *s = D_01B0A568;
    float d = func_01B06890(D_01B01030, 5, 1, s->f1808);
    register float f3 __asm__("$f3");
    register float f2 __asm__("$f2");
    register float f6 __asm__("$f6");
    register float f5 __asm__("$f5");
    register float f4 __asm__("$f4");
    register float f1 __asm__("$f1");

    f3 = s->f1514;
    f2 = 65.0f;
    __asm__("" : "+f"(f2) : "f"(f3));
    f6 = 47.0f;
    __asm__("" : "+f"(f6) : "f"(f2));
    f5 = f3;
    __asm__("" : "+f"(f5) : "f"(f6));
    f4 = f3;
    __asm__("" : "+f"(f4) : "f"(f5));
    f5 += f2;
    __asm__("" : "+f"(f3) : "f"(f5), "f"(f4));
    f3 += f2;
    __asm__("" : "+f"(f3) : : "$f1");
    f1 = s->f1808;
    __asm__("" : "+f"(f4) : "f"(f1), "f"(f3));
    f4 += f6;
    __asm__("" : "+f"(f4) : : "$f2");
    f2 = 0.1f;
    __asm__ volatile("" : "+f"(f5) : "f"(f2));
    f5 += d;
    __asm__("" : "+f"(f3) : "f"(f5));
    f3 += d;
    __asm__("" : "+f"(f1) : "f"(f3));
    f1 += f2;
    __asm__("" : "+f"(f4) : "f"(f1));
    f4 += d;
    __asm__("" : "+f"(f5), "+f"(f3), "+f"(f1) : "f"(f4));
    *(volatile float *)&s->f06C4 = f5;
    *(volatile float *)&s->f0464 = f3;
    *(volatile float *)&s->f1808 = f1;
    *(volatile float *)&s->f1504 = f4;
}
