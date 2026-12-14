#include "scene.h"
#include "vu0.h"

#define COPY_VEC4(dst, src) do { \
    __asm__ volatile("lq $7, 0(%0)" : : "r"(src) : "$7", "memory"); \
    __asm__ volatile("sq $7, 0(%0)" : : "r"(dst) : "memory"); \
} while (0)

#define COPY_VEC4_BOTH(dst, src) do { \
    MMI_COPY_LQ_A3(dst, src); \
    MMI_COPY_SQ_A3(dst); \
} while (0)

extern float D_01B004C0[][4];
extern float D_01B004F0[][4];
extern float D_01B00520[][4];
extern float D_01B00530[][4];

extern float func_01B02908(int);
extern void func_01B02A30(int, float *, int);
extern void func_01B06080(float *, float *, float *);
extern void func_01B06188(float *, float *, float *);
extern float func_01B06358(float, float);

void func_01B013C0(TargetMotion *s2)
{
    float v0[4];
    float v1[4];
    float v2[4];
    float v3[4];
    float v4[4];
    float v5[4];
    float *p3;
    float *p4;
    float *pv1;

    if (s2->preset != -2) {
        p3 = D_01B004C0[s2->preset];
        p4 = D_01B004F0[s2->preset];
    } else {
        p3 = D_01B00520[s2->alternate];
        p4 = D_01B00530[s2->alternate];
        v3[0] = 0.0f;
        v3[1] = func_01B02908(0);
        v3[2] = 0.0f;
        v3[3] = 0.0f;
        func_01B02A30(0, v4, 0);
        func_01B06188(v3, v4, p3);
        p3 = v4;
        func_01B02A30(0, v5, 0);
        func_01B06188(v3, v5, p4);
        p4 = v5;
    }

    pv1 = v1;
    if (s2->alternateSide != 0 && (s2->next & 1) == 0) {
        COPY_VEC4(pv1, p4);
    } else {
        COPY_VEC4(pv1, p3);
    }

    COPY_VEC4(v0, s2->pivot);
    {
        float one = 1.0f;
        /* DEBT(REG): Keep a0 in $4 to avoid a register copy during setup. */
        register float *a0 __asm__("$4") = v3;
        float *a2 = pv1;
        float *a1 = v0;
        /* DEBT(ORDER): Preserve the operand lifetimes during setup. */
        __asm__("" : "+f"(one), "+r"(a0), "+r"(a2), "+r"(a1));
        v1[3] = one;
        func_01B06080(a0, a1, a2);
        v3[0] = 0.0f;
        {
            float *p760 = s2->approach;
            /* DEBT(REG): Keep pv2 in $3 to avoid a register copy during setup. */
            register float *pv2 __asm__("$3") = v2;
            float half = 0.5f;
            /* DEBT(REG): Keep f1 in $f1 to avoid a register copy during setup. */
            register float f1 __asm__("$f1");
            /* DEBT(REG): Hold the first Y coordinate in f2 during interpolation. */
            register float f2 __asm__("$f2");
            /* DEBT(ORDER): Form the approach address before the temporary vector. */
            __asm__("" : "+r"(p760));
            v3[2] = 0.0f;
            /* DEBT(ORDER): Prepare the temporary before loading the control points. */
            __asm__("" : "+r"(pv2));
            f1 = p3[0];
            v2[0] = f1 + (p4[0] - f1) * half;
            f2 = p3[1];
            v2[1] = f2 + (p4[1] - f2) * half;
            f1 = p3[2];
            v2[2] = f1 + (p4[2] - f1) * half;
            v2[3] = one;
            COPY_VEC4_BOTH(p760, pv2);
        }
    }
    COPY_VEC4_BOTH(s2->destination, pv1);

    s2->initialRotation[0] = 0.0f;
    s2->initialRotation[1] = func_01B02908(-1);
    {
        float *p730 = s2->targetRotation;
        s2->initialRotation[2] = 0.0f;
        s2->initialRotation[3] = 0.0f;
        COPY_VEC4_BOTH(p730, v3);
    }

    func_01B02A30(0, pv1, 0);
    func_01B06080(v3, v0, pv1);
    if (s2->targetRotation[1] <= func_01B06358(s2->targetRotation[1], v3[1])) {
        s2->side = 0;
    } else {
        s2->side = 1;
    }
}
