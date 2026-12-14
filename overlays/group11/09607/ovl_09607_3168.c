#include "animated_particle_slot.h"
#include "vu0.h"

extern u8 *D_01B0BC98;
extern u8 D_01B0BB70[];

extern ShapeAnimation **func_01B07880(void *, s32);
extern float func_01B04E20(s32);
extern void func_002DD0C0(void *, void *);
extern void func_01B082A0(void *, float);
extern AnimatedParticleSlot *func_01B0B1C8(void);
extern void func_01B086B8(ShapePlayer *, ShapeAnimation *);
extern void func_002DCE08(void *, void *, void *);
extern float func_002B3DB0(float);
extern float func_002B3DF8(float);
extern void func_01B07010(void *);

void func_01B03168(u8 *s3) {
    float sp0[12];
    float sp30[4];
    s32 mask = *(s16 *)(s3 + 0x16) <= 0x59 ? 0xF : 1;
    s32 c = *(u16 *)(s3 + 0x14) + 1;

    *(u16 *)(s3 + 0x14) = c;
    if ((mask & c) == 0) {
        u8 *base = D_01B0BC98;
        void *s6 = *func_01B07880(D_01B0BB70, 9);
        u8 *s1 = base + 0x2EC0;
        float fs0f = func_01B04E20(-1) - 1.0f;
        s32 i, j;

        func_002DD0C0(sp0, base + 0x35A0);
        MMI_COPY_LQ_A3(sp30, base + 0x3620);
        MMI_COPY_SQ_A3(sp30);
        func_01B082A0(sp0, 0.045f);

        for (i = 0; i < 18; s1 += 0x60, i++) {
            for (j = 0; j < 1; j++) {
                AnimatedParticleSlot *p = func_01B0B1C8();
                if (p == 0) {
                    break;
                }
                func_01B086B8(&p->animation, s6);
                func_002DCE08(p->pos, sp0, s1);
                p->pos[0] += func_002B3DB0(10.0f);
                p->pos[1] += func_002B3DB0(4.0f) - 5.0f;
                p->pos[2] += func_002B3DB0(10.0f);
                p->velocity[0] = func_002B3DB0(0.2f);
                p->velocity[1] = func_002B3DB0(0.1f) + -0.3f;
                p->velocity[2] = func_002B3DB0(0.2f);
                p->angle = func_002B3DB0(3.1415927f);
                p->acceleration[0] = 0.0f;
                p->acceleration[2] = 0.0f;
                p->accelerationScale = 1.0f;
                p->acceleration[1] = 0.0001f;
                p->baseScale = (func_002B3DF8(0.5f) + 1.0f) * 0.35f;
                p->life = 0x20;
                p->colorDuration = 0x10;
                p->colorFrame = -0x10;
                p->startColor.rgba[3] = 0x40;
                p->endColor.rgba[3] = 0;
                p->delay = 0;
                if (fs0f < p->pos[1]) {
                    p->pos[1] = fs0f - 1.0f;
                }
            }
        }
    }

    *(s16 *)(s3 + 0x16) += 1;
    if (*(s16 *)(s3 + 0x16) >= 0x60) {
        func_01B07010(s3);
    }
}
