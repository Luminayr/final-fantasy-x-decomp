#include "blur_track.h"
#include "particle_shake.h"
#include "common.h"

static inline void copy_vec(void *dst, void *src) {
    __asm__ volatile("lq $7, 0(%1)" : : "r"(dst), "r"(src) : "$7", "memory");
    __asm__ volatile("sq $7, 0(%0)" : : "r"(dst) : "memory");
}

extern u8 D_01B0C700;
extern u8 *D_01B0C888;

extern void func_01B07E80(void *, void *, s32, s32, s32, s32, float);
extern void func_01B0B6A0(BlurTrack *, s32);
extern void func_01B0B7A8(ParticleShake *, s32);

void func_01B03E60(void) {
    u8 *s = D_01B0C888;
    u8 *obj = s + 0x390;
    BlurTrack *p1;
    ParticleShake *p2;

    func_01B07E80(&D_01B0C700, obj, 3, 0, 0, 0, 0.12f);
    copy_vec(s + 0x460, s + 0x9E0);
    *(float *)(obj + 0xC4) = *(float *)(s + 0x8608);
    *(float *)(obj + 0xD4) -= 1.0f;

    p1 = (BlurTrack *)(s + 0x8390);
    p1->delay = 20;
    p1->start = 80;
    p1->onFinish = 0;
    p1->end = 0;
    func_01B0B6A0(p1, 60);

    p2 = (ParticleShake *)(s + 0x83C8);
    func_01B0B7A8(p2, 40);
    p2->curve[0][0] = 1.0f;
    p2->curve[0][1] = 1.0f;
    p2->curve[0][2] = 0.0f;
    p2->curve[1][0] = 4.0f;
    p2->curve[1][1] = 4.0f;
    p2->curve[1][2] = 0.0f;
    p2->delay = 20;
    p2->flags |= 3;
}
