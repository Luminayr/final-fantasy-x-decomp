#include "scene.h"
#include "target_geometry.h"
#include "vu0.h"

#define COPY_VEC4(dst, src) do { \
    __asm__ volatile("lq $7, 0(%0)" : : "r"(src) : "$7", "memory"); \
    __asm__ volatile("sq $7, 0(%0)" : : "r"(dst) : "memory"); \
} while (0)

#define COPY_VEC4_B(dst, src) do { \
    MMI_COPY_LQ_A3(dst, src); \
    MMI_COPY_SQ_A3(dst); \
} while (0)

static inline float TargetClearance(float radius)
{
    /* DEBT(REG): Load the extra clearance in f1 after the radius call. */
    register float extra __asm__("$f1") = 7.0f;
    return radius + extra;
}

static inline float ArenaRadius(void)
{
    float radius = 100.0f;
    /* DEBT(ORDER): Materialize the limit at the first distance comparison. */
    __asm__("" : "+f"(radius));
    return radius;
}

typedef struct {
    float pivot[4];
    float target[4];
    float position[4];
    float nextTarget[4];
    float rotation[4];
    float nextRotation[4];
    float offset[4];
    float center[4];
    float intersection[4];
} MotionVectors;

/* DEBT(REG): Rebuild the vector address from sp instead of a saved pointer. */
#define FRAME_VECTOR(field) ({ \
    register MotionVectors *frame __asm__("$29"); \
    /* DEBT(FAKE): Assumes EE GCC places the local MotionVectors at sp. */ \
    __asm__("" : "=r"(frame)); \
    frame->field; \
})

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

