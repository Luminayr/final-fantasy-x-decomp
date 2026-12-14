#include "particle_part_scene.h"

static inline void copy_vec(void *dst, void *src) {
    __asm__ volatile("lq $7, 0(%0)" : : "r"(src) : "$7", "memory");
    __asm__ volatile("sq $7, 0(%0)" : : "r"(dst) : "memory");
}

extern u8 D_01B0A448;
extern PartScene9612 *D_01B0A568;

extern P8PObj *func_01B05CB0(void *, P8PObj *, int, int, int, P8PObjFn, float);
extern void func_01B09360(PartTimer *, int);
extern void func_01B09468(ParticleShake *, int);
extern void func_01B09748(void *, int, int, float, float);
extern void func_01B09F18(void *, int);

void func_01B02E00(void) {
    PartScene9612 *s = D_01B0A568;
    s->vec1500[1] = s->vec1510[1] - 120.0f;
}

void func_01B02E20(void) {
    PartScene9612 *s = D_01B0A568;
    s->vec1500[1] += 1.5f;
}

void func_01B02E40(void) {
    PartScene9612 *s = D_01B0A568;
    P8PObj *obj = &s->parts.objects[7];
    PartTimer *timer;
    ParticleShake *wave;
    u8 *p;

    func_01B05CB0(&D_01B0A448, obj, 2, 21, 0, 0, 0.3f);
    copy_vec(obj->trans.f, s->vec1510);
    *(obj->rot.f + 1) = s->f1800;
    *(obj->trans.f + 1) -= 2.0f;

    timer = &s->timers[1];
    s->timers[1].w00 = 0;
    timer->w04 = 40;
    timer->w08 = 0;
    timer->delay = 50;
    s->vec1500[1] = s->vec1510[1];
    func_01B09360(timer, 1);

    wave = &s->shakes[1];
    func_01B09468(wave, 25);
    wave->flags |= 3;
    wave->delay = 22;
    wave->curve[0][0] = 1.0f;
    wave->curve[0][1] = 1.0f;
    wave->curve[1][0] = 4.0f;
    wave->curve[1][2] = 0.0f;
    wave->curve[1][1] = 4.0f;
    wave->curve[0][2] = 0.0f;

    p = s->buf1680;
    p[0xF0] = 0x80;
    p[0xF1] = 0x80;
    p[0xF2] = 0x80;
    p[0xF3] = 0x40;
    *(u16 *)(p + 0x124) = 2;
    *(int *)(p + 0x11C) = -1;
    *(int *)(p + 0x120) = 0x5C;
    *(int *)(p + 0x110) = 0x76;
    *(float *)(p + 0xF8) = 0.0f;
    *(float *)(p + 0xFC) = 0.05f;
    *(float *)(p + 0x100) = 0.0f;
    func_01B09F18(p, 48);

    func_01B09748(s->buf15D0, 16, 180, 0.5f, 1.0f);
}
