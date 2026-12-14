#include "animated_particle_slot.h"

typedef struct {
    float x, y, z, w;
} VecF;

typedef struct {
    u8 pad00[0x9C0];
    VecF v960;
    u8 pad970[0x7C38];
    float fD48;
    u8 padD4C[0x18];
    int fD64;
} Work1970;

extern u8 D_01B0C708[];
extern Work1970 *D_01B0C870;

extern float func_002B3DB0(float);
extern float func_002B3DF8(float);
extern int func_002EFD78(void);
extern void func_01B05A00(int, int, int, void *);
extern ShapeAnimation **func_01B08410(void *, int);
extern void func_01B08CB8(void *, void *, void *);
extern void func_01B09248(ShapePlayer *, ShapeAnimation *);
extern AnimatedParticleSlot *func_01B0BD58(void);

void func_01B04DE8(void)
{
    VecF v0;
    VecF v1;
    VecF v2;
    Work1970 *w = D_01B0C870;

    v0.x = 0.0f;
    v0.y = w->fD48;
    v0.z = 0.0f;
    v0.w = 0.0f;
    v1.x = 1.0f;
    v1.y = 0.0f;
    v1.z = 0.0f;
    v1.w = 1.0f;
    func_01B08CB8(&v0, &w->v960, &v1);

    if (w->fD64 > 0) {
        ShapeAnimation **ptr;
        ShapeAnimation *tex;
        int i;

        w->fD64--;
        ptr = func_01B08410(D_01B0C708, 3);
        tex = *ptr;
        for (i = 0; i < 2; i++) {
            AnimatedParticleSlot *p = func_01B0BD58();
            if (p == 0) {
                break;
            }
            func_01B09248(&p->animation, tex);
            func_01B05A00(2, func_002EFD78() % 0x65 + 3, 0, &v2);
            p->pos[0] = v2.x + func_002B3DB0(5.0f);
            p->pos[1] = v2.y + func_002B3DB0(5.0f);
            p->pos[2] = v2.z + func_002B3DB0(5.0f);
            p->pos[3] = 1.0f;
            p->velocity[0] = func_002B3DB0(0.25f);
            p->velocity[1] = func_002B3DB0(0.25f);
            p->velocity[2] = func_002B3DB0(0.25f);
            p->angle = func_002B3DB0(3.14159274f);
            p->acceleration[0] = 0.0f;
            p->acceleration[1] = 0.01f;
            p->acceleration[2] = 0.0f;
            p->accelerationScale = 1.0f;
            {
                float r = func_002B3DF8(0.8f) + 0.8f;
                p->life = 0x20;
                p->colorDuration = 0x10;
                p->colorFrame = -0x10;
                p->delay = 0;
                /* DEBT(ORDER): Keep the delay reset ahead of the scale and alpha stores. */
                __asm__("" : "+r"(p));
                p->baseScale = r * 0.02f;
                p->endColor.rgba[3] = 0;
            }
        }
    }
}
