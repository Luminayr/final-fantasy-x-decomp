#include "common.h"

typedef struct {
    u8 pad00[0x464];
    float f464;
    u8 pad468[0x6C4 - 0x468];
    float f6C4;
    u8 pad6C8[0x14E4 - 0x6C8];
    float f14E4;
    u8 pad14E8[0x1544 - 0x14E8];
    float f1544;
    u8 pad1548[0x1564 - 0x1548];
    float f1564;
    u8 pad1568[0x1574 - 0x1568];
    float f1574;
    u8 pad1578[0x1848 - 0x1578];
    float f1848;
} Ovl9348State;

extern Ovl9348State *D_01B0AB88;
extern u8 D_01B01050[];
extern float func_01B06E90(void *, int, int, float);

void func_01B02698(void) {
    Ovl9348State *s = D_01B0AB88;
    float f = func_01B06E90(D_01B01050, 5, 1, s->f1848);
    float first;
    register float phase __asm__("$f2");
    register float base __asm__("$f3");
    float second;
    register float step __asm__("$f5");
    register float offset __asm__("$f6");
    float height;

    base = s->f1574;
    step = 65.0f;
    __asm__("" : "+f"(step) : "f"(base));
    first = base;
    __asm__("" : "+f"(first) : "f"(step));
    offset = 47.0f;
    __asm__("" : "+f"(offset) : "f"(first));
    height = base + f;
    __asm__("" : "+f"(height) : "f"(offset));
    second = first;
    __asm__("" : "+f"(second) : "f"(height));
    first = first + step;
    __asm__("" : "+f"(first) : "f"(second));
    phase = s->f1848;
    second = second + step;
    __asm__("" : "+f"(second) : "f"(phase));
    base = base + offset;
    __asm__("" : "+f"(base) : "f"(second));
    step = 0.1f;
    __asm__("" : "+f"(step) : "f"(base));
    first = first + f;
    __asm__("" : "+f"(first) : "f"(step));
    __asm__("" : "+f"(height) : "f"(first));
    s->f14E4 = height;
    __asm__("" : "+f"(phase) : "m"(s->f14E4));
    phase = phase + step;
    __asm__("" : "+f"(height) : "f"(phase));
    s->f1544 = height;
    __asm__("" : "+f"(base) : "m"(s->f1544));
    base = base + f;
    __asm__("" : "+f"(second) : "f"(base));
    second = second + f;
    __asm__("" : "+f"(first) : "f"(second));
    *(volatile float *)&s->f464 = first;
    *(volatile float *)&s->f1848 = phase;
    *(volatile float *)&s->f1564 = base;
    *(volatile float *)&s->f6C4 = second;
}
