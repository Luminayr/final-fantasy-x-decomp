#include "particle_shake.h"
#include "common.h"
#include "vu0.h"

extern u8 D_01B0BF48[];
extern u8 *D_01B0C0B0;

extern void func_01B076C8(void *, void *, s32, s32, s32, s32, float);
extern void func_01B0AEE8(void *, s32);
extern void func_01B0AFF0(ParticleShake *, s32);

void func_01B03AF8(void) {
    u8 *s0 = D_01B0C0B0;
    u8 *s1 = s0 + 0x390;
    u8 *v1;
    ParticleShake *p;

    func_01B076C8(D_01B0BF48, s1, 3, 0, 0, 0, 0.12f);
    MMI_COPY_LQ_A3(s0 + 0x460, s0 + 0x980);
    MMI_COPY_SQ_A3(s0 + 0x460);
    *(float *)(s1 + 0xC4) = *(float *)(s0 + 0x85C8);
    *(float *)(s1 + 0xD4) -= 1.0f;

    v1 = s0 + 0x8330;
    *(s32 *)(v1 + 0x0) = 0;
    *(s32 *)(v1 + 0x4) = 0x50;
    *(s32 *)(v1 + 0x8) = 0;
    *(s32 *)(v1 + 0xC) = 0x14;
    func_01B0AEE8(v1, 0x3C);

    p = (ParticleShake *)(s0 + 0x8368);
    func_01B0AFF0(p, 0x28);
    p->curve[0][0] = 1.0f;
    p->curve[0][1] = 1.0f;
    p->curve[0][2] = 0.0f;
    p->curve[1][0] = 4.0f;
    p->curve[1][1] = 4.0f;
    p->curve[1][2] = 0.0f;
    p->delay = 0x14;
    p->flags |= 3;
}
