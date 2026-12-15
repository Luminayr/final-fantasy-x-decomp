#include "triangle_scene.h"
#include "vu0.h"

extern u8 D_01B0FCB0[];
extern void func_01B03EF8(s32, float (*)[4]);
extern void func_002DCE38(float (*)[4], float (*)[4], float (*)[4]);
extern void func_002DCE08(void *, float (*)[4], float *);
extern void func_01B05C58(void *, s32, s32);

void func_01B03110(TriangleActor *actor) {
    float base[4][4], transform[4][4], center[4];
    Selected *item = &D_01B0A068->selected[actor->selectionIndex];
    func_01B03EF8(0, base);
    func_002DCE38(transform, base, *item->matrix);
    /* DEBT(ORDER): Require center at this point to constrain instruction scheduling. The memory clobber also constrains loads and stores. */
    __asm__ volatile("" : : "r"(center) : "memory");
    {
        /* DEBT(REG): Keep a in $4 for the VU0_LQC2 operands. */
        register float *a __asm__("$4") = *item->points[0];
        float *b;
        /* DEBT(ORDER): Keep a live across this point. The memory clobber also constrains loads and stores. */
        __asm__ volatile("" : "+r"(a) : : "memory");
        b = *item->points[1];
        __asm__ volatile("lqc2     $vf1, 0(%0)\n"
                         "lqc2     $vf2, 0(%1)\n"
                         "vadd.xyz $vf1, $vf1, $vf2\n"
                         "sqc2     $vf1, 0(%2)"
                         :
                         : "r"(a), "r"(b), "r"(center)
                         : "memory");
    }
    {
        /* DEBT(REG): Keep c in $3 for the VU0_LQC2 operands. */
        register float *c __asm__("$3") = *item->points[2];
        __asm__ volatile("lqc2     $vf1, 0(%0)\n"
                         "lqc2     $vf2, 0(%1)\n"
                         "vadd.xyz $vf1, $vf1, $vf2\n"
                         "sqc2     $vf1, 0(%0)"
                         :
                         : "r"(center), "r"(c)
                         : "memory");
    }
    {
        float count = 3.0f;
        s32 bits;
        /* DEBT(FAKE): Handwritten template uses mfc1 to control the emitted instructions. */
        __asm__ volatile ("mfc1 %0, %1" : "=r"(bits) : "f"(count));
        __asm__ volatile("lqc2     $vf1, 0(%0)\n"
                         "qmtc2    %1, $vf2\n"
                         "vdiv     Q, $vf0w, $vf2x\n"
                         "vwaitq\n"
                         "vmulq.xyz $vf1, $vf1, Q\n"
                         "sqc2     $vf1, 0(%0)"
                         :
                         : "r"(center), "r"(bits)
                         : "memory");
    }
    func_002DCE08(actor->position, transform, center);
    actor->position[3] = 1.0f;
    func_01B05C58(D_01B0FCB0, 0, 1);
    actor->update = 0;
}
