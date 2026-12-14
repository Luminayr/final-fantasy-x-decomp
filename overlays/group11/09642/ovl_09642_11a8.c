#include "scene.h"

static __inline__ void copy_vec4_a3(void *dst, void *src)
{
    __asm__ volatile("lq $7, 0(%0)" : : "r"(src) : "$7", "memory");
    __asm__ volatile("sq $7, 0(%0)" : : "r"(dst) : "memory");
}

#define copy_vec4_a3_m(dst, src) do { \
    __asm__ volatile("lq $7, 0(%0)" : : "r"(src) : "$7", "memory"); \
    __asm__ volatile("sq $7, 0(%0)" : : "r"(dst) : "memory"); \
} while (0)

typedef __typeof__(((P8Vec *)0)->v) VecF;

extern int D_01B090FC;
extern int D_01B0911C;
extern int D_01B0913C;
extern Scene9642 *D_01B09148;

extern float func_01B01FB0(int);
extern void func_01B020D8(int, void *, int);
extern void func_01B02D18(int, int);
extern void func_01B02DA0(int, int);
extern void func_01B02E40(int, int);
extern void func_01B03348(int, void *);
extern void func_01B038C8(int, void *, void *);
extern void func_01B05830(void *, void *, void *);

void func_01B011A8(void)
{
    VecF v0;
    VecF v1;
    VecF v2;
    Scene9642 *w = D_01B09148;

    func_01B020D8(0, &v0, 0);
    copy_vec4_a3(&w->origin.v, &v0);
    v1.x = 0.0f;
    {
        float y = func_01B01FB0(0);
        void *dst;
        /* DEBT(REG): Keep the rotation vector in s3 across transform calls. */
        register VecF *pv1 __asm__("$19");
        v1.y = y;
        /* DEBT(ORDER): Store heading before constructing the rotation vector. */
        __asm__("" : : "m"(v1.y));
        dst = &w->poses[0].rotation.v;
        v1.z = 0.0f;
        pv1 = &v1;
        v1.w = 0.0f;
        copy_vec4_a3_m(dst, pv1);
        copy_vec4_a3(&w->poses[0].position.v, &v0);
        func_01B03348(0, w->transforms[0].r);
        func_01B038C8(0, w->transforms[0].r, pv1);
        copy_vec4_a3(&w->transforms[0].r[3].f, &w->poses[0].position.v);
        {
            /* DEBT(REG): Keep the copy destination in v1. */
            register VecF *dst930 __asm__("$3") = &w->poses[1].rotation.v;
            copy_vec4_a3_m(dst930, pv1);
        }
        copy_vec4_a3(&w->poses[1].position.v, &v0);
        func_01B03348(-1, w->transforms[1].r);
        func_01B038C8(-1, w->transforms[1].r, pv1);
        copy_vec4_a3(&w->transforms[1].r[3].f, &w->poses[1].position.v);
        func_01B02E40(-1, 1);
        func_01B02DA0(-1, 0);
        func_01B02D18(-1, 0);
        w->heading = v1.y;
        copy_vec4_a3(&w->emissionPosition.v, &w->poses[0].position.v);
        v2.x = 0.0f;
        v2.y = 0.0f;
        v2.z = 15.0f;
        func_01B05830(pv1, &w->emissionPosition.v, &v2);
        copy_vec4_a3(&w->restorePosition.v, &w->poses[0].position.v);
        v2.x = 0.0f;
        v2.y = 0.0f;
        v2.z = 24.0f;
        func_01B05830(pv1, &w->restorePosition.v, &v2);
    }
    w->finished = 0;
    D_01B090FC = 1;
    D_01B0911C = 1;
    D_01B0913C = 1;
}
