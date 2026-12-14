#include "scene.h"
#include "vu0.h"

#define COPY_VEC4(dst, src) do { \
    __asm__ volatile("lq $7, 0(%0)" : : "r"(src) : "$7", "memory"); \
    __asm__ volatile("sq $7, 0(%0)" : : "r"(dst) : "memory"); \
} while (0)

#define COPY_VEC4_B(dst, src) do { \
    MMI_COPY_LQ_A3(dst, src); \
    MMI_COPY_SQ_A3(dst); \
} while (0)

/* DEBT(REG): Keep the radius in f0 and clearance in f1 for the add. */
/* DEBT(ORDER): Load clearance after the radius call. */
#define ADD7(x) ({ register float _r __asm__("$f0") = (x); register float _s __asm__("$f1") = 7.0f; __asm__("" : "+f"(_s) : "f"(_r)); _r = _r + _s; _r; })
/* DEBT(ORDER): Materialize the limit at the first distance comparison. */
#define F100() ({ float _h = 100.0f; __asm__("" : "+f"(_h)); _h; })
/* DEBT(REG): Read sp directly to re-form addresses of vec4, vec6 and vec7. */
/* DEBT(FAKE): This depends on the EE frame layout to avoid saved pointer reuse. */
#define SP_OFF(off) ({ register u8 *_sp __asm__("$29"); __asm__("" : "=r"(_sp)); (float *)(_sp + (off)); })

extern void func_01B00FA0(float *, float *, float *);
extern void func_01B013C0(TargetMotion *);
extern float func_01B02908(int);
extern void func_01B02A30(int, float *, int);
extern float func_01B02DA0(int);
extern void func_01B03DF0(float *);
extern void func_01B06080(float *, float *, float *);
extern void func_01B06188(float *, float *, float *);
extern float func_01B06268(float *, float *);
extern float func_01B06358(float, float);
extern int func_001ACEA0(void);