void func_01B01610(TargetMotion *motion)
{
    MotionVectors vectors;
    /* DEBT(REG): Keep the selected target in s2 across position queries. */
    register int targetId __asm__("$18");
    int flag;
    float *target;
    /* DEBT(REG): Preserve the rotation vector in s4 across transforms. */
    register float *rotation __asm__("$20");

    if (motion->preset != -1) {
        func_01B013C0(motion);
        return;
    }

    if (motion->next >= motion->count) {
        targetId = motion->targets[motion->next - 1];
    } else {
        targetId = motion->targets[motion->next];
    }

    COPY_VEC4(vectors.pivot, motion->pivot);
    target = vectors.target;
    func_01B02A30(targetId, target, 0);
    rotation = vectors.rotation;
    func_01B06080(rotation, vectors.pivot, target);
    vectors.rotation[0] = 0.0f;
    vectors.rotation[2] = 0.0f;

    if (motion->next + 1 < motion->count) {
        int next = motion->targets[motion->next + 1];
        if (targetId != next) {
            double diff;
            func_01B02A30(next, vectors.nextTarget, 0);
            func_01B06080(vectors.nextRotation, vectors.pivot, vectors.nextTarget);
            vectors.nextRotation[1] = func_01B06358(vectors.rotation[1], vectors.nextRotation[1]);
            diff = (double)(vectors.nextRotation[1] - vectors.rotation[1]);
            if (diff < 0.0) {
                diff = -diff;
            }
            if (diff < 0.3490658700466156) {
                if (vectors.rotation[1] <= vectors.nextRotation[1]) {
                    motion->side = 0;
                } else {
                    motion->side = 1;
                }
            } else {
                if (vectors.rotation[1] <= vectors.nextRotation[1]) {
                    motion->side = 1;
                } else {
                    motion->side = 0;
                }
            }
        } else if (motion->next == 0) {
            int r = func_001ACEA0() & 1;
            if (r == 0) {
                motion->side = 1;
            } else {
                motion->side = 0;
            }
        }
    } else if (motion->next == 0) {
        if ((func_001ACEA0() & 1) == 0) {
            motion->side = 1;
        } else {
            motion->side = 0;
        }
    }

    {
        float *position = vectors.position;
        /* DEBT(REG): Hold the working position in s7 across both side tests. */
        register float *approach __asm__("$23") = position;
        float *offset;
        /* DEBT(REG): Keep the center in s5 across distance queries. */
        register float *center __asm__("$21");
        /* DEBT(ORDER): Prepare the destination before loading the target position. */
        __asm__("" : "+r"(approach));
        COPY_VEC4_B(approach, target);
        {
            float d = TargetClearance(func_01B02DA0(targetId));
            if (motion->side != 0) {
                d = -d;
            }
            vectors.offset[0] = d;
            {
                float one = 1.0f;
                /* DEBT(ORDER): Load the homogeneous coordinate before forming the offset address. */
                __asm__ volatile("" : "+f"(one));
                offset = vectors.offset;
                /* DEBT(ORDER): Keep the offset pointer live with the unit constant. */
                __asm__ volatile("" : "+r"(offset) : "f"(one));
                vectors.offset[1] = 0.0f;
                {
                    float *a0 = rotation;
                    /* DEBT(ORDER): Prepare rotation before storing the homogeneous coordinate. */
                    __asm__("" : "+r"(a0) : : "memory");
                    vectors.offset[3] = one;
                    /* DEBT(ORDER): Store W before preparing the position argument. */
                    __asm__ volatile("" : : : "memory");
                    {
                        float *a1 = approach;
                        /* DEBT(ORDER): Prepare position before clearing Z. */
                        __asm__ volatile("" : "+r"(a1) : : "memory");
                        vectors.offset[2] = 0.0f;
                        /* DEBT(ORDER): Pass the offset after all its components are stored. */
                        __asm__("" : "+r"(offset) : : "memory");
                        func_01B06188(a0, a1, offset);
                    }
                }
            }
        }

        /* DEBT(ORDER): Separate the transform from the flag reset. */
        __asm__ volatile("");
        flag = 0;
        /* DEBT(ORDER): Reset the flag before fetching the center. */
        __asm__ volatile("" : "+r"(flag));
        center = vectors.center;
        func_01B03DF0(center);
        {
            int limitRadius = motion->limitRadius;
            int _c1 = 1;
            /* DEBT(ORDER): Load the radius limit flag before comparing it with one. */
            __asm__("" : "+r"(_c1) : "r"(limitRadius));
            if (limitRadius == _c1 && func_01B06268(center, position) > ArenaRadius()) {
                float f20;
                COPY_VEC4(position, target);
                {
                    float d = TargetClearance(func_01B02DA0(targetId));
                    if (motion->side == 0) {
                        d = -d;
                    }
                    vectors.offset[0] = d;
                    /* DEBT(ORDER): Write the reversed X offset before clearing Y and Z. */
                    __asm__ volatile("" : : : "memory");
                    f20 = 1.0f;
                    vectors.offset[1] = 0.0f;
                    vectors.offset[2] = 0.0f;
                    vectors.offset[3] = f20;
                }
                func_01B06188(rotation, approach, FRAME_VECTOR(offset));
                if (func_01B06268(center, approach) > 100.0f) {
                    /* DEBT(REG): Compare the fallback distance in f2 against both radius limits. */
                    register float dist __asm__("$f2");
                    COPY_VEC4(position, target);
                    {
                        /* DEBT(REG): Pass the target in a0 before clearing the offset. */
                        register int radiusTarget __asm__("$4") = targetId;
                        vectors.offset[0] = 0.0f;
                        vectors.offset[1] = 0.0f;
                        {
                            float r = func_01B02DA0(radiusTarget);
                            float s7 = 7.0f;
                            /* DEBT(REG): Prepare the rotation argument in a0 before computing clearance. */
                            register float *a0 __asm__("$4") = FRAME_VECTOR(rotation);
                            /* DEBT(ORDER): Keep the returned radius live while loading clearance and rotation. */
                            __asm__("" : "+f"(s7), "+r"(a0) : "f"(r));
                            vectors.offset[3] = f20;
                            {
                                float *a1 = position;
                                /* DEBT(ORDER): Prepare position after storing W and before storing Z. */
                                __asm__("" : "+r"(a1) : "f"(s7) : "memory");
                                r = r + s7;
                                vectors.offset[2] = r;
                                func_01B06188(a0, a1, offset);
                            }
                        }
                    }
                    {
                        float *a0 = FRAME_VECTOR(center);
                        /* DEBT(ORDER): Materialize the center before passing position. */
                        __asm__("" : "+r"(position) : "r"(a0));
                        dist = func_01B06268(a0, position);
                    }
                    if (dist > 100.0f) {
                        {
                            float *a0 = vectors.intersection;
                            float *a1 = vectors.pivot;
                            /* DEBT(ORDER): Prepare both projection arguments before the position pointer. */
                            __asm__("" : "+r"(position) : "r"(a0), "r"(a1));
                            func_01B00FA0(a0, a1, position);
                        }
                        vectors.position[0] = vectors.intersection[0];
                        vectors.position[2] = vectors.intersection[2];
                        vectors.offset[0] = 0.0f;
                        vectors.offset[1] = 0.0f;
                        vectors.offset[2] = 10.0f;
                        vectors.offset[3] = f20;
                        func_01B06188(rotation, position, offset);
                        /* DEBT(ORDER): Keep the flag assignment after the clamped transform. */
                        __asm__ volatile("");
                        flag = 1;
                    } else {
                        if (dist > 90.0f) {
                            vectors.offset[0] = 0.0f;
                            vectors.offset[1] = 0.0f;
                            vectors.offset[2] = 10.0f;
                            vectors.offset[3] = f20;
                            func_01B06188(rotation, position, offset);
                        }
                        /* DEBT(ORDER): Keep the flag assignment after the optional transform. */
                        __asm__ volatile("");
                        flag = 1;
                    }
                } else {
                    if (motion->side == 0) {
                        motion->side = 1;
                    } else {
                        motion->side = 0;
                    }
                }
            }
        }

        COPY_VEC4_B(motion->approach, approach);
        if (flag == 0) {
            float f20;
            {
                float *a0 = rotation;
                float *a2 = position;
                f20 = 1.0f;
                func_01B06080(a0, vectors.pivot, a2);
            }
            {
                float *destination;
                destination = motion->destination;
                {
                    float m32 = -32.0f;
                    {
                        float *a2 = vectors.offset;
                        /* DEBT(ORDER): Prepare the third transform argument before the component stores. */
                        __asm__ volatile("" : "+r"(a2));
                        /* DEBT(ORDER): Store W before Z while preparing the transform arguments. */
                        *(volatile float *)&vectors.offset[3] = f20;
                        {
                            float *a0 = rotation;
                            *(volatile float *)&vectors.offset[2] = m32;
                            {
                                float *a1 = position;
                                vectors.rotation[0] = 0.0f;
                                vectors.rotation[2] = 0.0f;
                                vectors.offset[0] = 0.0f;
                                vectors.offset[1] = 0.0f;
                                func_01B06188(a0, a1, a2);
                            }
                        }
                    }
                }
                COPY_VEC4_B(destination, position);
                if (motion->limitRadius == 1) {
                    float r = func_01B06268(center, position);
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
                            func_01B00FA0(vectors.intersection, vectors.pivot, position);
                            {
                                float f2 = vectors.intersection[0];
                                float f1;
                                float ten;
                                a0 = FRAME_VECTOR(rotation);
                                f1 = vectors.intersection[2];
                                /* DEBT(ORDER): Read projected Z before preparing the destination. */
                                __asm__ volatile("" : "+f"(f1));
                                a1 = destination;
                                ten = 10.0f;
                                /* DEBT(ORDER): Load the forward offset before preparing the third argument. */
                                __asm__ volatile("" : "+f"(ten));
                                a2 = offset;
                                /* DEBT(ORDER): Prepare the offset pointer before storing projected coordinates. */
                                __asm__ volatile("" : "+r"(a2));
                                motion->destination[0] = f2;
                                motion->destination[2] = f1;
                                vectors.offset[2] = ten;
                                vectors.offset[3] = f20;
                                goto do_6188;
                            }
                        } else {
                            a0 = FRAME_VECTOR(rotation);
                            if (dist > 90.0f) {
                                float ten;
                                ten = 10.0f;
                                vectors.offset[3] = f20;
                                /* DEBT(ORDER): Write W before preparing the destination. */
                                __asm__ volatile("" : : : "memory");
                                a1 = destination;
                                /* DEBT(ORDER): Prepare the destination before storing Z. */
                                __asm__ volatile("" : "+r"(a1) : : "memory");
                                vectors.offset[2] = ten;
                                a2 = offset;
                            do_6188:
                                vectors.offset[0] = 0.0f;
                                vectors.offset[1] = 0.0f;
                                func_01B06188(a0, a1, a2);
                            }
                        }
                    }
                }
            }
        } else {
            COPY_VEC4_B(motion->destination, position);
        }
    }

    motion->initialRotation[0] = 0.0f;
    motion->initialRotation[1] = func_01B02908(-1);
    /* DEBT(ORDER): Store yaw before clearing the Z component. */
    __asm__ volatile("" : : : "memory");
    {
        float *targetRotation = motion->targetRotation;
        motion->initialRotation[2] = 0.0f;
        /* DEBT(ORDER): Clear Z before W in the initial rotation. */
        __asm__ volatile("" : : : "memory");
        motion->initialRotation[3] = 0.0f;
        COPY_VEC4_B(targetRotation, rotation);
    }
}
