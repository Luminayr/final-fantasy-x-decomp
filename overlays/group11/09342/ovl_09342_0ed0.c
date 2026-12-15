#include "target_motion.h"
#include "task_transition.h"
#include "vu0.h"

extern s32 D_01B0058C;
extern void D_01B00970(P8Task *);
extern P8Motion D_01B055F8;
extern TargetMotion D_01B05670[];
extern u8 D_01B05970[];
extern u8 *D_01B05AE4;

extern void func_00103788(int);
extern void func_0010C790(void *, int);
extern void *func_001B4E58(u32);
extern void *func_001B4EA8(u32, int);
extern u8 *func_001E4F58(int, s32 *);

extern void func_01B015A0(int, MotionVector *, int);
extern void func_01B016D0(int, MotionVector *);
extern s32 func_01B02098(int, int);
extern void func_01B02900(s32, int);
extern int func_01B03040(P8Motion *);
extern void func_01B03BE0(P8Task *);
extern int func_01B03FA0(void *, void *);

void ovl_09342_10d0(int a0);
void ovl_09342_1128(u8 *a0, int a1, int a2);

void ovl_09342_0ed0(P8Task *a0)
{
    int r1 = func_01B03040(&D_01B055F8);
    int r2 = func_01B03FA0(D_01B05970, D_01B05AE4);
    int i;
    int n;

    func_00103788(1);
    if (r2 == 1 && r1 == 1) {
        n = D_01B0058C;
        for (i = 0; i < n; i++) {
            if (D_01B05670[i].done == 0) {
                break;
            }
        }
        if (i == n) {
            ovl_09342_10d0(0);
            SetTaskCountdown(a0, 3, D_01B00970);
        }
    }
}

void ovl_09342_0fb0(P8Task *a0)
{
    MotionVector v00;
    TargetMotion *e = a0->arg.work;

    if (e->delay > 0) {
        e->delay--;
        return;
    }
    if (e->motion.done == 0 && func_01B03040(&e->motion) == 1) {
        func_01B02900(e->motion.slot, 2);
    }
    __asm__ volatile("lqc2     $vf1, 0(%0)\n"
                     "lqc2     $vf2, 0(%1)\n"
                     "vadd.xyz $vf1xyz, $vf1xyz, $vf2xyz\n"
                     "sqc2     $vf1, 0(%0)"
                     :
                     : "r"(&e->velocity), "r"(&e->acceleration)
                     : "memory");

    func_01B015A0(e->target, &v00, 0);
    __asm__ volatile("lqc2     $vf1, 0(%0)\n"
                     "lqc2     $vf2, 0(%1)\n"
                     "vadd.xyz $vf1xyz, $vf1xyz, $vf2xyz\n"
                     "sqc2     $vf1, 0(%0)"
                     :
                     : "r"(&v00), "r"(&e->velocity)
                     : "memory");
    func_01B016D0(e->target, &v00);

    if (e->remaining > 0) {
        if (--e->remaining > 0) {
            return;
        }
    }
    e->velocity.x *= 0.9f;
    e->velocity.y = 0.0f;
    e->velocity.z *= 0.9f;
    e->acceleration.y = 0.0f;
    if (e->motion.done == 1) {
        e->done = 1;
        func_01B02098(e->target, e->savedState);
        func_01B03BE0(a0);
    }
}

void ovl_09342_10d0(int a0)
{
    s32 n;
    u8 *p;

    p = func_001E4F58(9, &n);
    ovl_09342_1128(p, n, a0);
    p = func_001E4F58(11, &n);
    ovl_09342_1128(p, n, a0);
}

void ovl_09342_1128(u8 *a0, int a1, int a2)
{
    int i;
    for (i = 0; i < a1; i++) {
        u32 id = a0[i];
        void *p;
        func_0010C790(func_001B4E58(id), a2);
        p = func_001B4EA8(id, 0);
        if (p != 0) {
            func_0010C790(p, a2);
        }
        p = func_001B4EA8(id, 1);
        if (p != 0) {
            func_0010C790(p, a2);
        }
    }
}
