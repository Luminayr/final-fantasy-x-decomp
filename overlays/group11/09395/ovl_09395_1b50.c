#include "common.h"

typedef struct {
    int active;
    u8 pad04[0x30];
    int remaining;
    u8 pad38[0x4C];
    float alpha;
    u8 pad88[0x38];
} Particle_09395_1b50;

typedef struct {
    int count;
    Particle_09395_1b50 *items;
} Pool;

extern int D_01B00F58, D_01B00F60[3], D_01B011F8;
extern float D_01B01020[3][4], D_01B00748[17];
extern Pool D_01B00EE0;
extern void *D_01B00E90;
extern u8 D_01B00EA0[];
extern int D_01B009B4;
extern void func_01B017C8(Pool *, void *, float *);
extern void func_01B042B8(Pool *);
extern int func_01B04460(Pool *, void *, int, float);

int func_01B01B50(Pool *pool)
{
    int i;
    Particle_09395_1b50 *particle;
    {
        int *enabled;
        float (*position)[4];
        int *first_target = D_01B00F60;

        position = D_01B01020;
        i = 0;
        enabled = first_target;
        do {
            if (D_01B00F58 - 1 < i) {
                return 1;
            }
            i++;
            if (*enabled++) {
                if (D_01B011F8 % 5 == 0) {
                    __asm__ volatile("" : : : "$2"); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                    func_01B017C8(&D_01B00EE0, D_01B00E90, *position);
                }
            }
            position++;
        } while (i < 3);
    }

    particle = pool->items;
    for (i = 0; i < pool->count; i++, particle++) {
        if (particle->active) {
            particle->alpha = D_01B00748[16 - particle->remaining];
        }
    }
    func_01B042B8(&D_01B00EE0);
    {
        int packet = D_01B009B4;
        D_01B009B4 = func_01B04460(&D_01B00EE0, D_01B00EA0, packet, 0.0f);
    }
    return 1;
}
