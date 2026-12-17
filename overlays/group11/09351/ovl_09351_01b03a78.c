#include "model_particle_scene.h"
#include "animated_particle_slot.h"
#include "vu0.h"

#include "ovl_resident.h"
#define COPY_VEC(dst, src) { MMI_COPY_LQ_A3(dst, src); MMI_COPY_SQ_A3(dst); }

extern u8 D_01B0D6B8[];

extern AnimatedParticleSlot *func_01B0CD08(void);
extern ShapeAnimation **func_01B090A8(void *, s32);
extern void func_01B09EE0(ShapePlayer *, ShapeAnimation *);

void func_01B03A78(ParticleModel *s2)
{
    float m00[4][4];
    float m40[4][4];
    float v80[4];
    float v90[4];
    register s32 i __asm__("$17"); /* DEBT(REG): pin to match ee-gcc allocation */
    s32 n;

    if (s2->frame >= 0x15) {
        s2->update = 0;
        return;
    }

    func_002DD128(m00);
    v90[0] = 0.0f;
    v90[1] = 0.0f;
    v90[3] = 1.0f;

    {
        float *pos;
        i = 0;
        pos = s2->position;
        for (; i < 8; i++) {
            AnimatedParticleSlot *p = func_01B0CD08();
            if (p == 0) {
                break;
            }
            func_01B09EE0(&p->animation, *func_01B090A8(D_01B0D6B8, 0));
            COPY_VEC(p->pos, pos);
            p->pos[1] += func_002B3DB0(100.0f);
            func_002DD318(m40, m00, func_002B3DB0(3.1415927f));
            v90[2] = func_002B3DB0(80.0f);
            func_002DCE08(v80, m40, v90);
            p->pos[0] += v80[0];
            p->pos[2] += v80[2];
            p->velocity[0] = v80[0] * 0.01f + func_002B3DB0(0.3f);
            p->velocity[1] = func_002B3DB0(0.3f);
            p->velocity[2] = v80[2] * 0.01f + func_002B3DB0(0.3f);
            p->angle = func_002B3DB0(3.1415927f);
            p->acceleration[0] = 0.0f;
            p->acceleration[1] = 0.05f;
            p->acceleration[2] = 0.0f;
            p->accelerationScale = 1.0f;
            {
                float sz = (func_002B3DB0(0.2f) + 1.0f) * 0.15f;
                register float half __asm__("$f2") = 0.5f; /* DEBT(REG): pin to match ee-gcc allocation */
                p->delay = 0;
                __asm__("" : "+f"(half) : "f"(sz)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                *(volatile float *)&p->scaleFactor = half;
                *(volatile s32 *)&p->scaleDuration = 0x40;
                *(volatile s32 *)&p->scaleFrame = 0;
                *(volatile float *)&p->baseScale = sz;
                *(volatile s32 *)&p->life = 0x40;
                *(volatile s32 *)&p->colorDuration = 0x40;
                *(volatile u8 *)&p->endColor.rgba[3] = 0;
            }
        }
    }

    n = s2->frame;
    __asm__ volatile("" : "+r"(s2)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
    if (n < 0xB) {
        float *pos = s2->position;
        for (i = 0; i < 2; i++) {
            AnimatedParticleSlot *p = func_01B0CD08();
            if (p == 0) {
                break;
            }
            func_01B09EE0(&p->animation, *func_01B090A8(D_01B0D6B8, 5));
            COPY_VEC(p->pos, pos);
            p->pos[1] += func_002B3DB0(100.0f);
            func_002DD318(m40, m00, func_002B3DB0(3.1415927f));
            v90[2] = func_002B3DF8(40.0f) + 30.0f;
            func_002DCE08(v80, m40, v90);
            p->pos[0] += v80[0];
            p->pos[2] += v80[2];
            p->velocity[0] = v80[0] * 0.03f + func_002B3DB0(0.2f);
            p->velocity[1] = func_002B3DB0(0.2f);
            p->velocity[2] = v80[2] * 0.03f + func_002B3DB0(0.2f);
            p->angle = func_002B3DB0(3.1415927f);
            p->acceleration[0] = 0.0f;
            p->acceleration[1] = 0.02f;
            p->acceleration[2] = 0.0f;
            p->accelerationScale = 1.0f;
            {
                float sz = func_002B3DB0(0.2f) + 1.0f;
                float half = 0.5f;
                s32 r2 = 0x18;
                s32 r3 = 0xC;
                s32 r4 = -0xC;
                __asm__("" : "+f"(half), "+r"(r2), "+r"(r3) : "f"(sz)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                __asm__("" : "+r"(r4), "+f"(sz) : "r"(r2)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                p->life = r2;
                sz *= half;
                __asm__("" : "+r"(r3) : "f"(sz)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
                *(volatile s32 *)&p->colorDuration = r3;
                *(volatile s32 *)&p->colorFrame = r4;
                *(volatile s32 *)&p->delay = 0;
                p->baseScale = sz;
                *(volatile u8 *)&p->endColor.rgba[3] = 0;
            }
        }
    }
}
