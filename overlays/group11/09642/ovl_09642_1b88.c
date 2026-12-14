#include "scene.h"

static __inline__ void copy_vec4_a3(void *dst, void *src)
{
    __asm__ volatile("lq $7, 0(%0)" : : "r"(src) : "$7", "memory");
    __asm__ volatile("sq $7, 0(%0)" : : "r"(dst) : "memory");
}

typedef __typeof__(((P8Vec *)0)->v) VecF;

extern Scene9642 *D_01B09148;

extern void func_01B038C8(int, void *, void *);
extern void func_01B05830(void *, void *, void *);
extern void func_01B08368(P8Fade *, int, int, float, float);

void func_01B01B88(void)
{
    VecF v0;
    VecF v1;
    Scene9642 *w = D_01B09148;
    float *py;
    float a;

    py = &w->poses[0].rotation.v.y;
    a = *py + 0.785398185f;
    if (a > 3.14159274f) {
        a -= 6.28318548f;
    } else if (a < -3.14159274f) {
        a += 6.28318548f;
    }
    *py = a;

    v0.x = 0.0f;
    v0.y = w->heading;
    v0.z = 0.0f;
    v0.w = 0.0f;
    v1.x = 25.0f;
    v1.y = 0.0f;
    v1.z = 15.0f;
    v1.w = 1.0f;
    func_01B05830(&v0, &w->poses[0].position.v, &v1);
    func_01B038C8(0, w->transforms[0].r, &w->poses[0].rotation.v);
    copy_vec4_a3(&w->poses[2].rotation.v, &w->poses[0].rotation.v);
    copy_vec4_a3(&w->poses[2].position.v, &w->poses[0].position.v);
    func_01B038C8(1, w->transforms[2].r, &w->poses[2].rotation.v);
    func_01B08368(&w->fades[1], 0x1E, 0x55, 0.5f, 1.0f);
}
