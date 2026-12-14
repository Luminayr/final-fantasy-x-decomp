#include "particle_part_scene.h"


extern PartScene9348 *D_01B0AB88;
extern u8 D_01B01050[];
extern float func_01B06E90(void *, int, int, float);

void func_01B02698(void) {
    PartScene9348 *s = D_01B0AB88;
    float f = func_01B06E90(D_01B01050, 5, 1, s->phase);
    float first;
    /* DEBT(REG): Keep the phase in f2 across the height calculations. */
    register float phase __asm__("$f2");
    /* DEBT(REG): Use f3 for the center height. */
    register float base __asm__("$f3");
    float second;
    /* DEBT(REG): Reuse f5 for the height and phase increments. */
    register float step __asm__("$f5");
    /* DEBT(REG): Keep the center offset in f6. */
    register float offset __asm__("$f6");
    float height;

    base = s->vec1570[1];
    step = 65.0f;
    /* DEBT(ORDER): Load the base height before copying the side offset. */
    __asm__("" : "+f"(step) : "f"(base));
    first = base;
    /* DEBT(ORDER): Copy the first height after loading the side offset. */
    __asm__("" : "+f"(first) : "f"(step));
    offset = 47.0f;
    /* DEBT(ORDER): Materialize the center offset after the first height copy. */
    __asm__("" : "+f"(offset) : "f"(first));
    height = base + f;
    /* DEBT(ORDER): Compute the shared height after loading the center offset. */
    __asm__("" : "+f"(height) : "f"(offset));
    second = first;
    /* DEBT(ORDER): Copy the second height after computing the shared one. */
    __asm__("" : "+f"(second) : "f"(height));
    first = first + step;
    /* DEBT(ORDER): Preserve the unadjusted second height before shifting the first. */
    __asm__("" : "+f"(first) : "f"(second));
    phase = s->phase;
    second = second + step;
    /* DEBT(ORDER): Load phase before shifting the second height. */
    __asm__("" : "+f"(second) : "f"(phase));
    base = base + offset;
    /* DEBT(ORDER): Finish the second height before shifting the center. */
    __asm__("" : "+f"(base) : "f"(second));
    step = 0.1f;
    /* DEBT(ORDER): Reuse the step register after computing the center. */
    __asm__("" : "+f"(step) : "f"(base));
    first = first + f;
    /* DEBT(ORDER): Load the phase increment before adjusting the first height. */
    __asm__("" : "+f"(first) : "f"(step));
    /* DEBT(ORDER): Finish the first adjustment before storing the shared height. */
    __asm__("" : "+f"(height) : "f"(first));
    s->vec14E0[1] = height;
    /* DEBT(ORDER): Store the first shared height before advancing phase. */
    __asm__("" : "+f"(phase) : "m"(s->vec14E0[1]));
    phase = phase + step;
    /* DEBT(ORDER): Advance phase before the second shared height store. */
    __asm__("" : "+f"(height) : "f"(phase));
    s->vec1540[1] = height;
    /* DEBT(ORDER): Finish the second height store before adjusting the center. */
    __asm__("" : "+f"(base) : "m"(s->vec1540[1]));
    base = base + f;
    /* DEBT(ORDER): Adjust the center before the second side. */
    __asm__("" : "+f"(second) : "f"(base));
    second = second + f;
    /* DEBT(ORDER): Finish both side heights before writing positions. */
    __asm__("" : "+f"(first) : "f"(second));
    *(volatile float *)&s->parts.objects[3].trans.v.y = first;
    *(volatile float *)&s->phase = phase;
    *(volatile float *)&s->vec1560[1] = base;
    *(volatile float *)&s->parts.objects[5].trans.v.y = second;
}