void func_01B01610(TargetMotion *s1)
{
    float vec0[4];
    float vec1[4];
    float vec2[4];
    float vec3[4];
    float vec4[4];
    float vec5[4];
    float vec6[4];
    float vec7[4];
    float vec8[4];
    /* DEBT(REG): Keep the selected target in s2 across position queries. */
    register int s2 __asm__("$18");
    int flag;
    float *pvec1;
    /* DEBT(REG): Preserve the rotation vector in s4 across transforms. */
    register float *pvec4 __asm__("$20");

    if (s1->preset != -1) {
        func_01B013C0(s1);
        return;
    }

    if (s1->next >= s1->count) {
        s2 = s1->targets[s1->next - 1];
    } else {
        s2 = s1->targets[s1->next];
    }

    COPY_VEC4(vec0, s1->pivot);
    pvec1 = vec1;
    func_01B02A30(s2, pvec1, 0);
    pvec4 = vec4;
    func_01B06080(pvec4, vec0, pvec1);
    vec4[0] = 0.0f;
    vec4[2] = 0.0f;

    if (s1->next + 1 < s1->count) {
        int next = s1->targets[s1->next + 1];
        if (s2 != next) {
            double diff;
            func_01B02A30(next, vec3, 0);
            func_01B06080(vec5, vec0, vec3);
            vec5[1] = func_01B06358(vec4[1], vec5[1]);
            diff = (double)(vec5[1] - vec4[1]);
            if (diff < 0.0) {
                diff = -diff;
            }
            if (diff < 0.3490658700466156) {
                if (vec4[1] <= vec5[1]) {
                    s1->side = 0;
                } else {
                    s1->side = 1;
                }
            } else {
                if (vec4[1] <= vec5[1]) {
                    s1->side = 1;
                } else {
                    s1->side = 0;
                }
            }
        } else if (s1->next == 0) {
            int r = func_001ACEA0() & 1;
            if (r == 0) {
                s1->side = 1;
            } else {
                s1->side = 0;
            }
        }
    } else if (s1->next == 0) {
        if ((func_001ACEA0() & 1) == 0) {
            s1->side = 1;
        } else {
            s1->side = 0;
        }
    }

    {
        float *pvec2_0 = vec2;
        /* DEBT(REG): Hold the working position in s7 across both side tests. */
        register float *pvec2 __asm__("$23") = pvec2_0;
        float *pvec6;
        /* DEBT(REG): Keep the center in s5 across distance queries. */
        register float *pvec7 __asm__("$21");
        /* DEBT(ORDER): Prepare the destination before loading the target position. */
        __asm__("" : "+r"(pvec2));
        COPY_VEC4_B(pvec2, pvec1);
        {
            float d = ADD7(func_01B02DA0(s2));
            if (s1->side != 0) {
                d = -d;
            }
            vec6[0] = d;
            {
                float one = 1.0f;
                /* DEBT(ORDER): Load the homogeneous coordinate before forming the offset address. */
                __asm__ volatile("" : "+f"(one));
                pvec6 = vec6;
                /* DEBT(ORDER): Keep the offset pointer live with the unit constant. */
                __asm__ volatile("" : "+r"(pvec6) : "f"(one));
                vec6[1] = 0.0f;
                {
                    float *a0 = pvec4;
                    /* DEBT(ORDER): Prepare rotation before storing the homogeneous coordinate. */
                    __asm__("" : "+r"(a0) : : "memory");
                    vec6[3] = one;
                    /* DEBT(ORDER): Store W before preparing the position argument. */
                    __asm__ volatile("" : : : "memory");
                    {
                        float *a1 = pvec2;
                        /* DEBT(ORDER): Prepare position before clearing Z. */
                        __asm__ volatile("" : "+r"(a1) : : "memory");
                        vec6[2] = 0.0f;
                        /* DEBT(ORDER): Pass the offset after all its components are stored. */
                        __asm__("" : "+r"(pvec6) : : "memory");
                        func_01B06188(a0, a1, pvec6);
                    }
                }
            }
        }

        /* DEBT(ORDER): Separate the transform from the flag reset. */
        __asm__ volatile("");
        flag = 0;
        /* DEBT(ORDER): Reset the flag before fetching the center. */
        __asm__ volatile("" : "+r"(flag));
        pvec7 = vec7;
        func_01B03DF0(pvec7);
        {
            int w974 = s1->limitRadius;
            int _c1 = 1;
            /* DEBT(ORDER): Load the radius limit flag before comparing it with one. */
            __asm__("" : "+r"(_c1) : "r"(w974));
            if (w974 == _c1 && func_01B06268(pvec7, pvec2_0) > F100()) {
                float f20;
                COPY_VEC4(pvec2_0, pvec1);
                {
                    float d = ADD7(func_01B02DA0(s2));
                    if (s1->side == 0) {
                        d = -d;
                    }
                    vec6[0] = d;
                    /* DEBT(ORDER): Write the reversed X offset before clearing Y and Z. */
                    __asm__ volatile("" : : : "memory");
                    f20 = 1.0f;
                    vec6[1] = 0.0f;
                    vec6[2] = 0.0f;
                    vec6[3] = f20;
                }
                func_01B06188(pvec4, pvec2, SP_OFF(0x60));
                if (func_01B06268(pvec7, pvec2) > 100.0f) {
                    /* DEBT(REG): Compare the fallback distance in f2 against both radius limits. */
                    register float dist __asm__("$f2");
                    COPY_VEC4(pvec2_0, pvec1);
                    {
                        /* DEBT(REG): Pass the target in a0 before clearing the offset. */
                        register int a0_s2 __asm__("$4") = s2;
                        vec6[0] = 0.0f;
                        vec6[1] = 0.0f;
                        {
                            float r = func_01B02DA0(a0_s2);
                            float s7 = 7.0f;
                            /* DEBT(REG): Prepare the rotation argument in a0 before computing clearance. */
                            register float *a0 __asm__("$4") = SP_OFF(0x40);
                            /* DEBT(ORDER): Keep the returned radius live while loading clearance and rotation. */
                            __asm__("" : "+f"(s7), "+r"(a0) : "f"(r));
                            vec6[3] = f20;
                            {
                                float *a1 = pvec2_0;
                                /* DEBT(ORDER): Prepare position after storing W and before storing Z. */
                                __asm__("" : "+r"(a1) : "f"(s7) : "memory");
                                r = r + s7;
                                vec6[2] = r;
                                func_01B06188(a0, a1, pvec6);
                            }
                        }
                    }
                    {
                        float *a0 = SP_OFF(0x70);
                        /* DEBT(ORDER): Materialize the center before passing position. */
                        __asm__("" : "+r"(pvec2_0) : "r"(a0));
                        dist = func_01B06268(a0, pvec2_0);
                    }
                    if (dist > 100.0f) {
                        {
                            float *a0 = vec8;
                            float *a1 = vec0;
                            /* DEBT(ORDER): Prepare both projection arguments before the position pointer. */
                            __asm__("" : "+r"(pvec2_0) : "r"(a0), "r"(a1));
                            func_01B00FA0(a0, a1, pvec2_0);
                        }
                        vec2[0] = vec8[0];
                        vec2[2] = vec8[2];
                        vec6[0] = 0.0f;
                        vec6[1] = 0.0f;
                        vec6[2] = 10.0f;
                        vec6[3] = f20;
                        func_01B06188(pvec4, pvec2_0, pvec6);
                        /* DEBT(ORDER): Keep the flag assignment after the clamped transform. */
                        __asm__ volatile("");
                        flag = 1;
                    } else {
                        if (dist > 90.0f) {
                            vec6[0] = 0.0f;
                            vec6[1] = 0.0f;
                            vec6[2] = 10.0f;
                            vec6[3] = f20;
                            func_01B06188(pvec4, pvec2_0, pvec6);
                        }
                        /* DEBT(ORDER): Keep the flag assignment after the optional transform. */
                        __asm__ volatile("");
                        flag = 1;
                    }
                } else {
                    if (s1->side == 0) {
                        s1->side = 1;
                    } else {
                        s1->side = 0;
                    }
                }
            }
        }

        COPY_VEC4_B(s1->approach, pvec2);
        if (flag == 0) {
            float f20;
            {
                float *a0 = pvec4;
                float *a2 = pvec2_0;
                f20 = 1.0f;
                func_01B06080(a0, vec0, a2);
            }
            {
                float *p750;
                p750 = s1->destination;
                {
                    float m32 = -32.0f;
                    {
                        float *a2 = vec6;
                        /* DEBT(ORDER): Prepare the third transform argument before the component stores. */
                        __asm__ volatile("" : "+r"(a2));
                        *(volatile float *)&vec6[3] = f20;
                        {
                            float *a0 = pvec4;
                            *(volatile float *)&vec6[2] = m32;
                            {
                                float *a1 = pvec2_0;
                                vec4[0] = 0.0f;
                                vec4[2] = 0.0f;
                                vec6[0] = 0.0f;
                                vec6[1] = 0.0f;
                                func_01B06188(a0, a1, a2);
                            }
                        }
                    }
                }
                COPY_VEC4_B(p750, pvec2_0);
                if (s1->limitRadius == 1) {
                    float r = func_01B06268(pvec7, pvec2_0);
                    float h100 = 100.0f;
                    float dist;
                    dist = r;
                    /* DEBT(ORDER): Keep the radius constant live during the distance comparison. */
                    __asm__("" : "+f"(dist) : "f"(h100));
                    {
                        float *a0;
                        float *a1;
                        float *a2;
                        if (dist > h100) {
                            func_01B00FA0(vec8, vec0, pvec2_0);
                            {
                                float f2 = vec8[0];
                                float f1;
                                float ten;
                                a0 = SP_OFF(0x40);
                                f1 = vec8[2];
                                /* DEBT(ORDER): Read projected Z before preparing the destination. */
                                __asm__ volatile("" : "+f"(f1));
                                a1 = p750;
                                ten = 10.0f;
                                /* DEBT(ORDER): Load the forward offset before preparing the third argument. */
                                __asm__ volatile("" : "+f"(ten));
                                a2 = pvec6;
                                /* DEBT(ORDER): Prepare the offset pointer before storing projected coordinates. */
                                __asm__ volatile("" : "+r"(a2));
                                s1->destination[0] = f2;
                                s1->destination[2] = f1;
                                vec6[2] = ten;
                                vec6[3] = f20;
                                goto do_6188;
                            }
                        } else {
                            a0 = SP_OFF(0x40);
                            if (dist > 90.0f) {
                                float ten;
                                ten = 10.0f;
                                vec6[3] = f20;
                                /* DEBT(ORDER): Write W before preparing the destination. */
                                __asm__ volatile("" : : : "memory");
                                a1 = p750;
                                /* DEBT(ORDER): Prepare the destination before storing Z. */
                                __asm__ volatile("" : "+r"(a1) : : "memory");
                                vec6[2] = ten;
                                a2 = pvec6;
                            do_6188:
                                vec6[0] = 0.0f;
                                vec6[1] = 0.0f;
                                func_01B06188(a0, a1, a2);
                            }
                        }
                    }
                }
            }
        } else {
            COPY_VEC4_B(s1->destination, pvec2_0);
        }
    }

    s1->initialRotation[0] = 0.0f;
    s1->initialRotation[1] = func_01B02908(-1);
    /* DEBT(ORDER): Store yaw before clearing the Z component. */
    __asm__ volatile("" : : : "memory");
    {
        float *p730 = s1->targetRotation;
        s1->initialRotation[2] = 0.0f;
        /* DEBT(ORDER): Clear Z before W in the initial rotation. */
        __asm__ volatile("" : : : "memory");
        s1->initialRotation[3] = 0.0f;
        COPY_VEC4_B(p730, pvec4);
    }
}
