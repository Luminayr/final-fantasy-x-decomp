#include "particle_part_scene.h"


extern u8 D_01B01030[];
extern PartScene9612 *D_01B0A568;
extern float func_01B06890(void *, int, int, float);

void func_01B02228(void)
{
    PartScene9612 *s = D_01B0A568;
    float d = func_01B06890(D_01B01030, 5, 1, s->phase);
    float f3;
    /* DEBT(REG): Reuse f2 for the offset and phase increment. */
    register float f2 __asm__("$f2");
    float f6;
    /* DEBT(REG): Keep the second object height in f5. */
    register float f5 __asm__("$f5");
    float f4;
    /* DEBT(REG): Keep phase in f1 between the height updates. */
    register float f1 __asm__("$f1");

    f3 = s->vec1510[1];
    f2 = 65.0f;
    f6 = 47.0f;
    f5 = f3;
    /* DEBT(ORDER): Load the center offset before copying its base height. */
    __asm__("" : "+f"(f5) : "f"(f6));
    f4 = f3;
    f5 += f2;
    /* DEBT(ORDER): Preserve the center height before shifting the first side. */
    __asm__("" : "+f"(f3) : "f"(f5), "f"(f4));
    f3 += f2;
    /* DEBT(ORDER): Release f1 before loading phase. */
    __asm__("" : "+f"(f3) : : "$f1");
    f1 = s->phase;
    /* DEBT(ORDER): Load phase before adding the center offset. */
    __asm__("" : "+f"(f4) : "f"(f1), "f"(f3));
    f4 += f6;
    /* DEBT(ORDER): Release f2 for the phase increment. */
    __asm__("" : "+f"(f4) : : "$f2");
    f2 = 0.1f;
    /* DEBT(ORDER): Load the phase increment before adding the second displacement. */
    __asm__ volatile("" : "+f"(f5) : "f"(f2));
    f5 += d;
    /* DEBT(ORDER): Displace the second object before the first. */
    __asm__("" : "+f"(f3) : "f"(f5));
    f3 += d;
    /* DEBT(ORDER): Finish the first displacement before advancing phase. */
    __asm__("" : "+f"(f1) : "f"(f3));
    f1 += f2;
    /* DEBT(ORDER): Advance phase before applying the center displacement. */
    __asm__("" : "+f"(f4) : "f"(f1));
    f4 += d;
    /* DEBT(ORDER): Finish the center displacement before storing the three results. */
    __asm__("" : "+f"(f5), "+f"(f3), "+f"(f1) : "f"(f4));
    *(volatile float *)&s->parts.objects[5].trans.v.y = f5;
    *(volatile float *)&s->parts.objects[3].trans.v.y = f3;
    *(volatile float *)&s->phase = f1;
    *(volatile float *)&s->vec1500[1] = f4;
}
