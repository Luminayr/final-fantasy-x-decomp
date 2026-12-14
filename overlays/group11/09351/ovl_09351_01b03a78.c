#include "animated_particle_slot.h"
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

extern u8 D_01B0D6B8[];

extern void func_002DD128(float (*)[4]);
extern void func_002DD318(float (*)[4], float (*)[4], float);
extern void func_002DCE08(float *, float (*)[4], float *);
extern float func_002B3DB0(float);
extern float func_002B3DF8(float);
extern AnimatedParticleSlot *func_01B0CD08(void);
extern ShapeAnimation **func_01B090A8(void *, s32);
extern void func_01B09EE0(ShapePlayer *, ShapeAnimation *);

void func_01B03A78(Item3A78 *s2)
{
    float m00[4][4];
    float m40[4][4];
    float v80[4];
    float v90[4];
    /* DEBT(REG): Keep i in $17 across particle allocation calls. */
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
                /* DEBT(REG): Keep half in $f2 through the scale and duration stores. */
                register float half __asm__("$f2") = 0.5f;
                p->delay = 0;
                /* DEBT(ORDER): Preserve the order of scale and lifetime calculations for sz, half. */
                __asm__("" : "+f"(sz), "+f"(half));
                /* DEBT(ORDER): Preserve the EE store sequence for particle scale and color. */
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

    n = s2->s118;
    /* DEBT(ORDER): Keep s2 live across the adjacent particle writes. */
    __asm__ volatile("" : "+r"(s2));
    if (n < 0xB) {
        float *pos = s2->vD0;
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
                /* DEBT(REG): Keep r3 in $3 until the color duration store. */
                register s32 r3 __asm__("$3") = 0xC;
                s32 r4 = -0xC;
                /* DEBT(ORDER): Preserve the order of scale and lifetime calculations for half, sz. */
                __asm__("" : "+f"(half) : "f"(sz));
                /* DEBT(ORDER): Preserve the order of scale and lifetime calculations for r2, half. */
                __asm__("" : "+r"(r2) : "f"(half));
                /* DEBT(ORDER): Preserve the order of scale and lifetime calculations for r3, r2. */
                __asm__("" : "+r"(r3) : "r"(r2));
                /* DEBT(ORDER): Preserve the order of scale and lifetime calculations for r4, r3. */
                __asm__("" : "+r"(r4) : "r"(r3));
                p->life = r2;
                /* DEBT(ORDER): Preserve the order of scale and lifetime calculations for sz, r4. */
                __asm__("" : "+f"(sz) : "r"(r4));
                sz *= half;
                /* DEBT(ORDER): Preserve the order of scale and lifetime calculations for r3, sz. */
                __asm__("" : "+r"(r3) : "f"(sz));
                /* DEBT(ORDER): Preserve the EE store sequence for particle scale and color. */
                *(volatile s32 *)&p->colorDuration = r3;
                *(volatile s32 *)&p->colorFrame = r4;
                *(volatile s32 *)&p->delay = 0;
                p->baseScale = sz;
                *(volatile u8 *)&p->endColor.rgba[3] = 0;
            }
        }
    }
}
