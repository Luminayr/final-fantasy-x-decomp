#include "three_pass_mesh_state.h"

extern MeshEffect09206 *D_01B0C888;

extern void func_01B06D50(s32, void *, void *);
extern void func_01B08CB8(void *, void *, void *);
extern void func_01B0BA88(P8Fade *, s32, s32, float, float);

static inline void copy_vec(void *dst, void *src) {
    __asm__ volatile("lq $7, 0(%0)" : : "r"(src), "r"(dst) : "$7", "memory");
    __asm__ volatile("sq $7, 0(%0)" : : "r"(dst) : "memory");
}

static inline void wrap_angle(float *p, float d) {
    float a = *p + d;
    if (a > 3.1415927f) {
        a -= 6.2831855f;
    } else if (a < -3.1415927f) {
        a += 6.2831855f;
    }
    *p = a;
}

void func_01B05008(void)
{
    float v0[4];
    float v1[4];
    MeshEffect09206 *s2 = D_01B0C888;
    float *s1;
    float *s0;

    wrap_angle(&s2->poses[0].rotation.v.y, 0.7853982f);
    s1 = s2->poses[0].position.f;
    v0[0] = 0.0f;
    v0[1] = s2->heading;
    v0[2] = 0.0f;
    v0[3] = 0.0f;
    s0 = s2->poses[0].rotation.f;
    v1[0] = 25.0f;
    v1[1] = 0.0f;
    v1[2] = 15.0f;
    v1[3] = 1.0f;
    func_01B08CB8(v0, s1, v1);
    func_01B06D50(0, s2->transforms[0].r, s0);
    copy_vec(s2->poses[3].rotation.f, s0);
    copy_vec(s2->poses[3].position.f, s1);
    func_01B06D50(2, s2->transforms[3].r, s2->poses[3].rotation.f);
    func_01B0BA88(&s2->fades[1], 30, 0x55, 0.5f, 1.0f);
}
